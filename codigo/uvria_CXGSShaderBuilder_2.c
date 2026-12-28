/* Construção textual de shaders: tabela de parâmetros e semânticas. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct {
    const char *tipo,*nome,*semantica;uint32_t flags;
} uvria_ParamShader_2;
typedef struct {
    char nome[32];uint8_t dados_20[32],dados_40[32];uint32_t hash;
    const char *cabecalho_vs,*cabecalho_ps,*codigo_vs,*codigo_ps;
    const uvria_ParamShader_2 *parametros;
} uvria_FragmentoShader_2;
typedef struct {
    const uvria_FragmentoShader_2 *const *fragmentos;int total;bool opcao;uint8_t desconhecido_09[3];
    int modo;void (*erro_cb)(void *,const char *,void *);void *ctx;bool erro;
} uvria_BuilderShader_2;
typedef struct {
    const char *nome,*nome_gl,*semantica;
} uvria_SemanticaShader_2;
UVRIA_TAMANHO32(uvria_ParamShader_2,16);
UVRIA_LAYOUT32(uvria_BuilderShader_2,modo,0xc);
UVRIA_LAYOUT32(uvria_FragmentoShader_2,parametros,0x74);
UVRIA_JOGO(dado_006a1520) extern const uvria_SemanticaShader_2 uvria_shader_semanticas[22];
UVRIA_JOGO(_ZN17CXGSShaderBuilder7DoErrorEPKcz) extern void uvria_CXGSShaderBuilder_DoError(uvria_BuilderShader_2 *,const char *,...);
/* _ZN17CXGSShaderBuilder9FindParamE20TShaderFragmentParamPS0_ @0038fdf0
 * Complemento oficial 1200 casos: entrada.1=texto:ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ
 * tabela.nome=[64] substituem as duas dicas de nome. A tabela chegou
 * aos 128 nomes; cobertura 69,56%, incluindo o limite e DoError. A
 * interseção dos endereços faltantes com os 800 principais é vazia.
 * Clang/ASan com tabela exata de 128 rejeita o limite mutante 129.
*/
int uvria_CXGSShaderBuilder_FindParam(uvria_BuilderShader_2 *este,uvria_ParamShader_2 entrada,uvria_ParamShader_2 *tabela){
    for(int i=0;i<128;i++){
        if(!tabela[i].nome){
            tabela[i].nome=entrada.nome;
            tabela[i].tipo=entrada.tipo;
            return i;
        }
        if(strcmp(entrada.nome,tabela[i].nome)==0){
            if(strcmp(entrada.tipo,tabela[i].tipo)!=0)
                uvria_CXGSShaderBuilder_DoError(este,"Parameter '%s' used multiple times in shader, but with differing data types!",entrada.nome);
            return i;
        }
    }
    uvria_CXGSShaderBuilder_DoError(este,"Too many parameters in shader, increase MAX_SHADER_PARAMETERS");
    return 0;
}
/* _ZN17CXGSShaderBuilder19BuildVSOutputStructEPcP20TShaderFragmentParam @003901f8
 * Principal modo=1 (800, 84,40%); complementar modo=0 com somente
 * flags zero/0x01000080/0x020000c0 (800, 69,72%). União 100%.
 * Outra prova HLSL (800, 76,14%) usa 192 zeros e duas repetições
 * de 0x80,0xc0,0x01000080,0x020000c0, para atribuição de semânticas
 * novas válidas. Excesso de 10 semânticas testado em GLSL (800).
 * Com modo HLSL e 16 semânticas novas a original já lê além da
 * tabela real de 22 (índice 23+): entrada inválida, não foi contada.
 * HLSL reprova mutantes de índice/shift, ASan rejeita limite 129.
*/
char *uvria_CXGSShaderBuilder_BuildVSOutputStruct(uvria_BuilderShader_2 *este,char *saida,uvria_ParamShader_2 *tabela){
    if(este->modo!=1)strcpy(saida+strlen(saida),"struct VSOUT_VTX\n{\n");
    int livre=0;
    for(int i=0;i<128;i++){
        uvria_ParamShader_2 *p=&tabela[i];
        if(!(p->flags&0x80))continue;
        if(!(p->flags&0x40))
            uvria_CXGSShaderBuilder_DoError(este,"Pixel shader input '%s' was not the result of a vertex shader output!",p->nome);
        if(!(p->flags>>24)){
            if(livre==10)uvria_CXGSShaderBuilder_DoError(este,"Not enough spare semantics in vertex shader output");
            p->flags|=(uint32_t)(livre++ +13)<<24;
        }
        if(este->modo==1){
            if(strcmp(p->nome,"vPosition")!=0)
                sprintf(saida+strlen(saida),"varying \t%s\tv_%s;\n",p->tipo,p->nome);
        }else sprintf(saida+strlen(saida),"\t%s\t%s\t:\t%s;\n",p->tipo,p->nome,uvria_shader_semanticas[(p->flags>>24)-1].semantica);
    }
    if(este->modo!=1)strcpy(saida+strlen(saida),"};\n");
    return saida+strlen(saida);
}
static unsigned semantica(const char *nome){
    for(unsigned i=0;i<12;i++)if(strcmp(uvria_shader_semanticas[i].nome,nome)==0)return i+1;
    return 0;
}
/* _ZN17CXGSShaderBuilder17AnalyseParametersEPPK15TShaderFragmentiP20TShaderFragmentParam @0038ff88
*/
void uvria_CXGSShaderBuilder_AnalyseParameters(uvria_BuilderShader_2 *este,const uvria_FragmentoShader_2 *const *fragmentos,int total,uvria_ParamShader_2 *tabela){
    for(int i=0;i<total;i++){
        for(int j=0;fragmentos[i]->parametros[j].flags;j++){
            int idx=uvria_CXGSShaderBuilder_FindParam(este,fragmentos[i]->parametros[j],tabela);
            uint32_t flags=fragmentos[i]->parametros[j].flags;
            uvria_ParamShader_2 *p=&tabela[idx];
            if((flags&4)&&!(p->flags&0x60)){
                p->flags|=0x20;
                unsigned s=semantica(p->nome);
                if(!s)uvria_CXGSShaderBuilder_DoError(este,"Vertex shader input '%s' is not the name of a known semantic!",p->nome);
                p->flags|=s<<16;
                flags=fragmentos[i]->parametros[j].flags;
            }
            if(flags&8){p->flags|=0x40;flags=fragmentos[i]->parametros[j].flags;}
            if((flags&1)&&!(p->flags&0x180)){
                p->flags|=0x80;
                p->flags|=semantica(p->nome)<<24;
                flags=fragmentos[i]->parametros[j].flags;
            }
            if(flags&2)p->flags|=0x100;
        }
    }
}
