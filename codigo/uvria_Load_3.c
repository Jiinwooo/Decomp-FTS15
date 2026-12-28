/* Etapas de carregamento dos recursos de uma partida. */
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
UVRIA_JOGO(_ZN8CContext22s_iLoadGameAssetsStageE) extern int uvria_CContext_s_iLoadGameAssetsStage;
UVRIA_JOGO(_ZN8CContext15s_bLoadCompleteE) extern bool uvria_CContext_s_bLoadComplete;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CFEImages11GetInstanceEv) extern void *uvria_CFEImages_GetInstance(void);
UVRIA_JOGO(_ZN9CFEImages14FreeAtlasCacheEb) extern void uvria_CFEImages_FreeAtlasCache(void *,bool);
UVRIA_JOGO(_ZN13CProfileFeats9CopyFeatsEv) extern void uvria_CProfileFeats_CopyFeats(uvria_CProfileFeats *);
UVRIA_JOGO(_ZN13CProfileStats18UpdatePreGameStatsEv) extern void uvria_CProfileStats_UpdatePreGameStats(uvria_CProfileStats *);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool);
UVRIA_JOGO(_ZN7CGfxEnv4InitERK10TEnvConfigib) extern void uvria_CGfxEnv_Init(const void *,int,bool);
UVRIA_JOGO(_ZN10CGfxPlayer8InitKitsEi) extern void uvria_CGfxPlayer_InitKits(int);
UVRIA_JOGO(_ZN13CGFXLensFlare4InitEf) extern void uvria_CGFXLensFlare_Init(float);
UVRIA_JOGO(_ZN14CLoadingScreen10SetPercentEf) extern void uvria_CLoadingScreen_SetPercent(float);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_Z11GFXNET_Initv) extern void uvria_GFXNET_Init(void);
UVRIA_JOGO(_Z12GFXNET_Resetv) extern void uvria_GFXNET_Reset(void);
UVRIA_JOGO(_ZN11CMatchSetup10MatchStartEv) extern void uvria_CMatchSetup_MatchStart(void);
UVRIA_JOGO(_Z24FETU_PreLoadGameTexturesv) extern void uvria_FETU_PreLoadGameTextures(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation4InitEv) extern void uvria_CGFXPrecipitation_Init(void);
UVRIA_JOGO(_ZN10CGfxPlayer20LoadBuildKitTexturesEv) extern void uvria_CGfxPlayer_LoadBuildKitTextures(void);
UVRIA_JOGO(_ZN10CGfxPlayer20FreeBuildKitTexturesEv) extern void uvria_CGfxPlayer_FreeBuildKitTextures(void);
UVRIA_JOGO(_ZN16CGfxStadiumProps4InitEv) extern void uvria_CGfxStadiumProps_Init(void);
UVRIA_JOGO(_ZN10CGfxShadow8InitGameEv) extern void uvria_CGfxShadow_InitGame(void);
UVRIA_JOGO(_ZN11CGfxAdboard4InitEv) extern void uvria_CGfxAdboard_Init(void);
UVRIA_JOGO(_ZN10CGfxPlayer15InitPlayersGameEv) extern void uvria_CGfxPlayer_InitPlayersGame(void);
UVRIA_JOGO(_ZN7CGfxNIS4InitEv) extern void uvria_CGfxNIS_Init(void);
UVRIA_JOGO(_Z12GFXBALL_Initv) extern void uvria_GFXBALL_Init(void);
UVRIA_JOGO(_ZN6CGFXFX4InitEv) extern void uvria_CGFXFX_Init(void);
UVRIA_JOGO(_ZN7CGfxSky4InitEv) extern void uvria_CGfxSky_Init(void);
UVRIA_JOGO(_ZN10CGfxGravel4InitEv) extern void uvria_CGfxGravel_Init(void);
UVRIA_JOGO(_ZN14CGfxCornerFlag4InitEv) extern void uvria_CGfxCornerFlag_Init(void);
UVRIA_JOGO(_ZN17CGfxCameraFlashes4InitEv) extern void uvria_CGfxCameraFlashes_Init(void);
UVRIA_JOGO(_ZN12CGraphicsHUD4InitEv) extern void uvria_CGraphicsHUD_Init(void);
/* _Z14LoadGameAssetsv @0019aaac
*/
void uvria_LoadGameAssets(void){
    if(uvria_CContext_s_iLoadGameAssetsStage==0){
        uvria_CXGSTextureCache_EmptyCache();
        uvria_CFEImages_FreeAtlasCache(uvria_CFEImages_GetInstance(),false);
        uvria_CProfileFeats_CopyFeats(&uvria_MP_cMyProfile.conquistas);
        uvria_GFXNET_Init();uvria_GFXNET_Reset();uvria_CMatchSetup_MatchStart();
    }
    if(uvria_CContext_s_iLoadGameAssetsStage==1){
        uvria_FETU_PreLoadGameTextures();uvria_GFXSCENE_Apply(false);uvria_CGFXPrecipitation_Init();
    }
    if(uvria_CContext_s_iLoadGameAssetsStage==2)uvria_CGfxPlayer_LoadBuildKitTextures();
    if(uvria_CContext_s_iLoadGameAssetsStage==3)uvria_CGfxPlayer_InitKits(0);
    if(uvria_CContext_s_iLoadGameAssetsStage==4)uvria_CGfxPlayer_InitKits(1);
    if(uvria_CContext_s_iLoadGameAssetsStage==5)uvria_CGfxPlayer_InitKits(2);
    if(uvria_CContext_s_iLoadGameAssetsStage==6)uvria_CGfxPlayer_InitKits(3);
    if(uvria_CContext_s_iLoadGameAssetsStage==7)uvria_CGfxPlayer_InitKits(4);
    if(uvria_CContext_s_iLoadGameAssetsStage==8)uvria_CGfxPlayer_InitKits(5);
    if(uvria_CContext_s_iLoadGameAssetsStage==9)uvria_CGfxPlayer_FreeBuildKitTextures();
    if(uvria_CContext_s_iLoadGameAssetsStage==10)uvria_CGfxStadiumProps_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==11){uvria_GFXSCENE_Apply(true);uvria_CGfxShadow_InitGame();}
    if(uvria_CContext_s_iLoadGameAssetsStage==12)uvria_CGfxAdboard_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==13)uvria_CGfxEnv_Init(&uvria_CMatchSetup_ms_tInfo.ambiente,-1,true);
    if(uvria_CContext_s_iLoadGameAssetsStage==14)uvria_CGfxPlayer_InitPlayersGame();
    if(uvria_CContext_s_iLoadGameAssetsStage==15)uvria_CGfxNIS_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==16)uvria_GFXBALL_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==17)uvria_CGFXFX_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==18)uvria_CGfxSky_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==19)uvria_CGfxGravel_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==20)uvria_CGfxCornerFlag_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==21)uvria_CGFXLensFlare_Init(1.f);
    if(uvria_CContext_s_iLoadGameAssetsStage==23)uvria_CGfxCameraFlashes_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==24)uvria_CGraphicsHUD_Init();
    if(uvria_CContext_s_iLoadGameAssetsStage==25){
        uvria_CProfileStats_UpdatePreGameStats(&uvria_MP_cMyProfile.estatisticas);uvria_CContext_s_bLoadComplete=true;
    }
    uvria_CContext_s_iLoadGameAssetsStage=(unsigned)uvria_CContext_s_iLoadGameAssetsStage+1;
    uvria_CLoadingScreen_SetPercent((float)uvria_CContext_s_iLoadGameAssetsStage*100.f/26.f);
}
