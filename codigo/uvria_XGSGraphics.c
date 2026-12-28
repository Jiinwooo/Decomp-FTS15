/* Estado portátil do renderizador Android e cálculo do formato de vértice. */
#include "uvria_CXGSTextureManager.h"
typedef struct {
    uint8_t stencil,cliente_vbo,map_buffer,reservado_03,nota_rtt,sem_mipmap,anisotropia,reservado_07;
    int32_t largura,altura; float tamanho_tela; int32_t nivel_vertices;
} uvria_GraficosAndroid;
UVRIA_LAYOUT_FIXO(uvria_GraficosAndroid,largura,8);
UVRIA_LAYOUT_FIXO(uvria_GraficosAndroid,tamanho_tela,0x10);
UVRIA_LAYOUT_FIXO(uvria_GraficosAndroid,nivel_vertices,0x14);
UVRIA_JOGO(dado_00890800) extern uvria_GraficosAndroid uvria_tem_stencil;
UVRIA_JOGO(g_iMaxTextures) extern int32_t uvria_g_iMaxTextures;
UVRIA_JOGO(g_iMaxMaterials) extern int32_t uvria_g_iMaxMaterials;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN18CXGSTextureManagerD2Ev) extern uvria_GestorTexturas *uvria_CXGSTextureManager_destroi(uvria_GestorTexturas *);
UVRIA_JOGO(_ZN19CXGSMaterialManagerD1Ev) extern void *uvria_CXGSMaterialManager_destroi(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN16CXGSTextureCache8ShutdownEv) extern void uvria_CXGSTextureCache_Shutdown(void);
UVRIA_JOGO(_Z13XGS3D_Cleanupv) extern void uvria_XGS3D_Cleanup(void);

/* _Z33XGSGraphicsInitialize_SetBufSizesii @00397e88 */
void uvria_XGSGraphicsInitialize_SetBufSizes(int texturas,int materiais)
{
    uvria_g_iMaxTextures=texturas;uvria_g_iMaxMaterials=materiais;
}

/* _Z20XGSGraphicsEnableFogb @0039d14c */
bool uvria_XGSGraphicsEnableFog(bool habilitar)
{
    return habilitar;
}

/* _Z30XGSGraphicsEnableStencilBufferb @0039d18c */
void uvria_XGSGraphicsEnableStencilBuffer(bool habilitar)
{
    uvria_tem_stencil.stencil=habilitar;
}

/* _Z33XGSGraphicsIsStencilBufferEnabledv @0039d1a8 */
uint8_t uvria_XGSGraphicsIsStencilBufferEnabled(void)
{
    return uvria_tem_stencil.stencil;
}

/* _Z32XGSGraphicsAndroid_SetScreenSizef @0039d208 */
void uvria_XGSGraphicsAndroid_SetScreenSize(float tamanho)
{
    uvria_tem_stencil.tamanho_tela=tamanho;
}

/* _Z40XGSGraphics_Android_GetVBOFallbackClientv @0039d248 */
uint8_t uvria_XGSGraphics_Android_GetVBOFallbackClient(void)
{
    return uvria_tem_stencil.cliente_vbo;
}

/* _Z41XGSGraphics_Android_GetMapBufferSupportedv @0039d268 */
uint8_t uvria_XGSGraphics_Android_GetMapBufferSupported(void)
{
    return uvria_tem_stencil.map_buffer;
}

/* _Z41XGSGraphics_Android_GetDynamicVertexLevelv @0039d290 */
int32_t uvria_XGSGraphics_Android_GetDynamicVertexLevel(void)
{
    return uvria_tem_stencil.nivel_vertices;
}

/* _Z32XGSGraphics_Android_GetRTTRatingv @0039d2f4 */
uint8_t uvria_XGSGraphics_Android_GetRTTRating(void)
{
    return uvria_tem_stencil.nota_rtt;
}

/* _Z35XGSGraphics_Android_GetNoMipMappingv @0039d314 */
uint8_t uvria_XGSGraphics_Android_GetNoMipMapping(void)
{
    return uvria_tem_stencil.sem_mipmap;
}

/* _Z43XGSGraphics_Android_GetAnisotropicSupportedv @0039d354 */
uint8_t uvria_XGSGraphics_Android_GetAnisotropicSupported(void)
{
    return uvria_tem_stencil.anisotropia;
}

/* _Z18XGSGraphicsCleanupv @0039d970 */
void uvria_XGSGraphicsCleanup(void)
{
    uvria_XGS_eGraphicsState=0;
    if(uvria_XGS_pTex){uvria_apaga(uvria_CXGSTextureManager_destroi(uvria_XGS_pTex));uvria_XGS_pTex=NULL;}
    if(uvria_XGS_pMtlL){uvria_apaga(uvria_CXGSMaterialManager_destroi(uvria_XGS_pMtlL));uvria_XGS_pMtlL=NULL;}
    uvria_CXGSTextureCache_Shutdown();uvria_XGS3D_Cleanup();
}

/* _Z26XGSGraphics_GetScreenWidthv @0039e504 */
int uvria_XGSGraphics_GetScreenWidth(void)
{
    return uvria_tem_stencil.largura;
}

/* _Z27XGSGraphics_GetScreenHeightv @0039e524 */
int uvria_XGSGraphics_GetScreenHeight(void)
{
    return uvria_tem_stencil.altura;
}

/* _Z37XGSGraphics_SetGlobalVertexBufferSizei @0039e548 */
int uvria_XGSGraphics_SetGlobalVertexBufferSize(int tamanho)
{
    return tamanho;
}

/* _Z34XGSGraphicsInitialize_FogIsEnabledv @0039e5bc */
bool uvria_XGSGraphicsInitialize_FogIsEnabled(void)
{
    return false;
}

/* _Z31XGSGraphics_CalculateVertexSizeiPiS_ @0039de50
*/
int uvria_XGSGraphics_CalculateVertexSize(uint32_t formato,int *indices,int *passo)
{
    static const uint8_t bytes_posicao[16]={0,12,8,4,8,8};
    unsigned posicao=formato&15u,cor=(formato>>4)&15u,uv=(formato>>8)&15u;
    unsigned normal=(formato>>12)&15u,tipo_indice=(formato>>16)&15u;
    unsigned tangente=(formato>>20)&15u,camadas=(formato>>24)&15u;
    int bytes=bytes_posicao[posicao];
    if(normal>=1 && normal<=3) bytes+=16-(int)normal*4;
    if(cor==1) bytes+=4;
    int bytes_uv=uv==1 ? 8 : uv==2 ? 4 : 0;
    bytes+=bytes_uv; if(camadas==2) bytes+=bytes_uv;
    if(tangente>=1 && tangente<=3) bytes+=16-(int)tangente*4;
    if(indices) *indices=tipo_indice==1 ? 2 : tipo_indice==2 ? 1 : 0;
    if(passo) *passo=4;
    return bytes;
}
