/* Atualiza os uniformes marcados, agrupando as quatro linhas de cada matriz. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t isolado,recuo,componentes,reservado;} uvria_DescUniforme;
typedef struct {uint32_t canal[4];} uvria_RegistroUniforme;
typedef struct {uint32_t cabecalho[3];int vertice[64];int pixel[80];uint8_t desconhecido_24c[8];} uvria_ProgramaUniformes;
UVRIA_TAMANHO_FIXO(uvria_ProgramaUniformes,0x254);
UVRIA_LAYOUT_FIXO(uvria_ProgramaUniformes,pixel,0x10c);
UVRIA_JOGO(XGS_Shaders) extern uvria_ProgramaUniformes uvria_XGS_Shaders[416];
UVRIA_JOGO(g_iCurrentVertexShader) extern int uvria_g_iCurrentVertexShader;
UVRIA_JOGO(g_tConstShadowVSDesc) extern uvria_DescUniforme uvria_g_tConstShadowVSDesc[64];
UVRIA_JOGO(g_tConstShadowPSDesc) extern uvria_DescUniforme uvria_g_tConstShadowPSDesc[80];
UVRIA_JOGO(g_tConstShadowVSCache) extern uvria_RegistroUniforme uvria_g_tConstShadowVSCache[64];
UVRIA_JOGO(g_tConstShadowPSCache) extern uvria_RegistroUniforme uvria_g_tConstShadowPSCache[80];
UVRIA_JOGO(_Z10SetUniformtiPv) extern void uvria_SetUniform(uint16_t,int,void *);
typedef struct {uint32_t baixo,medio,alto;} uvria_MascaraPixel;
static void aplica(const uint32_t *mascara,const uvria_DescUniforme *desc,uvria_RegistroUniforme *cache,const int *local,unsigned total)
{
    for(unsigned base=0;base<total;base+=32){
        uint32_t ativos=mascara[base/32];if(!ativos)continue;
        for(unsigned bit=0;bit<32 && base+bit<total;bit++){
            if(!(ativos&(1u<<bit)))continue;
            unsigned indice=base+bit;uint16_t tipo=desc[indice].componentes==3?0x8b51:0x8b52;
            if(desc[indice].isolado!=1){
                unsigned recuo=desc[indice].recuo;
                if(recuo>indice || recuo>3)continue;
                indice-=recuo;bit=bit+3u-recuo;tipo=0x1000;
            }
            uvria_SetUniform(tipo,local[indice],&cache[indice]);
        }
    }
}

/* _Z19XGSApplyVSConstantsPKj @0038c734
*/
void uvria_XGSApplyVSConstants(const uint32_t *mascara)
{
    int programa=uvria_g_iCurrentVertexShader;
    if(programa!=-1)aplica(mascara,uvria_g_tConstShadowVSDesc,uvria_g_tConstShadowVSCache,uvria_XGS_Shaders[programa].vertice,64);
}

/* _Z19XGSApplyPSConstantsPKj @0038ca70
*/
void uvria_XGSApplyPSConstants(const uvria_MascaraPixel *mascara)
{
    int programa=uvria_g_iCurrentVertexShader;
    if(programa!=-1){uint32_t palavras[3]={mascara->baixo,mascara->medio,mascara->alto};aplica(palavras,uvria_g_tConstShadowPSDesc,uvria_g_tConstShadowPSCache,uvria_XGS_Shaders[programa].pixel,80);}
}
