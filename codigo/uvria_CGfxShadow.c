/* Textura da sombra ortográfica do estádio. */
#include "uvria_CXGSTexture.h"
UVRIA_JOGO(GFXSHADOW_pStadiumShadowTex) extern uvria_CXGSTexture *uvria_textura_sombra_estadio;
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **,int,int,int,unsigned,int,int);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,unsigned,bool,bool,int);
UVRIA_JOGO(_ZN10CGfxShadow24StadiumShadowRenderOrthoEv) extern void uvria_CGfxShadow_StadiumShadowRenderOrtho(void);
UVRIA_JOGO(_Z18FTS2D_SetBlendBlurv) extern void uvria_FTS2D_SetBlendBlur(void);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj) extern void uvria_FTS2D_DrawTexScaleCol(uvria_CXGSTexture *,float,float,float,float,unsigned);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN10CGfxShadow19StadiumShadowCreateEv @00177574 */
void uvria_CGfxShadow_StadiumShadowCreate(void)
{
    void *alvo=NULL;
    uvria_CResourceManager_CreateRenderToTexture(&alvo,0x8033,512,1024,1,-1,1);
    uvria_CXGSRenderToTexture_BeginRenderToTexture(alvo,false);
    uvria_XGSClear(true,0,true,false,0); uvria_CGfxShadow_StadiumShadowRenderOrtho();
    uvria_textura_sombra_estadio=uvria_CXGSRenderToTexture_EndRenderToTexture(alvo,true,false,true);
    uvria_CResourceManager_DeleteRenderToTexture(alvo);
}

/* _ZN10CGfxShadow19StadiumShadowRenderEv @00177610 */
void uvria_CGfxShadow_StadiumShadowRender(void)
{
    if(uvria_textura_sombra_estadio){
       uvria_FTS2D_SetBlendBlur(); uvria_FTS2D_DrawTexScaleCol(uvria_textura_sombra_estadio,0,0,512,1024,0x40000000u);
    }
}

/* _ZN10CGfxShadow21StadiumShadowShutdownEv @00177748 */
void uvria_CGfxShadow_StadiumShadowShutdown(void)
{
    if(uvria_textura_sombra_estadio){
        uvria_apaga(uvria_CXGSTexture_destroi(uvria_textura_sombra_estadio)); uvria_textura_sombra_estadio=NULL;
    }
}

#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_00[8],especial,desconhecido_09[4219]; int modo; } uvria_PartidaSombra;
UVRIA_LAYOUT32(uvria_PartidaSombra,modo,4228);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_PartidaSombra uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(dado_007064d0) extern void *uvria_sombra_alvo;
UVRIA_JOGO(GFXSHADOW_pBatch) extern void *uvria_GFXSHADOW_pBatch;
UVRIA_JOGO(_ZN21CXGSBatchModelManagerD1Ev) extern void *uvria_CXGSBatchModelManager_destroi(void *);
UVRIA_JOGO(_Z38GFXSHADOW_LookUpStadiumShadowIntensityP11CXGSTextureP12CXGSVector32fff) extern unsigned uvria_GFXSHADOW_LookUpStadiumShadowIntensity(uvria_CXGSTexture *,uvria_CXGSVector32 *inativo,float,float,float);

/* _ZN10CGfxShadow8ShutdownEv @00177680 */
void uvria_CGfxShadow_Shutdown(void)
{
    if(uvria_sombra_alvo){uvria_CResourceManager_DeleteRenderToTexture(uvria_sombra_alvo);uvria_sombra_alvo=NULL;}
    if(uvria_textura_sombra_estadio){uvria_apaga(uvria_CXGSTexture_destroi(uvria_textura_sombra_estadio));uvria_textura_sombra_estadio=NULL;}
    if(uvria_GFXSHADOW_pBatch){uvria_apaga(uvria_CXGSBatchModelManager_destroi(uvria_GFXSHADOW_pBatch));uvria_GFXSHADOW_pBatch=NULL;}
}

/* _ZN10CGfxShadow22StadiumShadowLookUpColEP11CXGSTextureP12CXGSVector32fff @00178878
*/
uint32_t uvria_CGfxShadow_StadiumShadowLookUpCol(uvria_CXGSTexture *t,uvria_CXGSVector32 *v,float x,float y,float z)
{
    if(!t) return UINT32_MAX;
    float fator=!uvria_CMatchSetup_ms_tInfo.especial && !uvria_CMatchSetup_ms_tInfo.modo ? 0.9f : 1.0f;
    uint32_t brilho=uvria_GFXSHADOW_LookUpStadiumShadowIntensity(t,v,x,y,z);
    float escalado=(float)brilho*fator;
    uint32_t vermelho=escalado>=2147483648.0f ? 2147483647u : (uint32_t)escalado;
    return 0xff000000u | brilho | (brilho<<8) | (vermelho<<16);
}


