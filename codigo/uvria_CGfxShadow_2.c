/* Sombras: direções de luz, caixas, alvo e composição de projeção. */
#include "uvria_pontos.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSTexture.h"
typedef struct { uint8_t desconhecido_00[8];float escala_x,escala_y; } uvria_EspecSombra_2;
typedef struct { int32_t x,y,x2,y2; } uvria_CaixaSombra_2;
typedef struct { float u,v,u2,v2; } uvria_UVSombra_2;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(GFXSHADOW_iLightCount) extern int uvria_GFXSHADOW_iLightCount;
UVRIA_JOGO(GFXSHADOW_vLightDir) extern uvria_CXGSVector32 uvria_GFXSHADOW_vLightDir[4];
UVRIA_JOGO(GFXSCENE_vLightDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vLightDir;
UVRIA_JOGO(GFXSHADOW_iBoxCount) extern int uvria_GFXSHADOW_iBoxCount;
UVRIA_JOGO(GFXSHADOW_tBox) extern uvria_CaixaSombra_2 uvria_GFXSHADOW_tBox[384];
UVRIA_JOGO(dado_007064d0) extern void *uvria_sombra_alvo;
UVRIA_JOGO(dado_007064d4) extern uvria_CXGSTexture *uvria_sombra_textura;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecSombra_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXSHADOW_iStencilMaterial) extern int uvria_GFXSHADOW_iStencilMaterial;
UVRIA_JOGO(GFXSHADOW_pBatch) extern void *uvria_GFXSHADOW_pBatch;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTextureP16CXGS2D_TextureUVt) extern void uvria_XGS2D_SetTexture_uv(uvria_CXGSTexture *,uvria_UVSombra_2 *,uint16_t);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float,float,float,float,uint32_t,float,float,float);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffffff) extern void uvria_CXGSCamera_SetOrthographic_limites(float,float,float,float,float,float);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN10CXGSCamera12SetDirectionERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_SetDirection(const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z18XGS2D_SetMatLibMtli) extern void uvria_XGS2D_SetMatLibMtl(int);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float,float);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *,int,bool);
UVRIA_JOGO(_ZN7CGfxEnv22RenderObjStaticShadowsEv) extern void uvria_CGfxEnv_RenderObjStaticShadows(void);
UVRIA_JOGO(_ZN7CGfxEnv26StadiumElementShadowRenderEi) extern void uvria_CGfxEnv_StadiumElementShadowRender(int);
UVRIA_JOGO(_ZN11CGfxAdboard12RenderShadowEv) extern void uvria_CGfxAdboard_RenderShadow(void);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture10GetTextureEv) extern uvria_CXGSTexture *uvria_CXGSRenderToTexture_GetTexture(void *);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,unsigned,bool,bool,int);
UVRIA_JOGO(_ZN10CGfxShadow16RenderAllShadowsEv) extern void uvria_CGfxShadow_RenderAllShadows(void);
/* _ZN10CGfxShadow8InitGameEv @00177344
*/
void uvria_CGfxShadow_InitGame(void)
{
    uvria_CXGSVector32 d=uvria_GFXSCENE_vLightDir;
    uvria_GFXSHADOW_vLightDir[0]=d;
    if(uvria_CMatchSetup_ms_tInfo.refletores){
        uvria_GFXSHADOW_iLightCount=4;
        uvria_GFXSHADOW_vLightDir[1]=(uvria_CXGSVector32){-d.x,d.y,-d.z};
        uvria_GFXSHADOW_vLightDir[2]=(uvria_CXGSVector32){-d.x,d.y,d.z};
        uvria_GFXSHADOW_vLightDir[3]=(uvria_CXGSVector32){d.x,d.y,-d.z};
    }else uvria_GFXSHADOW_iLightCount=1;
}
/* _ZN10CGfxShadow9BoxRenderEv @00178aec
*/
void uvria_CGfxShadow_BoxRender(void)
{
    uvria_CXGSTexture *t=uvria_sombra_textura;
    if(uvria_GFXSHADOW_iBoxCount<=0)return;
    float sx=(float)t->largura/(uvria_CContext_s_fHardwareWidth*uvria_GFXSPEC_pSpecification->escala_x);
    float sy=(float)t->altura/(uvria_CContext_s_fHardwareHeight*uvria_GFXSPEC_pSpecification->escala_y);
    for(int i=0;i<uvria_GFXSHADOW_iBoxCount;i++){
        uvria_CaixaSombra_2 *b=&uvria_GFXSHADOW_tBox[i];
        uvria_UVSombra_2 uv={(float)b->x*sx,(float)b->y*sy,(float)b->x2*sx,(float)b->y2*sy};
        uvria_XGS2D_SetTexture_uv(t,&uv,0);
        uvria_XGS2D_DrawTexturedRect((float)b->x,(float)b->y,(float)b->x2,(float)b->y2,UINT32_MAX,0,-999999.0f,-999999.0f);
    }
}
static void frente_sombra(void)
{
    uvria_glEnable(0xb44);uvria_glFrontFace(uvria_XGS_eGraphicsState==5?0x901:0x900);
}
/* _ZN10CGfxShadow20RenderStencilShadowsEv @00178c60
*/
void uvria_CGfxShadow_RenderStencilShadows(void)
{
    uvria_CXGSCamera_SetOrthographic_limites(-1,1,0,uvria_CContext_s_fHardwareHeight*uvria_GFXSPEC_pSpecification->escala_y,0,uvria_CContext_s_fHardwareWidth*uvria_GFXSPEC_pSpecification->escala_x);
    uvria_CXGSCamera_ApplyCameraSettings();
    uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();
    uvria_XGS2D_SetMatLibMtl(uvria_GFXSHADOW_iStencilMaterial);
    uvria_CGfxShadow_BoxRender();
    uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();
    frente_sombra();uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(1);
    uvria_GFXCAMERA_ApplyIngameSettings(-1,-1);
    uvria_XGS2D_SetMatLibMtl(-1);uvria_XGS2D_BeginBatch();uvria_FTS2D_SetBlendModulate();uvria_XGS2D_EndBatch();
}
/* _ZN10CGfxShadow24StadiumShadowRenderOrthoEv @0017742c */
void uvria_CGfxShadow_StadiumShadowRenderOrtho(void)
{
    uvria_CXGSCamera_SetOrthographic_limites(-30,30,75,-75,-57,57);
    uvria_CXGSVector32 frente={0,-1,0},cima={0,0,1};
    uvria_CXGSCamera_SetDirection(&frente,&cima);uvria_CXGSCamera_ApplyCameraSettings();
    uvria_GFXSHADOW_iBoxCount=0;
    uvria_CXGSBatchModelManager_Begin(uvria_GFXSHADOW_pBatch);
    uvria_CGfxEnv_RenderObjStaticShadows();
    uvria_CXGSBatchModelManager_End(uvria_GFXSHADOW_pBatch);uvria_CXGSBatchModelManager_Flush(uvria_GFXSHADOW_pBatch,-1,true);
    for(int i=0;i<10;i++)uvria_CGfxEnv_StadiumElementShadowRender(i);
    uvria_CGfxAdboard_RenderShadow();
}
/* _ZN10CGfxShadow15RenderToTextureEv @001777b4
*/
void uvria_CGfxShadow_RenderToTexture(void)
{
    uvria_glDisable(0xb44);
    if(uvria_sombra_alvo){
        uvria_CXGSRenderToTexture_BeginRenderToTexture(uvria_sombra_alvo,false);
        uvria_GFXCAMERA_ApplyIngameSettings(-1,-1);
        uvria_XGSClear(true,0,true,false,0);
        uvria_CGfxShadow_RenderAllShadows();
        uvria_CXGSRenderToTexture_EndRenderToTexture(uvria_sombra_alvo,false,false,false);
        uvria_sombra_textura=uvria_CXGSRenderToTexture_GetTexture(uvria_sombra_alvo);
    }
    frente_sombra();
}
