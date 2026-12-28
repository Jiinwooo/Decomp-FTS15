/* Rotinas gerais de inicialização gráfica e encerramento. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t desconhecido_0;} uvria_ImagensSoccer_2;
typedef struct {uint8_t desconhecido_0;} uvria_RNGSoccer_2;
typedef struct {uint8_t desconhecido_0;} uvria_TexturaSoccer_2;
typedef struct {
    uint32_t tipo, filtro; uintptr_t desconhecido_8; uint32_t formato;
    uint8_t desconhecido_10[16];
} uvria_OpcoesFonteSoccer_2;
UVRIA_TAMANHO32(uvria_OpcoesFonteSoccer_2,32);
typedef struct {uint8_t desconhecido_0[4];uvria_OpcoesFonteSoccer_2 opcoes;} uvria_OpcoesGlobaisSoccer_2;
typedef struct {uint8_t desconhecido_0[0x24],formato;} uvria_EspecSoccer_2;

UVRIA_JOGO(_ZN11CMatchSetup9MatchKillEv) extern void uvria_CMatchSetup_MatchKill(void);
UVRIA_JOGO(_ZN13CXNetworkGame8GameKillEv) extern void uvria_CXNetworkGame_GameKill(void);
UVRIA_JOGO(_ZN14CLoadingScreen8ShutdownEb) extern void uvria_CLoadingScreen_Shutdown(bool a);
UVRIA_JOGO(_Z12Context_Exitv) extern void uvria_Context_Exit(void);
UVRIA_JOGO(_ZN23CXGSDisplayAchievements8ShutdownEv) extern void uvria_CXGSDisplayAchievements_Shutdown(void);
UVRIA_JOGO(_Z12UtilClosePaki) extern void uvria_UtilClosePak(int i);
UVRIA_JOGO(_ZN10CDownloads11ShutDownAllEv) extern void uvria_CDownloads_ShutDownAll(void);
UVRIA_JOGO(_ZN20CLeaderboardDownload8ShutDownEv) extern void uvria_CLeaderboardDownload_ShutDown(void);
UVRIA_JOGO(_Z15SNDGEN_Shutdownv) extern void uvria_SNDGEN_Shutdown(void);
UVRIA_JOGO(_ZN7CSeason8ShutdownEb) extern void uvria_CSeason_Shutdown(bool a);
UVRIA_JOGO(_ZN18CPlayerDevelopment8ShutdownEv) extern void uvria_CPlayerDevelopment_Shutdown(void);
UVRIA_JOGO(_ZN9CDataBase8ShutdownEv) extern void uvria_CDataBase_Shutdown(void);
UVRIA_JOGO(_ZN13CXGSBannerAds8ShutdownEv) extern void uvria_CXGSBannerAds_Shutdown(void);
UVRIA_JOGO(_ZN17CXGSInterstitials8ShutdownEv) extern void uvria_CXGSInterstitials_Shutdown(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos8ShutdownEv) extern void uvria_CXGSRewardedVideos_Shutdown(void);
UVRIA_JOGO(_ZN12CUnlockables8ShutdownEv) extern void uvria_CUnlockables_Shutdown(void);
UVRIA_JOGO(_ZN8CCredits8ShutdownEv) extern void uvria_CCredits_Shutdown(void);
UVRIA_JOGO(_ZN10CFEEffects8ShutdownEv) extern void uvria_CFEEffects_Shutdown(void);
UVRIA_JOGO(_ZN22CFESOnlineLeaderboards23DeleteLeaderboardsCacheEv) extern void uvria_CFESOnlineLeaderboards_DeleteLeaderboardsCache(void);
UVRIA_JOGO(_ZN5CUI3D8ShutdownEv) extern void uvria_CUI3D_Shutdown(void);
UVRIA_JOGO(_ZN10CGfxPlayer20ShutdownBatchManagerEv) extern void uvria_CGfxPlayer_ShutdownBatchManager(void);
UVRIA_JOGO(_ZN9CGfxPitch12ShutdownBaseEv) extern void uvria_CGfxPitch_ShutdownBase(void);
UVRIA_JOGO(_ZN10CGfxShadow8ShutdownEv) extern void uvria_CGfxShadow_Shutdown(void);
UVRIA_JOGO(_Z18GFXRENDER_Shutdownv) extern void uvria_GFXRENDER_Shutdown(void);
UVRIA_JOGO(_Z24GFXAID_MoveIndicatorKillv) extern void uvria_GFXAID_MoveIndicatorKill(void);
UVRIA_JOGO(_Z26GFXAID_BounceIndicatorKillv) extern void uvria_GFXAID_BounceIndicatorKill(void);
UVRIA_JOGO(_Z22GFXAID_OffsideLineFreev) extern void uvria_GFXAID_OffsideLineFree(void);
UVRIA_JOGO(_Z32GFXAID_PlayerDirectionMarkerKillv) extern void uvria_GFXAID_PlayerDirectionMarkerKill(void);
UVRIA_JOGO(_ZN16CGfxGlareManager8ShutdownEv) extern void uvria_CGfxGlareManager_Shutdown(void);
UVRIA_JOGO(_Z20GFXNET_GoalFrameKillv) extern void uvria_GFXNET_GoalFrameKill(void);
UVRIA_JOGO(_ZN7CGfxNIS8ShutdownEv) extern void uvria_CGfxNIS_Shutdown(void);
UVRIA_JOGO(_ZN13CGfxCharacter8ShutdownEv) extern void uvria_CGfxCharacter_Shutdown(void);
UVRIA_JOGO(_ZN12CAnimManager16UnloadAnimationsEv) extern void uvria_CAnimManager_UnloadAnimations(void);
UVRIA_JOGO(_ZN9CFEImages11GetInstanceEv) extern uvria_ImagensSoccer_2 *uvria_CFEImages_GetInstance(void);
UVRIA_JOGO(_ZN9CFEImages4FreeEv) extern void uvria_CFEImages_Free(uvria_ImagensSoccer_2 *este);
UVRIA_JOGO(_ZN17FootballAnalytics8ShutdownEv) extern void uvria_FootballAnalytics_Shutdown(void);
UVRIA_JOGO(_ZN10CMyProfile8ShutDownEv) extern void uvria_CMyProfile_ShutDown(void);

UVRIA_JOGO(g_bExitSafeMode) extern bool uvria_g_bExitSafeMode;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobaisSoccer_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecSoccer_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_RNGSoccer_2 *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN8CContext17ResolveScreenDimsEv) extern void uvria_CContext_ResolveScreenDims(void);
UVRIA_JOGO(_ZN16CXGSTextureCache13SetInitParamsEjjjPFvPP11CXGSTextureE) extern void uvria_CXGSTextureCache_SetInitParams(uint32_t a,uint32_t b,uint32_t c,void (*callback)(uvria_TexturaSoccer_2 **));
UVRIA_JOGO(_Z37XGSGraphics_SetGlobalVertexBufferSizei) extern void uvria_XGSGraphics_SetGlobalVertexBufferSize(int a);
UVRIA_JOGO(_Z33XGSGraphicsInitialize_SetBufSizesii) extern void uvria_XGSGraphicsInitialize_SetBufSizes(int a,int b);
UVRIA_JOGO(_Z21XSYS_WriteMemHeapDumpi) extern void uvria_XSYS_WriteMemHeapDump(int a);
UVRIA_JOGO(_Z13XGSInitializeiibb) extern void uvria_XGSInitialize(int a,int b,bool c,bool d);
UVRIA_JOGO(_Z19XSYS_InitFileSystem15EDataFileSystem) extern void uvria_XSYS_InitFileSystem(int modo);
UVRIA_JOGO(_Z40XGSTexHandle_InstallStandardFileHandlersv) extern void uvria_XGSTexHandle_InstallStandardFileHandlers(void);
UVRIA_JOGO(_Z21XGS2D_BatchInitialisehj) extern void uvria_XGS2D_BatchInitialise(uint8_t a,uint32_t b);
UVRIA_JOGO(_Z24GFXSPEC_InitGraphicsSpecv) extern void uvria_GFXSPEC_InitGraphicsSpec(void);
UVRIA_JOGO(time) extern intptr_t uvria_time(intptr_t *saida);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator4SeedEj) extern void uvria_CXGSRandomNumberGenerator_Seed(uvria_RNGSoccer_2 *este,uint32_t seed);
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6GetIntEv) extern int uvria_CXGSRandomNumberGenerator_GetInt(uvria_RNGSoccer_2 *este);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int seed);
UVRIA_JOGO(_Z12XGSFont_Initi) extern void uvria_XGSFont_Init(int a);
UVRIA_JOGO(_Z15XGSFont_AddFonttPKcRK18CXGSTexLoadOptionsi) extern void uvria_XGSFont_AddFont(uint16_t fonte,const char *nome,const uvria_OpcoesFonteSoccer_2 *opcoes,int a);
UVRIA_JOGO(_Z14GFXRENDER_Initv) extern void uvria_GFXRENDER_Init(void);
UVRIA_JOGO(_Z10FTS2D_Initv) extern void uvria_FTS2D_Init(void);
UVRIA_JOGO(_Z12Context_Initv) extern void uvria_Context_Init(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool b);
UVRIA_JOGO(_ZN8CXGSTime12UpdateTimersEv) extern void uvria_CXGSTime_UpdateTimers(void);
UVRIA_JOGO(_ZN9CFEImages13LoadAtlasDataEv) extern void uvria_CFEImages_LoadAtlasData(uvria_ImagensSoccer_2 *este);
UVRIA_JOGO(_ZN7CConfig9SetABUserEv) extern void uvria_CConfig_SetABUser(void);

/* _Z11Soccer_Killv @0019a030
 * Apenas encerra subsistemas pelas mesmas rotinas originais, sem modificar autenticação, perfis ou desbloqueios.
*/
void uvria_Soccer_Kill(void)
{
    uvria_CMatchSetup_MatchKill();
    uvria_CXNetworkGame_GameKill();
    uvria_CLoadingScreen_Shutdown(true);
    uvria_Context_Exit();
    uvria_CXGSDisplayAchievements_Shutdown();
    uvria_UtilClosePak(0);uvria_UtilClosePak(1);uvria_UtilClosePak(2);
    uvria_CDownloads_ShutDownAll();
    uvria_CLeaderboardDownload_ShutDown();
    uvria_SNDGEN_Shutdown();
    uvria_CSeason_Shutdown(true);
    uvria_CPlayerDevelopment_Shutdown();
    uvria_CDataBase_Shutdown();
    uvria_CXGSBannerAds_Shutdown();
    uvria_CXGSInterstitials_Shutdown();
    uvria_CXGSRewardedVideos_Shutdown();
    uvria_CUnlockables_Shutdown();
    uvria_CCredits_Shutdown();
    uvria_CFEEffects_Shutdown();
    uvria_CFESOnlineLeaderboards_DeleteLeaderboardsCache();
    uvria_CUI3D_Shutdown();
    uvria_CGfxPlayer_ShutdownBatchManager();
    uvria_CGfxPitch_ShutdownBase();
    uvria_CGfxShadow_Shutdown();
    uvria_GFXRENDER_Shutdown();
    uvria_GFXAID_MoveIndicatorKill();
    uvria_GFXAID_BounceIndicatorKill();
    uvria_GFXAID_OffsideLineFree();
    uvria_GFXAID_PlayerDirectionMarkerKill();
    uvria_CGfxGlareManager_Shutdown();
    uvria_GFXNET_GoalFrameKill();
    uvria_CGfxNIS_Shutdown();
    uvria_CGfxCharacter_Shutdown();
    uvria_CAnimManager_UnloadAnimations();
    uvria_CFEImages_Free(uvria_CFEImages_GetInstance());
    uvria_FootballAnalytics_Shutdown();
    uvria_CMyProfile_ShutDown();
}

/* _Z11Soccer_Initv @00199b44
*/
void uvria_Soccer_Init(void)
{
    uvria_CContext_ResolveScreenDims();
    if(!uvria_g_bExitSafeMode)uvria_CXGSTextureCache_SetInitParams(0x80,0xa00000,0,0);
    uvria_XGSGraphics_SetGlobalVertexBufferSize(0x20000);
    uvria_XGSGraphicsInitialize_SetBufSizes(0x200,0x200);
    uvria_XSYS_WriteMemHeapDump(-1);
    uvria_XGSInitialize(0,0,true,true);
    uvria_XSYS_WriteMemHeapDump(-1);
    uvria_XSYS_InitFileSystem(0);
    uvria_XGSTexHandle_InstallStandardFileHandlers();
    if(!uvria_g_bExitSafeMode)uvria_XGS2D_BatchInitialise(16,0x4000);
    uvria_GFXSPEC_InitGraphicsSpec();
    uint32_t seed=(uint32_t)uvria_time(0);
    uvria_CXGSRandomNumberGenerator_Seed(uvria_CXGSRandom_s_pDefaultRNG,seed);
    uvria_XSYS_RandomSetSeed(uvria_CXGSRandomNumberGenerator_GetInt(uvria_CXGSRandom_s_pDefaultRNG));
    uvria_XGSFont_Init(8);
    uvria_OpcoesFonteSoccer_2 p=uvria_g_tGlobalTexLoadOptions.opcoes;
    p.tipo=2;p.filtro=2;p.formato=uvria_GFXSPEC_pSpecification->formato;
    uvria_XGSFont_AddFont(0,"PKG:/Data/Text/gamefont",&p,0);
    uvria_XGSFont_AddFont(1,"PKG:/Data/Text/shirtnumber_0",&p,0);
    uvria_XGSFont_AddFont(2,"PKG:/Data/Text/shirtnumber_1",&p,0);
    uvria_XGSFont_AddFont(3,"PKG:/Data/Text/shirtnumber_2",&p,0);
    uvria_XGSFont_AddFont(4,"PKG:/Data/Text/shirtnumber_3",&p,0);
    uvria_GFXRENDER_Init();
    uvria_FTS2D_Init();
    uvria_Context_Init();
    uvria_Context_SwitchTo(0,true);
    uvria_CXGSTime_UpdateTimers();
    uvria_CFEImages_LoadAtlasData(uvria_CFEImages_GetInstance());
    uvria_CConfig_SetABUser();
}
