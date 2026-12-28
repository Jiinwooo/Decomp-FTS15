/* Envio de primitivas 2D; o ponteiro de vértices permanece nativo. */
#include "uvria_CXGSTexture.h"
typedef struct {
    const void *const *vt;uint32_t tipo;bool estado,fechado;uint8_t desconhecido_0a[2];
    char *dados;uint32_t capacidade,offset,enviados,usados,passo,formato;int32_t mistura;
    uvria_CXGSTexture *textura;
} uvria_BinTexTri_2;
UVRIA_LAYOUT32(uvria_BinTexTri_2,dados,0xc);
UVRIA_LAYOUT32(uvria_BinTexTri_2,mistura,0x28);
UVRIA_TAMANHO32(uvria_BinTexTri_2,0x30);
UVRIA_JOGO(XGS2D_iVertexShader) extern int uvria_XGS2D_iVertexShader;
UVRIA_JOGO(XGS2D_iPixelShader) extern int uvria_XGS2D_iPixelShader;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z25XGS2D_Platform_SetTextureP11CXGSTexture) extern void uvria_XGS2D_Platform_SetTexture(uvria_CXGSTexture *);
UVRIA_JOGO(_ZN19CXGSMaterialManager19SetupMaterialStatesEtj) extern bool uvria_CXGSMaterialManager_SetupMaterialStates(void *,uint16_t,unsigned);
UVRIA_JOGO(_ZN19CXGSMaterialManager21RestoreMaterialStatesEt) extern void uvria_CXGSMaterialManager_RestoreMaterialStates(void *,uint16_t);
UVRIA_JOGO(_Z29XGSGraphics_DrawVolatileArrayiiiPviS_ii) extern void uvria_XGSGraphics_DrawVolatileArray(int,int,int,void *,int,void *,int,int);
/* _ZN26CXGS2D_TexturedTriangleBin5FlushEv @003766e0
*/
unsigned uvria_CXGS2D_TexturedTriangleBin_Flush(uvria_BinTexTri_2 *este){
    if(!este->usados)return 0;
    if(este->mistura==-1){
        uvria_XGSSetVertexShader(uvria_XGS2D_iVertexShader,4);
        uvria_XGSSetPixelShader(uvria_XGS2D_iPixelShader);

    }else{
        uvria_XGS2D_Platform_SetTexture(NULL);
        uvria_CXGSMaterialManager_SetupMaterialStates(uvria_XGS_pMtlL,(uint16_t)este->mistura,UINT32_MAX);
    }
    uvria_XGS2D_Platform_SetTexture(este->textura);
    uint32_t n=este->usados;
    uvria_XGSGraphics_DrawVolatileArray(4,(int)(este->formato|0x10000000u),n,NULL,n,
        este->dados+este->passo*este->enviados,este->passo,n);
    if(este->mistura!=-1)uvria_CXGSMaterialManager_RestoreMaterialStates(uvria_XGS_pMtlL,(uint16_t)este->mistura);
    este->enviados+=este->usados;este->usados=0;este->estado=false;este->fechado=false;
    return 1;
}
