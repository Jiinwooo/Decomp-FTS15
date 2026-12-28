/* Montador de shaders: junta os pedaços do shader de vértice num texto só, em GLSL ou em HLSL. */
#include "uvria_CXGSShaderBuilder_3.h"
/* Nome HLSL de cada atributo do vértice; o número do atributo começa em 1. */
static const char semantica[22][12] = {
    "POSITION", "NORMAL", "BINORMAL", "TANGENT", "COLOR0", "COLOR1", "TEXCOORD0", "TEXCOORD1", "TEXCOORD12", "TEXCOORD13", "TEXCOORD14",
    "TEXCOORD15", "TEXCOORD2", "TEXCOORD3", "TEXCOORD4", "TEXCOORD5", "TEXCOORD6", "TEXCOORD7", "TEXCOORD8", "TEXCOORD9", "TEXCOORD10", "TEXCOORD11"};
UVRIA_JOGO(_ZN17CXGSShaderBuilder17AnalyseParametersEPPK15TShaderFragmentiP20TShaderFragmentParam) extern void uvria_CXGSShaderBuilder_AnalyseParameters(uvria_MontadorShader_3 *este, const uvria_PedacoShader_3 *const *pedacos, int32_t total, uvria_ParteParametros_3 *parametros);
UVRIA_JOGO(_ZN17CXGSShaderBuilder19BuildVSOutputStructEPcP20TShaderFragmentParam) extern char *uvria_CXGSShaderBuilder_BuildVSOutputStruct(uvria_MontadorShader_3 *este, char *saida, const uvria_ParteParametros_3 *parametros);

/* _ZN17CXGSShaderBuilder21ConstructVertexShaderEPc @003903e0
*/
bool uvria_CXGSShaderBuilder_ConstructVertexShader(uvria_MontadorShader_3 *este, char *saida)
{
    uvria_ParametrosShader_3 lista;
    const uvria_PedacoShader_3 *const *pedacos = este->pedacos;
    const int32_t total = este->total;
    memset(&lista, 0, sizeof lista);
    este->erro = false;
    uvria_CXGSShaderBuilder_AnalyseParameters(este, pedacos, total, &lista.partes[0]);
    saida = uvria_CXGSShaderBuilder_BuildVSOutputStruct(este, saida, &lista.partes[0]);

    strcat(saida, "struct VSTEMP\n{\n");
    for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++)
        if (parametro(&lista, i)->em_vertice & UVRIA_VTX_RASCUNHO) lista_rascunho(saida, parametro(&lista, i));
    strcat(saida, "};\n");

    strcat(saida, "struct VSINPUT_VTX\n{\n");
    for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
        const uvria_ParametroShader_3 *p = parametro(&lista, i);
        if (!(p->em_vertice & UVRIA_VTX_ENTRADA)) continue;
        if (este->linguagem == UVRIA_GLSL) lista_rascunho(saida, p);
        else sprintf(fim(saida), "\t%s\t%s\t:\t%s;\n", p->tipo, p->nome, semantica[p->atributo - 1]);
    }
    strcat(saida, "};\n");
    saida = fim(saida);

    if (este->linguagem == UVRIA_GLSL)
        for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
            const uvria_ParametroShader_3 *p = parametro(&lista, i);
            if (p->em_vertice & UVRIA_VTX_ENTRADA) sprintf(fim(saida), "attribute \t%s\ti_%s;\n", p->tipo, p->nome);
        }
    for (int32_t i = 0; i < total; i++) {
        strcat(saida, pedacos[i]->comum_vertice);
        saida = fim(saida);
    }
    if (este->linguagem == UVRIA_GLSL) {
        strcat(saida, "void main()\n{\n\tVSINPUT_VTX Input;\nVSTEMP Output;\n\n");
        for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
            const uvria_ParametroShader_3 *p = parametro(&lista, i);
            if (p->em_vertice & UVRIA_VTX_ENTRADA) sprintf(fim(saida), "\tInput.%s = i_%s;\n", p->nome, p->nome);
        }
    } else strcat(saida, "VSOUT_VTX VSShaderEntry(VSINPUT_VTX Input)\n{\n\tVSOUT_VTX RealOutput;\nVSTEMP Output;\n\n");
    saida = fim(saida);
    for (int32_t i = 0; i < total; i++)
        saida = poe_codigo(saida, "//////////////////////////// Vertex fragment '%s' ////////////////////////////\n\t{\n", pedacos[i]->nome, pedacos[i]->codigo_vertice);
    for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
        const uvria_ParametroShader_3 *p = parametro(&lista, i);
        if (!(p->em_vertice & UVRIA_VTX_SAIDA)) continue;
        if (este->linguagem != UVRIA_GLSL) sprintf(fim(saida), "\tRealOutput.%s = Output.%s;\n", p->nome, p->nome);
        else if (strcmp(p->nome, "vPosition")) sprintf(fim(saida), "\tv_%s = Output.%s;\n", p->nome, p->nome);
        else strcat(saida, "\tgl_Position = Output.vPosition;\n");
        saida = fim(saida);
    }
    strcat(saida, este->linguagem == UVRIA_GLSL ? "\n}\n\n" : "\treturn RealOutput;\n}\n\n");
    return este->erro;
}
