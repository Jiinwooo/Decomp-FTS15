/* Estado de tela, desenho imediato e criação dos gestores gráficos. */
#include "uvria_pontos.h"
typedef struct { _Alignas(void *) uint8_t bytes[sizeof(void *)==4?36:72]; } uvria_MutexGraphics_2;
typedef struct {
    uint16_t capacidade,usados;
    void *pool,*materiais,*preparar,*ctx_preparar,*restaurar,*ctx_restaurar,*trocar,*ctx_trocar;
    uvria_MutexGraphics_2 mutex;int32_t atual;
} uvria_MaterialGraphics_2;
UVRIA_TAMANHO32(uvria_MaterialGraphics_2,0x4c);
typedef struct {
    void *entradas;int total,capacidade;uint32_t ativos;
    uvria_MutexGraphics_2 mutex;
} uvria_TextureGraphics_2;
UVRIA_TAMANHO32(uvria_TextureGraphics_2,0x34);
UVRIA_JOGO(g_viewFramebuffer) extern uint32_t uvria_framebuffer_tela;
UVRIA_JOGO(dado_00890808) extern int32_t uvria_tela_largura;
UVRIA_JOGO(dado_0089080c) extern int32_t uvria_tela_altura;
UVRIA_JOGO(dado_006cffb4) extern int32_t uvria_cache_depth_texture;
UVRIA_JOGO(g_iMaxMaterials) extern uint32_t uvria_g_iMaxMaterials;
UVRIA_JOGO(g_iMaxTextures) extern int32_t uvria_g_iMaxTextures;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(XGS_pMtlL) extern uvria_MaterialGraphics_2 *uvria_XGS_pMtlL;
UVRIA_JOGO(XGS_pTex) extern uvria_TextureGraphics_2 *uvria_XGS_pTex;
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(glDrawElements) extern void uvria_glDrawElements(uint32_t,int32_t,uint32_t,const void *);
UVRIA_JOGO(glDrawArrays) extern void uvria_glDrawArrays(uint32_t,int,int);
UVRIA_JOGO(glGetString) extern const char *uvria_glGetString(uint32_t);
UVRIA_JOGO(glGetIntegerv) extern void uvria_glGetIntegerv(uint32_t,int32_t *);
UVRIA_JOGO(glEnableVertexAttribArray) extern void uvria_glEnableVertexAttribArray(uint32_t);
UVRIA_JOGO(_Z20XGSGraphics_SetupFVFjPvi) extern void uvria_XGSGraphics_SetupFVF(unsigned,void *,int);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool);
UVRIA_JOGO(_Z33XGSGraphicsAndroid_AssessHardwarev) extern void uvria_XGSGraphicsAndroid_AssessHardware(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN19CXGSMaterialManagerC2Et) extern uvria_MaterialGraphics_2 *uvria_CXGSMaterialManager_cria(uvria_MaterialGraphics_2 *,uint16_t);
UVRIA_JOGO(_ZN18CXGSTextureManagerC2Ei) extern uvria_TextureGraphics_2 *uvria_CXGSTextureManager_cria(uvria_TextureGraphics_2 *,int);
UVRIA_JOGO(_ZN16CXGSTextureCache10InitialiseEv) extern void uvria_CXGSTextureCache_Initialise(void);
UVRIA_JOGO(_Z16XGS3D_Initializev) extern void uvria_XGS3D_Initialize(void);
static void desenha(int primitiva,int formato,int total,void *indices)
{
    unsigned tipo=(uint32_t)formato&0xf0000u;
    if(tipo==0x20000)uvria_glDrawElements(primitiva,total,0x1401,indices);
    else if(tipo==0x10000)uvria_glDrawElements(primitiva,total,0x1403,indices);
    else uvria_glDrawArrays(primitiva,0,total);
}
/* _Z30XGSGraphics_DrawVolatileArray2iiiPv @0039e454
*/
void uvria_XGSGraphics_DrawVolatileArray2(int primitiva,int formato,int total,void *indices)
{
    desenha(primitiva,formato,total,indices);
}
/* _Z28XGSGraphicsAndroid_SetScreenii @0039d1c4 */
void uvria_XGSGraphicsAndroid_SetScreen(int largura,int altura)
{
    uvria_tela_largura=largura;uvria_tela_altura=altura;
    uvria_glGetIntegerv(0x8ca6,(int32_t *)&uvria_framebuffer_tela);
}
/* _Z33XGSGraphics_DepthTextureSupportedv @0039e554
*/
bool uvria_XGSGraphics_DepthTextureSupported(void)
{
    if(uvria_cache_depth_texture==-1)
        uvria_cache_depth_texture=strstr(uvria_glGetString(0x1f03),"GL_OES_depth_texture")!=NULL;
    return uvria_cache_depth_texture==1;
}
/* _Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii @0039e488
*/
void uvria_XGSGraphics_DrawVolatileArray(int primitiva,int formato,int total,void *indices,int ignorado,void *vertices,int passo,int ignorado2)
{
    (void)ignorado;(void)ignorado2;
    uvria_XGSGraphics_SetupFVF((unsigned)formato,vertices,passo);
    uvria_XGSApplyShaderConstants(false);
    desenha(primitiva,formato,total,indices);
}
/* _Z21XGSGraphicsInitializeii @0039d878
*/
void uvria_XGSGraphicsInitialize(int largura,int altura)
{
    (void)largura;(void)altura;
    uvria_XGSGraphicsAndroid_AssessHardware();
    uvria_XGS_eGraphicsState=1;
    uvria_XGS_pMtlL=uvria_CXGSMaterialManager_cria(uvria_novo(sizeof(uvria_MaterialGraphics_2),0,0),(uint16_t)uvria_g_iMaxMaterials);
    uvria_XGS_pTex=uvria_CXGSTextureManager_cria(uvria_novo(sizeof(uvria_TextureGraphics_2),0,0),uvria_g_iMaxTextures);
    uvria_glGetIntegerv(0x8ca6,(int32_t *)&uvria_framebuffer_tela);
    uvria_CXGSTextureCache_Initialise();
    memset(&uvria_XGSInternalIdentity,0,sizeof uvria_XGSInternalIdentity);
    for(int i=0;i<4;i++)uvria_XGSInternalIdentity.m[i][i]=1.0f;
    uvria_XGS3D_Initialize();
    uvria_glEnableVertexAttribArray(0);
}
