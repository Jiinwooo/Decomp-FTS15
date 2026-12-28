/* Montador de shaders: junta os pedaços do shader de pixel num texto só, em GLSL ou em HLSL. */
#include "uvria_CXGSShaderBuilder_3.h"
UVRIA_JOGO(_ZN17CXGSShaderBuilder17AnalyseParametersEPPK15TShaderFragmentiP20TShaderFragmentParam) extern void uvria_CXGSShaderBuilder_AnalyseParameters(uvria_MontadorShader_3 *este, const uvria_PedacoShader_3 *const *pedacos, int32_t total, uvria_ParteParametros_3 *parametros);
UVRIA_JOGO(_ZN17CXGSShaderBuilder19BuildVSOutputStructEPcP20TShaderFragmentParam) extern char *uvria_CXGSShaderBuilder_BuildVSOutputStruct(uvria_MontadorShader_3 *este, char *saida, const uvria_ParteParametros_3 *parametros);

/* _ZN17CXGSShaderBuilder20ConstructPixelShaderEPcb @003909dc
*/
bool uvria_CXGSShaderBuilder_ConstructPixelShader(uvria_MontadorShader_3 *este, char *saida, bool com_vertice)
{
    uvria_ParametrosShader_3 lista;
    const uvria_PedacoShader_3 *const *pedacos = este->pedacos;
    const int32_t total = este->total;
    memset(&lista, 0, sizeof lista);
    este->erro = false;
    uvria_CXGSShaderBuilder_AnalyseParameters(este, pedacos, total, &lista.partes[0]);
    if (com_vertice && este->linguagem != UVRIA_GLSL) saida = uvria_CXGSShaderBuilder_BuildVSOutputStruct(este, saida, &lista.partes[0]);

    strcat(saida, "struct PSTEMP\n{\n");
    bool tem_cor = false;
    for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
        const uvria_ParametroShader_3 *p = parametro(&lista, i);
        if (!(p->em_pixel & UVRIA_PIX_RASCUNHO)) continue;
        lista_rascunho(saida, p);
        if (!strcmp(p->nome, "vColour0")) tem_cor = true;
    }
    strcat(saida, "};\n");
    saida = fim(saida);

    if (este->linguagem == UVRIA_GLSL) {
        for (int32_t i = 0; i < UVRIA_MAX_PARAMETROS; i++) {
            const uvria_ParametroShader_3 *p = parametro(&lista, i);
            if (!(p->em_vertice & UVRIA_VTX_SAIDA) || !strcmp(p->nome, "vPosition")) continue;
            sprintf(saida, "\tvarying %s\tv_%s;\n", p->tipo, p->nome);
            saida = fim(saida);
        }
    } else {
        strcat(saida, "struct PSOUT_PIX\t\t\t\n{\t\t\t\t\t\t\t\n");
        strcat(saida, "\tfloat4 vColour0\t\t\t\t: COLOR0;\n");
        strcat(saida, "};\n\n");
        saida = fim(saida);
    }
    for (int32_t i = 0; i < total; i++) {
        strcat(saida, pedacos[i]->comum_pixel);
        saida = fim(saida);
    }
    strcat(saida, este->linguagem == UVRIA_GLSL ? "void main()\n{\n\tPSTEMP Output;\n\n" : "PSOUT_PIX PSShaderEntry( VSOUT_VTX Input )\n{\n\tPSTEMP Output;\n\tPSOUT_PIX RealOutput;\n\n");
    saida = fim(saida);
    for (int32_t i = 0; i < total; i++)
        saida = poe_codigo(saida, "//////////////////////////// Pixel fragment '%s' ////////////////////////////\n\t{\n", pedacos[i]->nome, pedacos[i]->codigo_pixel);
    if (este->linguagem == UVRIA_GLSL) strcat(saida, "\tgl_FragColor = Output.vColour0;\n}\n\n");
    else {
        strcat(saida, tem_cor ? "RealOutput.vColour0 = saturate(Output.vColour0);\n" : "RealOutput.vColour0 = float4(1,1,1,1);\n");
        strcat(saida, "\treturn RealOutput;\n}\n\n");
    }
    return este->erro;
}
