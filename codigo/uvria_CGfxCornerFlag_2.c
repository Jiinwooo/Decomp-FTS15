/* Bandeiras de escanteio e textura do emblema do time mandante. */
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
typedef struct { uvria_CXGSVector32 centro;float raio,raio2; } uvria_EsferaFlag_2;
typedef void (*uvria_MaterialFlag_2)(const void *,int,uvria_CXGSTexture **,void *);
UVRIA_JOGO(_ZN14CGfxCornerFlag9ms_pModelE) extern void *uvria_CGfxCornerFlag_ms_pModel;
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaFlag_2 *,bool *);
UVRIA_JOGO(_ZN14CGfxCornerFlag20CornerFlagMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxCornerFlag_CornerFlagMaterialCB(const void *,int,uvria_CXGSTexture **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_MaterialFlag_2,void *,void *,void *);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);
/* Mutantes: vetor local de cinco elementos equivalente, só quatro usados. */
/* _ZN14CGfxCornerFlag6RenderEv @0015cc10 */
void uvria_CGfxCornerFlag_Render(void){
    const uvria_EsferaFlag_2 e[4]={{{37,0.5f,-55},0.5f,0.25f},{{-37,0.5f,-55},0.5f,0.25f},{{37,0.5f,55},0.5f,0.25f},{{-37,0.5f,55},0.5f,0.25f}};
    int i;
    for(i=0;i<4;i++)if(uvria_CXGSCamera_IsSphereInFrustum(&e[i],NULL))break;
    if(i==4)return;
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxCornerFlag_CornerFlagMaterialCB,NULL,NULL,NULL);
    if(uvria_CGfxCornerFlag_ms_pModel)uvria_CXGSModel_Render(uvria_CGfxCornerFlag_ms_pModel,NULL,-1.0f);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}

#include "uvria_FTS2D.h"
#include "uvria_CMatchSetup.h"
typedef struct {int desconhecido;uvria_OpcoesTextura opcoes;} uvria_OpGlobFlag_2;
typedef struct { _Alignas(void *) uint8_t bytes[sizeof(void *)==4?36:72]; } uvria_MutexFlag_2;
UVRIA_JOGO(_ZN14CGfxCornerFlag10m_pFlagTexE) extern uvria_CXGSTexture *uvria_textura_bandeira;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpGlobFlag_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN8CContext14s_tRenderMutexE) extern uvria_MutexFlag_2 uvria_CContext_s_tRenderMutex;
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *,const uvria_OpcoesTextura *,bool,bool);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem,int,bool,int,int,int);
UVRIA_JOGO(_ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode) extern void uvria_CResourceManager_CreateRenderToTexture(void **alvo,int,int,int,unsigned,int,int);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN19CXGSRenderToTexture20BeginRenderToTextureEb) extern void uvria_CXGSRenderToTexture_BeginRenderToTexture(void *,bool);
UVRIA_JOGO(_ZN19CXGSRenderToTexture18EndRenderToTextureEbbb) extern void *uvria_CXGSRenderToTexture_EndRenderToTexture(void *,bool,bool,bool);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool,uint32_t,bool,bool,int);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffffff) extern void uvria_CXGSCamera_SetOrthographic_limites(float,float,float,float,float,float);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *,uint16_t);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float,float,float,float,uint32_t,float,float,float);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
/* _ZN14CGfxCornerFlag4InitEv @0015c9cc
*/
void uvria_CGfxCornerFlag_Init(void){
 uvria_CGfxCornerFlag_ms_pModel=uvria_CModelManager_LoadModel("PKG:data/models/corner flag/corner_flag.xgm","PKG:data/models/corner flag/",0,true,false);
 uvria_CXGSTexture *base=uvria_CXGSTexture_LoadName("PKG:data/models/corner flag/corner_flag.png",&uvria_g_tGlobalTexLoadOptions.opcoes,true,false);
 uvria_Imagem_2d logo;
 uvria_FETU_GetTeamLogo(&logo,uvria_CMatchSetup_ms_tInfo.times[0],false,-1,-2,3);
 void *alvo=NULL;
 uvria_CResourceManager_CreateRenderToTexture(&alvo,0x8363,64,64,1,-1,1);
 if(alvo){
 uvria_XGSMutex_Lock(&uvria_CContext_s_tRenderMutex);
 uvria_CXGSRenderToTexture_BeginRenderToTexture(alvo,false);
 uvria_XGSClear(true,0,true,true,0);
 uvria_CXGSCamera_SetOrthographic_limites(-1.f,1.f,0.f,64.f,0.f,64.f);
 uvria_CXGSCamera_ApplyCameraSettings();
 uvria_XGS2D_BeginScene();uvria_XGS2D_BeginBatch();
 uvria_XGS2D_SetTexture(base,0);uvria_XGS2D_DrawTexturedRect(0,0,64,64,UINT32_MAX,0,-999999.f,-999999.f);
 uvria_XGS2D_SetTexture(logo.textura,0);uvria_XGS2D_DrawTexturedRect(0,0,64,64,UINT32_MAX,0,-999999.f,-999999.f);
 uvria_XGS2D_EndBatch();uvria_XGS2D_EndScene();
 uvria_textura_bandeira=uvria_CXGSRenderToTexture_EndRenderToTexture(alvo,true,false,false);
 uvria_XGSMutex_Unlock(&uvria_CContext_s_tRenderMutex);
 uvria_CResourceManager_DeleteRenderToTexture(alvo);
 }
 if(base){uvria_CXGSTexture_destroi(base);uvria_apaga(base);}
}
