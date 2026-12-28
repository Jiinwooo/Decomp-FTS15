/* O contexto: a pilha de telas do menu, as trocas com a partida, os anúncios e o quadro inteiro (processar e desenhar). */
#include "uvria_CContext_16.h"
#include "uvria_CCustomData_16.h"
#include "uvria_CFESOptions.h"

UVRIA_JOGO(_ZN8CContext23s_bForcePostVIPPurchaseE) extern bool uvria_CContext_s_bForcePostVIPPurchase;
UVRIA_JOGO(_ZN8CContext15s_bLoadCompleteE) extern bool uvria_CContext_s_bLoadComplete;
UVRIA_JOGO(_ZN8CContext10s_bRunningE) extern bool uvria_CContext_s_bRunning;
UVRIA_JOGO(_ZN10CDownloads17ms_bAskedToUpdateE) extern bool uvria_CDownloads_ms_bAskedToUpdate;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog10ms_bActiveE) extern bool uvria_CFEPostMatchRewardDialog_ativo;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog13ms_bPlayVideoE) extern bool uvria_CFEPostMatchRewardDialog_ms_bPlayVideo;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bShowFullPageAdE) extern bool uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd;
UVRIA_JOGO(_ZN18CFESGameModeSelect14s_bProcessMenuE) extern bool uvria_CFESGameModeSelect_s_bProcessMenu;
UVRIA_JOGO(_ZN14CLoadingScreen10ms_bInitedE) extern bool uvria_CLoadingScreen_ms_bInited;
UVRIA_JOGO(_ZN14CLoadingScreen11ms_bStartedE) extern bool uvria_CLoadingScreen_ms_bStarted;
UVRIA_JOGO(_ZN7CReplay16s_bRecordingXVIDE) extern bool uvria_CReplay_s_bRecordingXVID;
UVRIA_JOGO(FE_bAddVideoCredits) extern bool uvria_FE_bAddVideoCredits;
UVRIA_JOGO(FE_bBackButtonPressed) extern bool uvria_FE_bBackButtonPressed;
UVRIA_JOGO(FE_bRewardDialogFromFrontend) extern bool uvria_FE_bRewardDialogFromFrontend;
UVRIA_JOGO(FE_bRewardedVideoAwardTicket) extern bool uvria_FE_bRewardedVideoAwardTicket;
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(MP_bDefaultsSet) extern bool uvria_MP_bDefaultsSet;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(g_bDeleteScreenStack) extern bool uvria_g_bDeleteScreenStack;
UVRIA_JOGO(_ZTV11CFESOptions) extern const void *const uvria_vt_CFESOptions[];
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext24s_fNativeToUniformXRatioE) extern float uvria_CContext_s_fNativeToUniformXRatio;
UVRIA_JOGO(_ZN8CContext24s_fNativeToUniformYRatioE) extern float uvria_CContext_s_fNativeToUniformYRatio;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionTime_DiffE) extern float uvria_CFEComponent_s_fTransitionTime_Diff;
UVRIA_JOGO(GFXUTIL_fHardwareScale) extern float uvria_GFXUTIL_fHardwareScale;
UVRIA_JOGO(dado_00714018) extern float uvria_atraso_medio;
UVRIA_JOGO(_ZN8CContext22s_iLoadGameAssetsStageE) extern int uvria_CContext_s_iLoadGameAssetsStage;
UVRIA_JOGO(GFXUTIL_eAspectRatio) extern int uvria_GFXUTIL_eAspectRatio;
UVRIA_JOGO(_ZN7CConfig23ms_iExpectedFileVersionE) extern int32_t uvria_CConfig_ms_iExpectedFileVersion[6];
UVRIA_JOGO(_ZN8CContext17m_iCurrentContextE) extern int32_t uvria_CContext_m_iCurrentContext;
UVRIA_JOGO(_ZN8CContext31ms_iConfigDownloadAttemptedTickE) extern int32_t uvria_CContext_ms_iConfigDownloadAttemptedTick;
UVRIA_JOGO(_ZN8CContext29ms_iConfigDownloadSuccessTickE) extern int32_t uvria_CContext_ms_iConfigDownloadSuccessTick;
UVRIA_JOGO(_ZN8CContext35ms_iDailyMatchDownloadAttemptedTickE) extern int32_t uvria_CContext_ms_iDailyMatchDownloadAttemptedTick;
UVRIA_JOGO(_ZN8CContext33ms_iDailyMatchDownloadSuccessTickE) extern int32_t uvria_CContext_ms_iDailyMatchDownloadSuccessTick;
UVRIA_JOGO(_ZN8CContext17s_eVideoAdWaitingE) extern int32_t uvria_CContext_s_eVideoAdWaiting;
UVRIA_JOGO(_ZN8CContext19s_iAdvertFrameCountE) extern int32_t uvria_CContext_s_iAdvertFrameCount;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int32_t uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(_ZN10CGameSetup8ms_iSideE) extern int32_t uvria_CGameSetup_ms_iSide[4];
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN13CXNetworkGame13ms_eErrorTypeE) extern int32_t uvria_CXNetworkGame_ms_eErrorType;
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager29s_uKeyShareStatsPacketLatencyE) extern int32_t uvria_CXNetworkKeyShareManager_s_uKeyShareStatsPacketLatency;
UVRIA_JOGO(DMC_tDailyMatchChallengeInfo) extern int32_t uvria_DMC_tDailyMatchChallengeInfo[3];
UVRIA_JOGO(FE_iVideoReward) extern int32_t uvria_FE_iVideoReward;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(dado_00714014) extern int32_t uvria_quadros_do_menu;
UVRIA_JOGO(_ZN8CXGSTime13s_uScaledTimeE) extern uint64_t uvria_CXGSTime_s_uScaledTime;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uint8_t uvria_CMatchSetup_ms_tInfo[4];
UVRIA_JOGO(_ZN21CXGSLocalNotification15ms_bInitialisedE) extern uint8_t uvria_notificacoes_iniciadas;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_16 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN16CXGSRenderTarget17ms_pCurrentTargetE) extern uvria_Janela_16 *uvria_CXGSRenderTarget_ms_pCurrentTarget;
UVRIA_JOGO(tGame) extern uvria_JogoDoContexto_16 uvria_tGame;
UVRIA_JOGO(_ZN8CContext11s_pDescTextE) extern uvria_letra *uvria_CContext_s_pDescText;
UVRIA_JOGO(_ZN8CContext12ms_pJobQueueE) extern void *uvria_CContext_ms_pJobQueue;
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN9CDataBase18GetUpdateAvailableEv) extern bool uvria_CDataBase_GetUpdateAvailable(void);
UVRIA_JOGO(_ZN10CDownloads16ConfigFileLoadedEv) extern bool uvria_CDownloads_ConfigFileLoaded(void);
UVRIA_JOGO(_ZN10CDownloads20DailyMatchFileLoadedEv) extern bool uvria_CDownloads_DailyMatchFileLoaded(void);
UVRIA_JOGO(_ZN10CDownloads17HaveNewConfigFileEv) extern bool uvria_CDownloads_HaveNewConfigFile(void);
UVRIA_JOGO(_ZN10CDownloads21HaveNewDailyMatchFileEv) extern bool uvria_CDownloads_HaveNewDailyMatchFile(void);
UVRIA_JOGO(_ZN10CDownloads21InitialiseDBDownloadsEv) extern bool uvria_CDownloads_InitialiseDBDownloads(void);
UVRIA_JOGO(_ZN10CDownloads14LoadConfigFileEv) extern bool uvria_CDownloads_LoadConfigFile(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager29ShouldShowCreditsOnThisScreenEv) extern bool uvria_CFEHelpTextManager_ShouldShowCreditsOnThisScreen(const uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager29ShouldShowTicketsOnThisScreenEv) extern bool uvria_CFEHelpTextManager_ShouldShowTicketsOnThisScreen(const uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager24ShouldShowXPOnThisScreenEv) extern bool uvria_CFEHelpTextManager_ShouldShowXPOnThisScreen(const uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN16CFELoadingDialog9GetActiveEv) extern bool uvria_CFELoadingDialog_GetActive(void);
UVRIA_JOGO(_ZN12CFESMainMenu15ApplyDBUpdateCBEiPv) extern bool uvria_CFESMainMenu_ApplyDBUpdateCB(int32_t resposta, void *dados);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN13CFESSeasonHub15ApplyDBUpdateCBEiPv) extern bool uvria_CFESSeasonHub_ApplyDBUpdateCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN8CFESShop20HaveRequestedProdutsEv) extern bool uvria_CFESShop_HaveRequestedProduts(void);
UVRIA_JOGO(_ZN9CFEScreen11HasHelpTextE15EHelpTextButton) extern bool uvria_CFEScreen_HasHelpText(const uvria_Tela_16 *este, int32_t botao);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN14CLoadingScreen7ProcessEf) extern bool uvria_CLoadingScreen_Process(float tempo);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler15GetRenderOver3DEv) extern bool uvria_CMessageBoxHandler_GetRenderOver3D(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler7ProcessEv) extern bool uvria_CMessageBoxHandler_Process(void);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN13CXGSBannerAds15HaveClosedModalEv) extern bool uvria_CXGSBannerAds_HaveClosedModal(void);
UVRIA_JOGO(_ZN13CXGSBannerAds15HaveOpenedModalEv) extern bool uvria_CXGSBannerAds_HaveOpenedModal(void);
UVRIA_JOGO(_ZN17CXGSInterstitials11IsAvailableEv) extern bool uvria_CXGSInterstitials_IsAvailable(void);
UVRIA_JOGO(_ZN17CXGSInterstitials11IsDisplayedEv) extern bool uvria_CXGSInterstitials_IsDisplayed(void);
UVRIA_JOGO(_ZN17CXGSInterstitials16ShowInterstitialEv) extern bool uvria_CXGSInterstitials_ShowInterstitial(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10AdOnScreenEv) extern bool uvria_CXGSRewardedVideos_AdOnScreen(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN13CXNetworkGame22GameShowWaitingMessageEv) extern bool uvria_CXNetworkGame_GameShowWaitingMessage(void);
UVRIA_JOGO(_Z16GFXFADE_IsFadingv) extern bool uvria_GFXFADE_IsFading(void);
UVRIA_JOGO(_Z13XGSBeginSceneP16CXGSRenderTarget) extern bool uvria_XGSBeginScene(void *alvo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN7CReplay8GetStateEv) extern int uvria_CReplay_GetState(void);
UVRIA_JOGO(_Z20SYSCORE_CheckMemHeapi) extern int uvria_SYSCORE_CheckMemHeap(int heap);
UVRIA_JOGO(_Z19SYS_GetHardwareTypev) extern int uvria_SYS_GetHardwareType(void);
UVRIA_JOGO(_Z16SYS_RandomMinMaxii) extern int uvria_SYS_RandomMinMax(int minimo,int maximo);
UVRIA_JOGO(_Z27XGSGraphics_GetScreenHeightv) extern int uvria_XGSGraphics_GetScreenHeight(void);
UVRIA_JOGO(_Z26XGSGraphics_GetScreenWidthv) extern int uvria_XGSGraphics_GetScreenWidth(void);
UVRIA_JOGO(_Z21XSYS_WriteMemHeapDumpi) extern int uvria_XSYS_WriteMemHeapDump(int heap);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN9CDataBase14GetFileVersionE9EDataFile9ESaveSlot) extern int32_t uvria_CDataBase_GetFileVersion(int32_t arquivo, int32_t vaga);
UVRIA_JOGO(_ZN16CFELoadingDialog7ProcessEv) extern int32_t uvria_CFELoadingDialog_Process(void);
UVRIA_JOGO(_ZN19CFEWatchVideoDialog7ProcessEv) extern int32_t uvria_CFEWatchVideoDialog_Process(void);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN13CTextDatabase17GetCurrentVersionE13ETextDatabase) extern int32_t uvria_CTextDatabase_GetCurrentVersion(int32_t qual);
UVRIA_JOGO(_ZN18CXGSRewardedVideos9PlayVideoEibbPFviE) extern int32_t uvria_CXGSRewardedVideos_PlayVideo(int32_t zona, bool a, bool b, void (*premio)(int32_t));
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool local, bool do_aparelho);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket17TimerGetRemainingEv) extern int32_t uvria_CXSyncPacket_TimerGetRemaining(void);
UVRIA_JOGO(_ZN10CDownloads24GetDownloadDatabaseFilesEv) extern uint32_t uvria_CDownloads_GetDownloadDatabaseFiles(void);
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern uint8_t uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_ZN19CXGSRenderToTextureD1Ev) extern uvria_AlvoTextura *uvria_CXGSRenderToTexture_destroi(uvria_AlvoTextura *este);
UVRIA_JOGO(_ZN20CProfileGameSettingsC1Ev) extern uvria_CProfileGameSettings *uvria_CProfileGameSettings_cria(uvria_CProfileGameSettings *este);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Java_16 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN10CDownloads20GetDownloadFilesInfoEv) extern uvria_TDownloadFilesInfo *uvria_CDownloads_GetDownloadFilesInfo(void);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_Tela_16 *uvria_CFEPanelScreen_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN9CFEScreenC2Ev) extern uvria_Tela_16 *uvria_CFEScreen_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN9CFEImages11GetInstanceEv) extern void *uvria_CFEImages_GetInstance(void);
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern void *uvria_CXGSJobQueue_destroi(void *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z13CAM_UpdateAllv) extern void uvria_CAM_UpdateAll(void);
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int32_t quantos, bool comprados, bool c, bool particulas);
UVRIA_JOGO(_ZN8CCredits21CheckAwardFreeCreditsEv) extern void uvria_CCredits_CheckAwardFreeCredits(void);
UVRIA_JOGO(_ZN8CCredits11SetDefaultsEv) extern void uvria_CCredits_SetDefaults(void);
UVRIA_JOGO(_ZN8CCredits22SetLastCreditAwardTimeEib) extern void uvria_CCredits_SetLastCreditAwardTime(int32_t quando, bool grava);
UVRIA_JOGO(_ZN9CDataBase18SetUpdateAvailableEb) extern void uvria_CDataBase_SetUpdateAvailable(bool tem);
UVRIA_JOGO(_ZN10CDownloads22ConfigFileDownloadFailEv) extern void uvria_CDownloads_ConfigFileDownloadFail(void);
UVRIA_JOGO(_ZN10CDownloads25ConfigFileDownloadProcessEii) extern void uvria_CDownloads_ConfigFileDownloadProcess(int32_t bytes, int32_t esperados);
UVRIA_JOGO(_ZN10CDownloads25ConfigFileDownloadSuccessEP16CXGSHttpDownload) extern void uvria_CDownloads_ConfigFileDownloadSuccess(uvria_CXGSHttpDownload *download);
UVRIA_JOGO(_ZN10CDownloads26DailyMatchFileDownloadFailEv) extern void uvria_CDownloads_DailyMatchFileDownloadFail(void);
UVRIA_JOGO(_ZN10CDownloads29DailyMatchFileDownloadProcessEii) extern void uvria_CDownloads_DailyMatchFileDownloadProcess(int32_t bytes, int32_t esperados);
UVRIA_JOGO(_ZN10CDownloads29DailyMatchFileDownloadSuccessEP16CXGSHttpDownload) extern void uvria_CDownloads_DailyMatchFileDownloadSuccess(uvria_CXGSHttpDownload *download);
UVRIA_JOGO(_ZN10CDownloads18LoadDailyMatchFileEb) extern void uvria_CDownloads_LoadDailyMatchFile(bool a);
UVRIA_JOGO(_ZN10CDownloads16ProcessDownloadsEv) extern void uvria_CDownloads_ProcessDownloads(void);
UVRIA_JOGO(_ZN10CDownloads24SetDownloadDatabaseFilesEi) extern void uvria_CDownloads_SetDownloadDatabaseFiles(uint32_t mais);
UVRIA_JOGO(_ZN10CDownloads20SetHaveNewConfigFileEb) extern void uvria_CDownloads_SetHaveNewConfigFile(bool novo);
UVRIA_JOGO(_ZN10CDownloads24SetHaveNewDailyMatchFileEb) extern void uvria_CDownloads_SetHaveNewDailyMatchFile(bool novo);
UVRIA_JOGO(_ZN10CDownloads13StartDownloadE13EDownloadFilePFviiEPFvP16CXGSHttpDownloadEPFvvE) extern void uvria_CDownloads_StartDownload(int32_t qual, uvria_AoAndar processo, uvria_AoBaixar sucesso, uvria_AoFalhar falha);
UVRIA_JOGO(_ZN14CFECompControl16ProcessComponentEv) extern void uvria_CFECompControl_ProcessComponent(void);
UVRIA_JOGO(_ZN12CFEComponent23RestartTransitionTimersEb) extern void uvria_CFEComponent_RestartTransitionTimers(bool entrando);
UVRIA_JOGO(_ZN12CFEComponent22SetTransitionDirectionE17EFECTransitionDir) extern void uvria_CFEComponent_SetTransitionDirection(int32_t direcao);
UVRIA_JOGO(_ZN12CFEComponent22UpdateTransitionTimersEfRbS0_) extern void uvria_CFEComponent_UpdateTransitionTimers(float delta,bool *terminou,bool *outro);
UVRIA_JOGO(_ZN10CFEEffects6RenderEv) extern void uvria_CFEEffects_Render(void);
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
UVRIA_JOGO(_ZN10CFEEffects6UpdateEf) extern void uvria_CFEEffects_Update(float tempo);
UVRIA_JOGO(_ZN18CFEHelpTextManager12EnableDrawBGEb) extern void uvria_CFEHelpTextManager_EnableDrawBG(uvria_CFEHelpTextManager *este, bool liga);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager6RenderEv) extern void uvria_CFEHelpTextManager_Render(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager15TopScreenRenderEb) extern void uvria_CFEHelpTextManager_TopScreenRender(uvria_CFEHelpTextManager *este, bool superior);
UVRIA_JOGO(_ZN9CFEImages14FreeAtlasCacheEb) extern void uvria_CFEImages_FreeAtlasCache(void *este,bool todos);
UVRIA_JOGO(_ZN16CFELoadingDialog6RenderEPv) extern void uvria_CFELoadingDialog_Render(void *dados);
UVRIA_JOGO(_ZN13CFESSeasonHub7BackoutEv) extern void uvria_CFESSeasonHub_Backout(void);
UVRIA_JOGO(_ZN17CFESSeasonWelcome11UnlockedVipEv) extern void uvria_CFESSeasonWelcome_UnlockedVip(void);
UVRIA_JOGO(_ZN8CFESShop10BuyProductEi) extern void uvria_CFESShop_BuyProduct(int32_t produto);
UVRIA_JOGO(_ZN8CFESShop7ConnectEPFvvE) extern void uvria_CFESShop_Connect(void (*resposta)(void));
UVRIA_JOGO(_ZN8CFESShop12GetItemPriceE11eDLCPackagePw) extern void uvria_CFESShop_GetItemPrice(int32_t pacote, uvria_letra *destino);
UVRIA_JOGO(_ZN9CFEScreen18ProcessMusicPlayerEv) extern void uvria_CFEScreen_ProcessMusicPlayer(void);
UVRIA_JOGO(_ZN9CFEScreen17RenderMusicPlayerEv) extern void uvria_CFEScreen_RenderMusicPlayer(void);
UVRIA_JOGO(_ZN9CFEScreen23Scroller_Process_ScreenEv) extern void uvria_CFEScreen_Scroller_Process_Screen(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN9CFEScreen24Scroller_RenderScrollBarEv) extern void uvria_CFEScreen_Scroller_RenderScrollBar(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN9CFEScreen11SetScreenIDEi) extern void uvria_CFEScreen_SetScreenID(uvria_Tela_16 *este, int32_t id);
UVRIA_JOGO(_ZN9CFEScreen13SetupBannerAdE20EFELastFlowDirection9EFEScreen) extern void uvria_CFEScreen_SetupBannerAd(uvria_Tela_16 *este,int32_t direcao,int32_t tela);
UVRIA_JOGO(_ZN9CFEScreen16SetupMusicPlayerEv) extern void uvria_CFEScreen_SetupMusicPlayer(void);
UVRIA_JOGO(_ZN15CFETouchPointer6UpdateEf) extern void uvria_CFETouchPointer_Update(float intervalo);
UVRIA_JOGO(_ZN19CFEWatchVideoDialog4InitEP11CMessageBox) extern void uvria_CFEWatchVideoDialog_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN19CFEWatchVideoDialog6RenderEPv) extern void uvria_CFEWatchVideoDialog_Render(void *dados);
UVRIA_JOGO(_ZN19CFEWatchVideoDialog8ShutdownEv) extern void uvria_CFEWatchVideoDialog_Shutdown(void);
UVRIA_JOGO(_ZN6CGFXFX8ShutdownEv) extern void uvria_CGFXFX_Shutdown(void);
UVRIA_JOGO(_ZN6CGFXFX6UpdateEf) extern void uvria_CGFXFX_Update(float dt);
UVRIA_JOGO(_ZN13CGFXLensFlare8ShutdownEv) extern void uvria_CGFXLensFlare_Shutdown(void);
UVRIA_JOGO(_ZN13CGFXLensFlare6UpdateEv) extern void uvria_CGFXLensFlare_Update(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation8ShutdownEv) extern void uvria_CGFXPrecipitation_Shutdown(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation6UpdateEv) extern void uvria_CGFXPrecipitation_Update(void);
UVRIA_JOGO(_ZN10CGameFeats17RenderAchievementEP12TAchievement) extern void uvria_CGameFeats_RenderAchievement(void *conquista);
UVRIA_JOGO(_ZN9CGameLoop6FinishEv) extern void uvria_CGameLoop_Finish(void);
UVRIA_JOGO(_ZN9CGameLoop3RunEv) extern void uvria_CGameLoop_Run(void);
UVRIA_JOGO(_ZN11CGfxAdboard7ProcessEf) extern void uvria_CGfxAdboard_Process(float deslocamento);
UVRIA_JOGO(_ZN11CGfxAdboard8ShutdownEv) extern void uvria_CGfxAdboard_Shutdown(void);
UVRIA_JOGO(_ZN17CGfxCameraFlashes7ProcessEv) extern void uvria_CGfxCameraFlashes_Process(void);
UVRIA_JOGO(_ZN17CGfxCameraFlashes8ShutdownEv) extern void uvria_CGfxCameraFlashes_Shutdown(void);
UVRIA_JOGO(_ZN14CGfxCornerFlag8ShutdownEv) extern void uvria_CGfxCornerFlag_Shutdown(void);
UVRIA_JOGO(_ZN9CGfxCrowd7ProcessEP14TCrowdAnimInfo) extern void uvria_CGfxCrowd_Process(const void *info);
UVRIA_JOGO(_ZN9CGfxCrowd8ShutdownEv) extern void uvria_CGfxCrowd_Shutdown(void);
UVRIA_JOGO(_ZN7CGfxEnv7ProcessEf) extern void uvria_CGfxEnv_Process(float tempo);
UVRIA_JOGO(_ZN7CGfxEnv8ShutdownEv) extern void uvria_CGfxEnv_Shutdown(void);
UVRIA_JOGO(_ZN15CGfxFloodLights8ShutdownEv) extern void uvria_CGfxFloodLights_Shutdown(void);
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags8ShutdownEv) extern void uvria_CGfxGiantCrowdFlags_Shutdown(void);
UVRIA_JOGO(_ZN10CGfxGravel8ShutdownEv) extern void uvria_CGfxGravel_Shutdown(void);
UVRIA_JOGO(_ZN7CGfxNIS8ShutdownEv) extern void uvria_CGfxNIS_Shutdown(void);
UVRIA_JOGO(_ZN9CGfxPitch8ShutdownEv) extern void uvria_CGfxPitch_Shutdown(void);
UVRIA_JOGO(_ZN9CGfxPitch6UpdateEf) extern void uvria_CGfxPitch_Update(float tempo);
UVRIA_JOGO(_ZN10CGfxPlayer20FreeBuildKitTexturesEv) extern void uvria_CGfxPlayer_FreeBuildKitTextures(void);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN10CGfxPlayer11FreePlayersEv) extern void uvria_CGfxPlayer_FreePlayers(void);
UVRIA_JOGO(_ZN10CGfxPlayer11UpdatePropsEv) extern void uvria_CGfxPlayer_UpdateProps(void);
UVRIA_JOGO(_ZN7CGfxSky8ShutdownEv) extern void uvria_CGfxSky_Shutdown(void);
UVRIA_JOGO(_ZN16CGfxStadiumProps7ProcessEv) extern void uvria_CGfxStadiumProps_Process(void);
UVRIA_JOGO(_ZN16CGfxStadiumProps8ShutdownEv) extern void uvria_CGfxStadiumProps_Shutdown(void);
UVRIA_JOGO(_ZN12CGraphicsHUD4ExitEv) extern void uvria_CGraphicsHUD_Exit(void);
UVRIA_JOGO(_ZN12CGraphicsHUD7ProcessEv) extern void uvria_CGraphicsHUD_Process(void);
UVRIA_JOGO(_ZN14CLoadingScreen6RenderEb) extern void uvria_CLoadingScreen_Render(bool fundo);
UVRIA_JOGO(_ZN14CLoadingScreen8ShutdownEb) extern void uvria_CLoadingScreen_Shutdown(bool anuncios);
UVRIA_JOGO(_ZN14CLoadingScreen5StartEv) extern void uvria_CLoadingScreen_Start(void);
UVRIA_JOGO(_ZN14CLoadingScreen6UpdateEv) extern void uvria_CLoadingScreen_Update(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_Resposta_caixa resposta,void *dados,uvria_Abrir_caixa abrir,uvria_Fechar_caixa fechar,uvria_Desenho_caixa desenhar,uvria_Processo_caixa processar,const uvria_letra *titulo,int32_t flags,bool sobre3d);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta,void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t selecao,uvria_letra *entrada,int32_t limite,int32_t largura,bool sobre3d);
UVRIA_JOGO(_ZN18CMessageBoxHandler6RenderEv) extern void uvria_CMessageBoxHandler_Render(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler8ShutDownEv) extern void uvria_CMessageBoxHandler_ShutDown(void);
UVRIA_JOGO(_ZN20CProfileGameSettings14SetAllDefaultsEv) extern void uvria_CProfileGameSettings_SetAllDefaults(uvria_CProfileGameSettings *este);
UVRIA_JOGO(_ZN7CReplay4FreeEb) extern void uvria_CReplay_Free(bool destaques);
UVRIA_JOGO(_ZN13CTextDatabase16ReloadIfRequiredEi) extern void uvria_CTextDatabase_ReloadIfRequired(int32_t idioma);
UVRIA_JOGO(_ZN5CUI3D6UpdateEf) extern void uvria_CUI3D_Update(float tempo);
UVRIA_JOGO(_ZN12CUnlockables4InitEb) extern void uvria_CUnlockables_Init(bool zera);
UVRIA_JOGO(_ZN12CUnlockables13UnlockVIPPassEb) extern void uvria_CUnlockables_UnlockVIPPass(bool cobra);
UVRIA_JOGO(_ZN16CXGSAWSBeanstalk4InitEPKcS1_S1_bbS1_) extern void uvria_CXGSAWSBeanstalk_Init(const char *endereco, const char *chave, const char *segredo, bool a, bool b, const char *certificado);
UVRIA_JOGO(_ZN13CXGSBannerAds15InitialiseMoPubEPKcb) extern void uvria_CXGSBannerAds_InitialiseMoPub(const char *chave, bool tablet);
UVRIA_JOGO(_ZN13CXGSBannerAds16RenderBackgroundEjibf) extern void uvria_CXGSBannerAds_RenderBackground(uint32_t cor, int32_t borda, bool em_cima, float escala);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffffff) extern void uvria_CXGSCamera_SetOrthographic_limites(float perto,float longe,float topo,float fundo,float esquerda,float direita);
UVRIA_JOGO(_ZN23CXGSDisplayAchievements6RenderEPFvP12TAchievementE) extern void uvria_CXGSDisplayAchievements_Render(void (*desenha)(void *conquista));
UVRIA_JOGO(_ZN21CXGSLocalNotification10InitialiseEv) extern void uvria_CXGSLocalNotification_Initialise(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(void *este);
UVRIA_JOGO(_ZN16CXGSRenderTarget13ResetViewportEv) extern void uvria_CXGSRenderTarget_ResetViewport(void);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_ZN13CXNetworkGame16GameTimeOutClearEv) extern void uvria_CXNetworkGame_GameTimeOutClear(void);
UVRIA_JOGO(_ZN13CXNetworkGame26GameUpdateLeaderBoardStatsEi) extern void uvria_CXNetworkGame_GameUpdateLeaderBoardStats(int32_t modo);
UVRIA_JOGO(_ZN13CXNetworkGame12ProcessErrorEv) extern void uvria_CXNetworkGame_ProcessError(void);
UVRIA_JOGO(_ZN13CXNetworkGame11RenderErrorEv) extern void uvria_CXNetworkGame_RenderError(void);
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager17KeyShareSetActiveEbb) extern void uvria_CXNetworkKeyShareManager_KeyShareSetActive(bool a,bool b);
UVRIA_JOGO(_ZN24CXNetworkWaitSyncManager20WaitSyncBlockingInitEv) extern void uvria_CXNetworkWaitSyncManager_WaitSyncBlockingInit(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool apaga);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z22FETU_PreLoadFETexturesv) extern void uvria_FETU_PreLoadFETextures(void);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool a,bool b);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t numero,const int32_t *manter);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_Z17FE_ReturnToScreenib) extern void uvria_FE_ReturnToScreen(int32_t tela,bool animar);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_ZN17FootballAnalytics4InitEv) extern void uvria_FootballAnalytics_Init(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_Z16GFXBALL_Shutdownv) extern void uvria_GFXBALL_Shutdown(void);
UVRIA_JOGO(_Z26GFXCAMERA_OverrideViewportbii) extern void uvria_GFXCAMERA_OverrideViewport(bool usar,int largura,int altura);
UVRIA_JOGO(_Z14GFXFADE_Renderv) extern void uvria_GFXFADE_Render(void);
UVRIA_JOGO(_Z13GFXFADE_Resetv) extern void uvria_GFXFADE_Reset(void);
UVRIA_JOGO(_Z14GFXFADE_Updateb) extern void uvria_GFXFADE_Update(bool permitir_troca);
UVRIA_JOGO(_Z15GFXNET_Shutdownv) extern void uvria_GFXNET_Shutdown(void);
UVRIA_JOGO(_Z13GFXNET_Updatev) extern void uvria_GFXNET_Update(void);
UVRIA_JOGO(_Z19GFXRENDER_PreRenderv) extern void uvria_GFXRENDER_PreRender(void);
UVRIA_JOGO(_Z16GFXRENDER_Renderv) extern void uvria_GFXRENDER_Render(void);
UVRIA_JOGO(_Z21GFXRENDER_RenderDebugv) extern void uvria_GFXRENDER_RenderDebug(void);
UVRIA_JOGO(_Z24GFXRENDER_SetForceRenderb) extern void uvria_GFXRENDER_SetForceRender(bool forcar);
UVRIA_JOGO(_Z19GFXRENDER_UpdateFPSv) extern void uvria_GFXRENDER_UpdateFPS(void);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool atualiza);
UVRIA_JOGO(_Z14LoadGameAssetsv) extern void uvria_LoadGameAssets(void);
UVRIA_JOGO(_Z16MR_SaveXVIDFramev) extern void uvria_MR_SaveXVIDFrame(void);
UVRIA_JOGO(_Z12NIS_Shutdownv) extern void uvria_NIS_Shutdown(void);
UVRIA_JOGO(_Z10SNDFE_Initb) extern void uvria_SNDFE_Init(bool alternativo);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id,float volume);
UVRIA_JOGO(_Z13SNDFE_Processv) extern void uvria_SNDFE_Process(void);
UVRIA_JOGO(_Z13SNDGAME_Pauseb) extern void uvria_SNDGAME_Pause(bool narracao);
UVRIA_JOGO(_Z14SNDGAME_Resumev) extern void uvria_SNDGAME_Resume(void);
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool narracao);
UVRIA_JOGO(_Z11SNDGEN_Initv) extern void uvria_SNDGEN_Init(void);
UVRIA_JOGO(_Z14SYSIGM_Processf) extern void uvria_SYSIGM_Process(float tempo);
UVRIA_JOGO(_Z27XCTRL_Process_ClearTriggersv) extern void uvria_XCTRL_Process_ClearTriggers(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginScenev) extern void uvria_XGS2D_BeginScene(void);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z14XGS2D_EndScenev) extern void uvria_XGS2D_EndScene(void);
UVRIA_JOGO(_ZN24XGSAndroidRewardedVideos4InitEv) extern void uvria_XGSAndroidRewardedVideos_Init(void);
UVRIA_JOGO(_Z8XGSClearbjbbi) extern void uvria_XGSClear(bool limpar_cor,uint32_t cor,bool limpar_profundidade,bool limpar_stencil,int stencil);
UVRIA_JOGO(_Z11XGSEndScenev) extern void uvria_XGSEndScene(void);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int modo,float largura,float altura,const uvria_letra *formato,...);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t fundo);
UVRIA_JOGO(_Z15XGSPresentSceneb) extern void uvria_XGSPresentScene(bool finalizar);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int ms);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_Java_16 *env,void *classe,void *metodo,...);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
/* os construtores das telas */
UVRIA_JOGO(_ZN9CFESTitleC2Ev) extern uvria_Tela_16 *uvria_CFESTitle_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN12CFESMainMenuC1Ev) extern uvria_Tela_16 *uvria_CFESMainMenu_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN10CFESLineupC2Ev) extern uvria_Tela_16 *uvria_CFESLineup_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV14CFESTeamSelect) extern const void *const uvria_vt_CFESTeamSelect[];
UVRIA_JOGO(_ZN13CFESUserStatsC1Ev) extern uvria_Tela_16 *uvria_CFESUserStats_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN22CFESOnlineLeaderboardsC2Ev) extern uvria_Tela_16 *uvria_CFESOnlineLeaderboards_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV11CFESControl) extern const void *const uvria_vt_CFESControl[];
UVRIA_JOGO(_ZN20CFESSingleTeamSelectC1Ev) extern uvria_Tela_16 *uvria_CFESSingleTeamSelect_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN15CFESGroupSelectC1Ev) extern uvria_Tela_16 *uvria_CFESGroupSelect_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN15CFESMultiCreateC1Ev) extern uvria_Tela_16 *uvria_CFESMultiCreate_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESMultiJoinC2Ev) extern uvria_Tela_16 *uvria_CFESMultiJoin_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN14CFESMultiLobbyC2Ev) extern uvria_Tela_16 *uvria_CFESMultiLobby_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV11CFESCredits) extern const void *const uvria_vt_CFESCredits[];
UVRIA_JOGO(_ZN14CFESMatchStatsC2Ev) extern uvria_Tela_16 *uvria_CFESMatchStats_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESTeamStatsC1Ev) extern uvria_Tela_16 *uvria_CFESTeamStats_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN18CFESGameModeSelectC1Ev) extern uvria_Tela_16 *uvria_CFESGameModeSelect_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN12CFESSettingsC1Ev) extern uvria_Tela_16 *uvria_CFESSettings_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN20CFESMultiMatchMakingC1Ev) extern uvria_Tela_16 *uvria_CFESMultiMatchMaking_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN21CFESMultiPreGameStatsC1Ev) extern uvria_Tela_16 *uvria_CFESMultiPreGameStats_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESPauseMenuC2Ev) extern uvria_Tela_16 *uvria_CFESPauseMenu_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV10CFESReplay) extern const void *const uvria_vt_CFESReplay[];
UVRIA_JOGO(_ZN16CFESReplayViewerC1Ev) extern uvria_Tela_16 *uvria_CFESReplayViewer_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV16CFESTrainingMenu) extern const void *const uvria_vt_CFESTrainingMenu[];
UVRIA_JOGO(_ZTV11CFESFTSInfo) extern const void *const uvria_vt_CFESFTSInfo[];
UVRIA_JOGO(_ZN21CFESEnterLoginDetailsC2Ev) extern uvria_Tela_16 *uvria_CFESEnterLoginDetails_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESMyProfileC2Ev) extern uvria_Tela_16 *uvria_CFESMyProfile_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESCustomDataHubC1Ev) extern uvria_Tela_16 *uvria_CFESCustomDataHub_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZTV23CFESShootoutTakerSelect) extern const void *const uvria_vt_CFESShootoutTakerSelect[];
UVRIA_JOGO(_ZTV22CFESCustomDataTeamName) extern const void *const uvria_vt_CFESCustomDataTeamName[];
UVRIA_JOGO(_ZN11CFESPreGameC1Ev) extern uvria_Tela_16 *uvria_CFESPreGame_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN12CFESMultiHubC2Ev) extern uvria_Tela_16 *uvria_CFESMultiHub_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN16CFESSelectPlayerC2Ev) extern uvria_Tela_16 *uvria_CFESSelectPlayer_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN8CFESShopC1Ev) extern uvria_Tela_16 *uvria_CFESShop_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN21CFESSeasonManagerNameC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonManagerName_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESSeasonHubC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonHub_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN20CFESSeasonObjectivesC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonObjectives_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESSeasonSummaryC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonSummary_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummaryC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonFinanceSummary_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN16CFESSeasonEmailsC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonEmails_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESSeasonOptionsC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonOptions_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN18CFESSeasonScheduleC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonSchedule_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESSeasonManagerC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonManager_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESSeasonStadiumC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonStadium_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN13CFESAgentHireC1Ev) extern uvria_Tela_16 *uvria_CFESAgentHire_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN16CFESSeasonMyClubC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonMyClub_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN20CFESSeasonStatisticsC1Ev) extern uvria_Tela_16 *uvria_CFESSeasonStatistics_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN17CFESSeasonWelcomeC2Ev) extern uvria_Tela_16 *uvria_CFESSeasonWelcome_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatusC2Ev) extern uvria_Tela_16 *uvria_CFESTransfersSquadStatus_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN19CFESTransfersSearchC1Ev) extern uvria_Tela_16 *uvria_CFESTransfersSearch_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN26CFESTransfersSearchResultsC1Ev) extern uvria_Tela_16 *uvria_CFESTransfersSearchResults_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN15CFESCoachingHUBC1Ev) extern uvria_Tela_16 *uvria_CFESCoachingHUB_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN19CFESCoachingResultsC2Ev) extern uvria_Tela_16 *uvria_CFESCoachingResults_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN22CFESCoachingSelectTypeC1Ev) extern uvria_Tela_16 *uvria_CFESCoachingSelectType_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN23CFESCustomDataLeagueHubC1Ev) extern uvria_Tela_16 *uvria_CFESCustomDataLeagueHub_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN27CFESCustomDataNumberColoursC1Ev) extern uvria_Tela_16 *uvria_CFESCustomDataNumberColours_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN24CFESCustomDataLeagueNameC2Ev) extern uvria_Tela_16 *uvria_CFESCustomDataLeagueName_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN24CFESCustomDataPlayerNameC2Ev) extern uvria_Tela_16 *uvria_CFESCustomDataPlayerName_cria(uvria_Tela_16 *este);
UVRIA_JOGO(_ZN25CFESCustomDataImportImageC2Ev) extern uvria_Tela_16 *uvria_CFESCustomDataImportImage_cria(uvria_Tela_16 *este);

#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
#define UVRIA_MENU uvria_CContext_m_iCurrentContext

uvria_Tela_16 *uvria_CContext_NewScreen(uvria_Contexto_16 *este, int32_t id);
void uvria_CContext_SetViewport(void);
void uvria_CContext_Begin2DScene(void);
void uvria_CContext_End2DScene(void);
void uvria_CContext_GetBackgroundDimensions(float *x, float *y, float *largura, float *altura, float *escala, uvria_Imagem_2d imagem);
void uvria_CContext_RenderCore(uvria_Contexto_16 *este);
void uvria_CContext_FreeAllModels(void);

/* ---- medidas da tela ---- */

/* _ZN8CContext10End2DSceneEv @001a14a8 */
void uvria_CContext_End2DScene(void)
{
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
}

/* _ZN8CContext13TransitioningEv @0019e08c */
bool uvria_CContext_Transitioning(void)
{
    return uvria_CContext_ms_pThis->desenha_a_de_baixo;
}

/* _ZN8CContext22GetNativeXFromUniformXEf @0019e0b0 */
float uvria_CContext_GetNativeXFromUniformX(float x)
{
    return uvria_CContext_s_fNativeToUniformXRatio * x;
}

/* _ZN8CContext22GetNativeYFromUniformYEf @0019e0dc */
float uvria_CContext_GetNativeYFromUniformY(float y)
{
    return uvria_CContext_s_fNativeToUniformYRatio * y;
}

/* _ZN8CContext11SetViewportEv @001a1418 : a janela ocupa a tela inteira do aparelho. Morto: a original confere se a janela mudou no meio, e nada a muda */
void uvria_CContext_SetViewport(void)
{
    uvria_Janela_16 *janela = uvria_CXGSRenderTarget_ms_pCurrentTarget;
    if (!janela) return;
    janela->x = janela->y = janela->desconhecido_18 = 0;
    janela->largura = (int32_t)uvria_CContext_s_fHardwareWidth;
    janela->altura = (int32_t)uvria_CContext_s_fHardwareHeight;
    uvria_CXGSRenderTarget_ResetViewport();
}

static void uvria_janela_e_camera(void)
{
    uvria_CContext_SetViewport();
    uvria_CXGSCamera_SetOrthographic_limites(-1.0f, 1.0f, 0.0f, uvria_CContext_s_fViewportHeight, 0.0f, uvria_CContext_s_fViewportWidth);
    uvria_CXGSCamera_ApplyCameraSettings();
}

/* _ZN8CContext12Begin2DSceneEv @001a14b8 */
void uvria_CContext_Begin2DScene(void)
{
    uvria_XGS2D_BeginScene();
    uvria_XGS2D_BeginBatch();
    uvria_FTS2D_SetBlendModulate();
    uvria_janela_e_camera();
}

/* _ZN8CContext42UpdateScreenDimenionsFromProfileResolutionEv @001a18f0 */
void uvria_CContext_UpdateScreenDimenionsFromProfileResolution(void)
{
    static const float uvria_medidas[11][2] = {
        {512, 384}, {640, 360}, {640, 384}, {1280 / 3.0f, 800 / 3.0f}, {1280 / 3.0f, 320}, {1280 / 3.0f, 1024 / 3.0f},
        {1360 / 3.0f, 256}, {1400 / 3.0f, 350}, {480, 300}, {1600 / 3.0f, 400}, {560, 350}
    };
    int8_t qual = (int8_t)uvria_MP_cMyProfile.opcoes.desconhecido_20;
    if (qual < 0 || qual > 10) qual = 2;
    uvria_CContext_s_fViewportWidth = uvria_medidas[qual][0];
    uvria_CContext_s_fViewportHeight = uvria_medidas[qual][1];
    uvria_janela_e_camera();
}

/* _ZN8CContext17ResolveScreenDimsEv @001a16f4 : 0 tela 3:2, 1 tela 16:9, 2 tela 4:3 */
void uvria_CContext_ResolveScreenDims(void)
{
    uvria_SYS_GetHardwareType();
    uvria_CContext_s_fHardwareWidth = (float)uvria_XGSGraphics_GetScreenWidth();
    uvria_CContext_s_fHardwareHeight = (float)uvria_XGSGraphics_GetScreenHeight();
    uvria_GFXCAMERA_OverrideViewport(false, 0, 0);
    float formato = uvria_CContext_s_fHardwareWidth / uvria_CContext_s_fHardwareHeight, largura = 480.0f, altura = 320.0f;
    uvria_GFXUTIL_eAspectRatio = 0;
    if (!(__builtin_fabsf(1.5f - formato) < 0.01f)) {
        if (__builtin_fabsf(4 / 3.0f - formato) < 0.01f) {
            uvria_GFXUTIL_eAspectRatio = 2;
            largura = 512.0f;
            altura = 384.0f;
        } else if (__builtin_fabsf(16 / 9.0f - formato) < 0.01f) {
            uvria_GFXUTIL_eAspectRatio = 1;
            largura = 568.0f;
        }
    }
    if (formato > 16.0f/9.0f + 0.01f) {
        uvria_GFXUTIL_eAspectRatio = 1;
        largura = altura * formato;
    }
    uvria_CContext_s_fViewportWidth = largura;
    uvria_CContext_s_fViewportHeight = altura;
    uvria_CContext_s_fNativeToUniformXRatio = uvria_GFXUTIL_fHardwareScale = uvria_CContext_s_fHardwareWidth / largura;
    uvria_CContext_s_fNativeToUniformYRatio = uvria_CContext_s_fHardwareHeight / altura;
}

/* _ZN8CContext23GetBackgroundDimensionsERfS0_S0_S0_S0_6TImage @0019c438 : o fundo do menu é maior que a tela e passeia de um lado para o outro */
void uvria_CContext_GetBackgroundDimensions(float *x, float *y, float *largura, float *altura, float *escala, uvria_Imagem_2d imagem)
{
    float fase = (float)(int32_t)(uvria_CXGSTime_s_uScaledTime / 50000 % 1000) / 1000.0f - 0.5f;
    float l = (float)imagem.meia_largura, a = (float)imagem.meia_altura;
    float e = uvria_CContext_s_fViewportHeight / a;
    if (uvria_CContext_s_fViewportWidth / l > e) e = uvria_CContext_s_fViewportWidth / l;
    if (fase < 0.0f) fase = -fase;
    *largura = l * e * 1.2f;
    *altura = a * e * 1.2f;
    *escala = e * 1.2f;
    float passeio = l * 1.85f * ((fase * -2.0f + 1.0f) * 0.2f);
    *x = (float)((double)((uvria_CContext_s_fViewportWidth - *largura) * 0.5f) + (double)(l * 0.2f) * -0.925 + (double)passeio);
    *y = (uvria_CContext_s_fViewportHeight - *altura) * 0.5f;
}

/* ---- nascer e acabar ---- */

/* _ZN8CContextC2Ev @0019a694 */
uvria_Contexto_16 *uvria_CContext_cria(uvria_Contexto_16 *este)
{
    int aparelho = uvria_SYS_GetHardwareType();
    if (aparelho >= 10 && aparelho <= 18) {
        uvria_CContext_s_fViewportWidth = 512.0f;
        uvria_CContext_s_fViewportHeight = 384.0f;
    } else if (aparelho != 20) {
        uvria_CContext_s_fViewportWidth = aparelho >= 3 && aparelho <= 5 ? 568.0f : 480.0f;
        uvria_CContext_s_fViewportHeight = 320.0f;
    }
    uvria_CContext_ms_pThis = este;
    este->iniciado = false;
    este->total = 0;
    memset(este->telas, 0, sizeof este->telas);
    memset(este->ids, 0, sizeof este->ids);
    este->desenha_a_de_baixo = true;
    este->vai_para_a_partida = este->pronto = false;
    este->sentido = este->destino = 0;
    este->desconhecido_a0[0] = este->desconhecido_a0[1] = 0;
    este->proxima = 0;
    este->anima_a_proxima = true;
    if (uvria_g_bDeleteScreenStack) este->pronto = false;
    return este;
}

/* _ZN8CContextD2Ev @0019a83c */
uvria_Contexto_16 *uvria_CContext_destroi(uvria_Contexto_16 *este)
{
    if (uvria_CContext_ms_pJobQueue) {
        uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CContext_ms_pJobQueue));
        uvria_CContext_ms_pJobQueue = NULL;
    }
    return este;
}

/* _ZN8CContext20SetNextForwardScreenEib @0019a808 */
void uvria_CContext_SetNextForwardScreen(uvria_Contexto_16 *este, int32_t tela, bool anima)
{
    este->proxima = tela;
    este->anima_a_proxima = anima;
    if (uvria_g_bDeleteScreenStack) este->pronto = false;
}

/* _ZN8CContext13FreeAllModelsEv @0019b198 */
void uvria_CContext_FreeAllModels(void)
{
    uvria_GFXBALL_Shutdown();
    uvria_CGFXFX_Shutdown();
    uvria_CGfxSky_Shutdown();
    uvria_CGfxGravel_Shutdown();
    uvria_CGfxPitch_Shutdown();
    uvria_CGfxEnv_Shutdown();
    uvria_CGfxStadiumProps_Shutdown();
    uvria_CGfxCrowd_Shutdown();
    uvria_CGfxCornerFlag_Shutdown();
    uvria_CGfxCameraFlashes_Shutdown();
    uvria_CGfxAdboard_Shutdown();
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxPlayer_FreeBuildKitTextures();
    uvria_CGfxPlayer_FreePlayers();
    uvria_CGfxNIS_Shutdown();
    uvria_GFXNET_Shutdown();
}

/* _ZN8CContext10InitInGameEv @0019aec4 */
void uvria_CContext_InitInGame(uvria_Contexto_16 *este)
{
    (void)este;
    uvria_SYSCORE_CheckMemHeap(-1);
    uvria_SNDFE_PlaySFX(5, 1.0f);
    uvria_CXNetworkWaitSyncManager_WaitSyncBlockingInit();
    uvria_CContext_s_bRunning = true;
    uvria_SYSCORE_CheckMemHeap(-1);
    uvria_XSYS_WriteMemHeapDump(-1);
    uvria_CContext_s_bLoadComplete = false;
    uvria_CContext_s_iLoadGameAssetsStage = 0;
}

/* _ZN8CContext10ExitInGameEv @0019b118 */
void uvria_CContext_ExitInGame(uvria_Contexto_16 *este)
{
    uvria_CReplay_Free(true);
    uvria_CGraphicsHUD_Exit();
    uvria_CContext_FreeAllModels();
    uvria_CGFXPrecipitation_Shutdown();
    uvria_CGFXLensFlare_Shutdown();
    uvria_CGfxGiantCrowdFlags_Shutdown();
    uvria_CGfxFloodLights_Shutdown();
    uvria_CGfxGravel_Shutdown();
    uvria_CGfxCornerFlag_Shutdown();
    uvria_CGfxCameraFlashes_Shutdown();
    uvria_CXGSTextureCache_EmptyCache();
    if (este->alvo) {
        uvria_apaga(uvria_CXGSRenderToTexture_destroi(este->alvo));
        este->alvo = NULL;
    }
    uvria_CContext_s_bRunning = false;
    uvria_NIS_Shutdown();
    uvria_GFXFADE_Reset();
}

/* ---- a pilha de telas ---- */

/* _ZN8CContext15DeleteTopScreenEv @0019c244 */
void uvria_CContext_DeleteTopScreen(uvria_Contexto_16 *este)
{
    este->total--;
    este->telas[este->total]->vt->Exit(este->telas[este->total]);
    if (este->telas[este->total]) este->telas[este->total]->vt->destroi_e_apaga(este->telas[este->total]);
    este->telas[este->total] = NULL;
    este->ids[este->total] = 0;
}

/* _ZN8CContext6SwitchEibPvS0_ @0019dee8 : vai para a tela: volta até ela se já está aberta, abre se não está */
void uvria_CContext_Switch(uvria_Contexto_16 *este, int32_t tela, bool anima, void *a, void *b)
{
    if (este->total > 0 && este->ids[este->total - 1] == tela) return;
    for (int i = 0; i < este->total; i++)
        if (este->ids[i] == tela) {
            uvria_FE_ReturnToScreen(tela, anima);
            return;
        }
    uvria_FE_ForwardToScreen(tela, anima, a, b);
}

/* _ZN8CContext7ForwardEibPvS0_ @0019dd70 */
void uvria_CContext_Forward(uvria_Contexto_16 *este, int32_t id, bool anima, void *a, void *b)
{
    este->sentido = 1;
    este->destino = id;
    if (id == 1 && este->ids[este->total] != 0) uvria_SNDFE_PlaySFX(2, 1.0f);
    uvria_Tela_16 *tela = uvria_CContext_NewScreen(este, id);
    uvria_CFEComponent_RestartTransitionTimers(true);
    este->desenha_a_de_baixo = anima;
    uvria_CFEEffects_StopAllAnimations();
    uvria_CFEScreen_SetupBannerAd(tela, 1, id);
    tela->vt->Init(tela, a, b);
    tela->vt->InitHelpText(tela);
    este->telas[este->total] = tela;
    este->ids[este->total] = id;
    este->total++;
    if (uvria_CFEHelpTextManager_ShouldShowCreditsOnThisScreen(tela->ajuda)) uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 11, NULL, -1);
    if (uvria_CFEHelpTextManager_ShouldShowTicketsOnThisScreen(tela->ajuda)) uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 12, NULL, -1);
    if (uvria_CFEHelpTextManager_ShouldShowXPOnThisScreen(tela->ajuda)) uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 16, NULL, -1);
    tela->vt->InitCompControl(tela);
    if (uvria_CXSyncPacket_TimerGetRemaining() != -1) uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 14, NULL, -1);
    if (anima) uvria_SNDFE_PlaySFX(7, 1.0f);
}

/* _ZN8CContext4BackEbbb @0019df54 : a tela de cima só sai quando a transição acaba */
void uvria_CContext_Back(uvria_Contexto_16 *este, bool anima, bool vai_para_a_partida, bool a)
{
    (void)a;
    este->sentido = 2;
    uvria_CFEComponent_RestartTransitionTimers(false);
    uvria_CFEEffects_StopAllAnimations();
    int32_t baixo = este->total - 2;
    uvria_CFEScreen_SetupBannerAd(este->telas[baixo], 2, este->ids[baixo]);
    este->telas[baixo]->vt->Init(este->telas[baixo], NULL, NULL);
    este->destino = este->ids[baixo];
    este->vai_para_a_partida = vai_para_a_partida;
    este->desenha_a_de_baixo = anima;
    este->apaga_a_de_cima = true;
    uvria_SNDFE_PlaySFX(8, 1.0f);
}

/* _ZN8CContext12ExitFrontendEv @0019aff8 */
void uvria_CContext_ExitFrontend(uvria_Contexto_16 *este)
{
    if (uvria_MR_bReplayViewer && uvria_tGame.em_partida) uvria_g_bDeleteScreenStack = true;
    else if (!uvria_g_bDeleteScreenStack) {
        este->pronto = true;
        return;
    }
    for (int i = este->total - 1; i >= 0; i--) {
        if (!este->telas[i] || (este->manter != -1 && i < este->manter)) continue;
        este->telas[i]->vt->Exit(este->telas[i]);
        if (este->telas[i]) este->telas[i]->vt->destroi_e_apaga(este->telas[i]);
        este->telas[i] = NULL;
        este->ids[i] = 0;
    }
    este->total = 0;
    este->manter = -1;
}

static void uvria_abre_a_primeira(uvria_Contexto_16 *este, bool com_musica)
{
    este->apaga_a_de_cima = false;
    if (este->pronto) return;
    uvria_FE_ForwardToScreen(este->proxima, este->anima_a_proxima, NULL, NULL);
    if (com_musica) uvria_CFEScreen_SetupMusicPlayer();
    este->pronto = true;
}

/* _ZN8CContext12InitFrontendEb @0019a8d4 */
void uvria_CContext_InitFrontend(uvria_Contexto_16 *este, bool com_som)
{
    uvria_CContext_SetViewport();
    if (uvria_tGame.em_partida) {
        este->manter = este->total;
        uvria_abre_a_primeira(este, false);
        if (com_som) uvria_SNDFE_Init(false);
        return;
    }
    uvria_abre_a_primeira(este, true);
    if (uvria_tGame.estado || uvria_tGame.fim) uvria_SNDGAME_Shutdown(false);
    if (com_som) uvria_SNDFE_Init(false);
    if (!este->iniciado) {
        uvria_CXGSBannerAds_InitialiseMoPub("129389e3e59147458a24174a95f5e427", false);
        if (!uvria_notificacoes_iniciadas) uvria_CXGSLocalNotification_Initialise();
        uvria_CXGSAWSBeanstalk_Init("https://fts15net.ftgames.com", "5GB3479Q31X94dO", "njre8j93m", true, false, "data/game/ssl/server.dat");
        uvria_FootballAnalytics_Init();
        uvria_XGSAndroidRewardedVideos_Init();
    } else {
        uvria_CXGSTextureCache_EmptyCache();
        uvria_CFEImages_FreeAtlasCache(uvria_CFEImages_GetInstance(), false);
        uvria_FETU_PreLoadFETextures();
        uvria_CXNetworkGame_GameUpdateLeaderBoardStats(0);
    }
    este->manter = -1;
}

/* memória zerada para a parte comum e mais essas palavras */
static uvria_Tela_16 *uvria_nova_tela(size_t palavras)
{
    return uvria_novo(sizeof(uvria_Tela_16) + palavras * sizeof(void *), 0, 0);
}
static uvria_Tela_16 *uvria_nova_tela_de_paineis(size_t palavras, const void *const *vt)
{
    uvria_Tela_16 *tela = uvria_nova_tela(palavras);
    memset(tela, 0, sizeof *tela + palavras * sizeof(void *));
    uvria_CFEPanelScreen_cria(tela);
    tela->vt = (const uvria_Tela_16_vt *)&vt[2];
    return tela;
}
static uvria_Tela_16 *uvria_nova_tela_simples(size_t palavras, const void *const *vt)
{
    uvria_Tela_16 *tela = uvria_nova_tela(palavras);
    memset(tela, 0, sizeof *tela + palavras * sizeof(void *));
    uvria_CFEScreen_cria(tela);
    tela->vt = (const uvria_Tela_16_vt *)&vt[2];
    return tela;
}

/* _ZN8CContext9NewScreenEi @0019d204 : cria a tela desse número; NULL se não existe. Cada palavra depois da parte comum tem o tamanho de um ponteiro, para caber também em 64 bits */
uvria_Tela_16 *uvria_CContext_NewScreen(uvria_Contexto_16 *este, int32_t id)
{
    uvria_Tela_16 *tela = NULL;
    (void)este;
    switch (id) {
    case 0: uvria_CFESTitle_cria(tela = uvria_nova_tela(57)); break;
    case 1: uvria_CFESMainMenu_cria(tela = uvria_nova_tela(57)); break;
    case 2: {
        uvria_CFESOptions *opcoes = uvria_novo(sizeof *opcoes, 0, 0);
        memset(opcoes, 0, sizeof *opcoes);
        tela = uvria_CFEPanelScreen_cria((uvria_Tela_16 *)opcoes);
        tela->vt = (const uvria_Tela_16_vt *)&uvria_vt_CFESOptions[2];
        uvria_CProfileGameSettings_cria((uvria_CProfileGameSettings *)&opcoes->ajustes);
        break;
    }
    case 4: uvria_CFESLineup_cria(tela = uvria_nova_tela(56)); break;
    case 6: tela = uvria_nova_tela_de_paineis(51, uvria_vt_CFESTeamSelect); break;
    case 7: uvria_CFESUserStats_cria(tela = uvria_nova_tela(54)); break;
    case 8: uvria_CFESOnlineLeaderboards_cria(tela = uvria_nova_tela(49)); break;
    case 9: tela = uvria_nova_tela_de_paineis(64, uvria_vt_CFESControl); break;
    case 10: uvria_CFESSingleTeamSelect_cria(tela = uvria_nova_tela(49)); break;
    case 11: uvria_CFESGroupSelect_cria(tela = uvria_nova_tela(54)); break;
    case 12: uvria_CFESMultiCreate_cria(tela = uvria_nova_tela(50)); break;
    case 13: uvria_CFESMultiJoin_cria(tela = uvria_nova_tela(97)); break;
    case 14: uvria_CFESMultiLobby_cria(tela = uvria_nova_tela(72)); break;
    case 15: tela = uvria_nova_tela_de_paineis(57, uvria_vt_CFESCredits); break;
    case 16: uvria_CFESMatchStats_cria(tela = uvria_nova_tela(97)); break;
    case 17: uvria_CFESTeamStats_cria(tela = uvria_nova_tela(50)); break;
    case 18: uvria_CFESGameModeSelect_cria(tela = uvria_nova_tela(51)); break;
    case 20: uvria_CFESSettings_cria(tela = uvria_nova_tela(49)); break;
    case 21: uvria_CFESMultiMatchMaking_cria(tela = uvria_nova_tela(49)); break;
    case 22: uvria_CFESMultiPreGameStats_cria(tela = uvria_nova_tela(49)); break;
    case 23: uvria_CFESPauseMenu_cria(tela = uvria_nova_tela(3186)); break;
    case 24: tela = uvria_nova_tela_simples(8, uvria_vt_CFESReplay); break;
    case 25: uvria_CFESReplayViewer_cria(tela = uvria_nova_tela(48)); break;
    case 26: tela = uvria_nova_tela_simples(1, uvria_vt_CFESTrainingMenu); break;
    case 28: tela = uvria_nova_tela_simples(1, uvria_vt_CFESFTSInfo); break;
    case 29: uvria_CFESEnterLoginDetails_cria(tela = uvria_nova_tela(50)); break;
    case 30: uvria_CFESMyProfile_cria(tela = uvria_nova_tela(50)); break;
    case 31: uvria_CFESCustomDataHub_cria(tela = uvria_nova_tela(2615)); break;
    case 32: tela = uvria_nova_tela_de_paineis(66, uvria_vt_CFESShootoutTakerSelect); break;
    case 33: tela = uvria_nova_tela_de_paineis(48, uvria_vt_CFESCustomDataTeamName); break;
    case 34: uvria_CFESPreGame_cria(tela = uvria_nova_tela(5)); break;
    case 35: uvria_CFESMultiHub_cria(tela = uvria_nova_tela(54)); break;
    case 39: uvria_CFESSelectPlayer_cria(tela = uvria_nova_tela(52)); break;
    case 40: uvria_CFESShop_cria(tela = uvria_nova_tela(56)); break;
    case 41: uvria_CFESSeasonManagerName_cria(tela = uvria_nova_tela(49)); break;
    case 42: uvria_CFESSeasonHub_cria(tela = uvria_nova_tela(55)); break;
    case 44: uvria_CFESSeasonObjectives_cria(tela = uvria_nova_tela(51)); break;
    case 45: uvria_CFESSeasonSummary_cria(tela = uvria_nova_tela(441)); break;
    case 46: uvria_CFESSeasonFinanceSummary_cria(tela = uvria_nova_tela(49)); break;
    case 47: uvria_CFESSeasonEmails_cria(tela = uvria_nova_tela(49)); break;
    case 48: uvria_CFESSeasonOptions_cria(tela = uvria_nova_tela(54)); break;
    case 49: uvria_CFESSeasonSchedule_cria(tela = uvria_nova_tela(51)); break;
    case 50: uvria_CFESSeasonManager_cria(tela = uvria_nova_tela(92)); break;
    case 51: uvria_CFESSeasonStadium_cria(tela = uvria_nova_tela(66)); break;
    case 52: uvria_CFESAgentHire_cria(tela = uvria_nova_tela(49)); break;
    case 53: uvria_CFESSeasonMyClub_cria(tela = uvria_nova_tela(56)); break;
    case 54: uvria_CFESSeasonStatistics_cria(tela = uvria_nova_tela(51)); break;
    case 55: uvria_CFESSeasonWelcome_cria(tela = uvria_nova_tela(48)); break;
    case 56: uvria_CFESTransfersSquadStatus_cria(tela = uvria_nova_tela(49)); break;
    case 57: uvria_CFESTransfersSearch_cria(tela = uvria_nova_tela(55)); break;
    case 58: uvria_CFESTransfersSearchResults_cria(tela = uvria_nova_tela(50)); break;
    case 59: uvria_CFESCoachingHUB_cria(tela = uvria_nova_tela(49)); break;
    case 60: uvria_CFESCoachingResults_cria(tela = uvria_nova_tela(56)); break;
    case 61: uvria_CFESCoachingSelectType_cria(tela = uvria_nova_tela(49)); break;
    case 62: uvria_CFESCustomDataLeagueHub_cria(tela = uvria_nova_tela(48)); break;
    case 63: uvria_CFESCustomDataNumberColours_cria(tela = uvria_nova_tela(98)); break;
    case 64: uvria_CFESCustomDataLeagueName_cria(tela = uvria_nova_tela(321)); break;
    case 65: uvria_CFESCustomDataPlayerName_cria(tela = uvria_nova_tela(52)); break;
    case 66: uvria_CFESCustomDataImportImage_cria(tela = uvria_nova_tela(306)); break;
    default: return NULL;
    }
    uvria_CFEScreen_SetScreenID(tela, id);
    return tela;
}

/* ---- anúncios e passe VIP ---- */

static void uvria_para_o_som(bool na_partida)
{
    uvria_SNDFE_Music_Pause();
    if (na_partida) uvria_SNDGAME_Pause(true);
}

/* _ZN8CContext21CheckAdvertFrameCountEv @0019ee54 : 50 quadros sem anúncio */
bool uvria_CContext_CheckAdvertFrameCount(void)
{
    if (uvria_CContext_s_iAdvertFrameCount >= 50) return true;
    uvria_CContext_s_iAdvertFrameCount++;
    return false;
}

/* _ZN8CContext29VideoAdCurrencyRewardCallbackEi @0019e640 */
void uvria_CContext_VideoAdCurrencyRewardCallback(int32_t quanto)
{
    if (quanto < 1) return;
    uvria_FootballAnalytics_LogEvent(0x40, false);
    uvria_FE_iVideoReward = quanto;
    uvria_FE_bAddVideoCredits = true;
}

static void uvria_toca_video(int32_t zona, int32_t evento)
{
    if (uvria_CXGSRewardedVideos_PlayVideo(zona, false, false, uvria_CContext_VideoAdCurrencyRewardCallback) < 0) return;
    uvria_para_o_som(true);
    uvria_FootballAnalytics_LogEvent(evento, false);
    uvria_CContext_s_iAdvertFrameCount = 0;
}

/* _ZN8CContext16DisplayVideoAdCBEiPv @0019e690 */
bool uvria_CContext_DisplayVideoAdCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 1) uvria_toca_video(uvria_CContext_s_eVideoAdWaiting, 0x41);
    uvria_CContext_s_eVideoAdWaiting = 7;
    return false;
}

static void uvria_oferece_video(int32_t zona)
{
    uvria_CContext_s_eVideoAdWaiting = zona;
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CContext_DisplayVideoAdCB, NULL, uvria_CFEWatchVideoDialog_Init, uvria_CFEWatchVideoDialog_Shutdown, uvria_CFEWatchVideoDialog_Render, uvria_CFEWatchVideoDialog_Process, uvria_FTSstring(0x642), 1, true);
}

/* _ZN8CContext14DisplayVideoAdEb13EVideoAdZones @0019e734 */
int32_t uvria_CContext_DisplayVideoAd(bool pergunta, int32_t zona)
{
    if (pergunta) uvria_oferece_video(zona);
    else uvria_toca_video(zona, 0x42);
    return -1;
}

/* _ZN8CContext30AttemptToDisplayInterstitialAdEv @0019b1e0 */
bool uvria_CContext_AttemptToDisplayInterstitialAd(void)
{
    if (uvria_XNET_bAreLinked || !uvria_CXGSInterstitials_IsAvailable() || !uvria_CXGSInterstitials_ShowInterstitial()) return false;
    uvria_para_o_som(UVRIA_MENU == UVRIA_NA_PARTIDA_16);
    uvria_CContext_s_iAdvertFrameCount = 0;
    return true;
}

/* _ZN8CContext31LookAtDisplayingAdvertPostMatchEv @0019e844 : depois da partida, um vídeo com prêmio ou um anúncio de tela cheia; tendo os dois, sorteia */
void uvria_CContext_LookAtDisplayingAdvertPostMatch(uvria_Contexto_16 *este)
{
    (void)este;
    if (uvria_FE_bRewardDialogFromFrontend || uvria_XNET_bAreLinked) return;
    bool video = uvria_CFEPostMatchRewardDialog_ms_bPlayVideo && uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 2);
    if (uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd) {
        bool tela_cheia = uvria_CXGSInterstitials_IsAvailable();
        if (video && tela_cheia) video = uvria_SYS_RandomMinMax(0, 99) >= 50;
        if (!video) {
            if (!tela_cheia) return;
            uvria_CContext_AttemptToDisplayInterstitialAd();
            uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd = false;
            return;
        }
    }
    if (!video) return;
    uvria_SNDFE_PlaySFX(40, 1.0f);
    uvria_FE_bRewardedVideoTriggered = true;
    uvria_FE_bRewardedVideoAwardTicket = false;
    uvria_oferece_video(2);
    uvria_CFEPostMatchRewardDialog_ms_bPlayVideo = false;
}

/* com o passe comprado, continua de onde o jogador foi barrado */
static void uvria_segue_com_o_vip(void)
{
    switch (uvria_UNLOCKABLES_eVIPUnlockTrigger) {
    case 0:
    case 1:
    case 2: uvria_CFESGameModeSelect_s_bProcessMenu = true; break;
    case 3: uvria_FE_ForwardToScreen(0x27, true, &uvria_tGame.times[uvria_CGameSetup_ms_iSide[uvria_XNET_iLinkNumber]], (void *)3); break;
    case 4: uvria_FE_ForwardToScreen(0x1f, true, NULL, NULL); break;
    case 8: uvria_CFESSeasonWelcome_UnlockedVip(); break;
    default: break;
    }
}

/* _ZN8CContext23PurchaseVIPPassCallbackEiPv @0019eba8 : 1 compra na loja, 2 paga com moedas */
bool uvria_CContext_PurchaseVIPPassCallback(int32_t escolha, void *dados)
{
    (void)dados;
    if (uvria_CContext_s_pDescText) {
        uvria_apaga_vetor(uvria_CContext_s_pDescText);
        uvria_CContext_s_pDescText = NULL;
    }
    if (escolha == 1) uvria_CFESShop_BuyProduct(7);
    else if (escolha == 2) {
        int32_t tem = uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
        if (tem < uvria_CConfig_GetVar(0x91)) {
            uvria_CREDITS_ePurchaseTrigger = 1;
            const uvria_letra *titulo = uvria_FTSstring(0x5d);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, uvria_FTSstring(0x63d), 0, NULL, 0, 0x80, false);
        } else {
            if ((uint32_t)uvria_UNLOCKABLES_eVIPUnlockTrigger < 9) uvria_CUnlockables_UnlockVIPPass(true);
            uvria_segue_com_o_vip();
        }
    }
    return false;
}

/* _ZN8CContext25DisplayVIPPurchaseMessageEv @0019ea98 : cancelar, comprar pelo preço da loja ou pagar com moedas */
void uvria_CContext_DisplayVIPPurchaseMessage(void)
{
    uvria_letra preco[64], moedas[128], botoes[3][128];
    uvria_CFESShop_GetItemPrice(7, preco);
    uvria_xsnprintf(botoes[0], UVRIA_CABEM(botoes[0]), uvria_FTSstring(0xe7));
    uvria_xsnprintf(botoes[1], UVRIA_CABEM(botoes[1]), u"%s - \n%s", uvria_FTSstring(0x9c0), preco);
    const uvria_letra *formato = uvria_FTSstring(0x759);
    uvria_xsnprintf(moedas, UVRIA_CABEM(moedas), formato, uvria_CConfig_GetVar(0x91));
    uvria_xsnprintf(botoes[2], UVRIA_CABEM(botoes[2]), u"%s - \n%s", uvria_FTSstring(0x9c0), moedas);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CContext_PurchaseVIPPassCallback, NULL, 2, uvria_FTSstring(0x9c0), uvria_CContext_s_pDescText, 1, botoes[0], 3, 0x80, false);
}

/* _ZN8CContext22PurchaseVIPPassMessageEPKw @0019edd4 */
void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *texto)
{
    uvria_CContext_s_pDescText = uvria_novo_vetor((uvria_xstrlen(texto) + 1) * sizeof *texto, 0, 0);
    uvria_xstrcpy(uvria_CContext_s_pDescText, texto);
    if (uvria_CFESShop_HaveRequestedProduts()) uvria_CContext_DisplayVIPPurchaseMessage();
    else uvria_CFESShop_Connect(uvria_CContext_DisplayVIPPurchaseMessage);
}

/* _ZN8CContext16AndroidExitAppCBEiPv @0019b524 */
bool uvria_CContext_AndroidExitAppCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_Java_16 *java = uvria_AndroidApp_GetJNI();
        void *classe = uvria_AndroidApp_FindJavaClass("MainActivity");
        uvria__JNIEnv_CallStaticVoidMethod(java, classe, java->vt->GetStaticMethodID(java, classe, "TerminateApp", "()V"));
        java->vt->DeleteLocalRef(java, classe);
    }
    return true;
}

/* ---- arquivos que vêm da internet ---- */

/* _ZN8CContext21AttemptConfigDownloadEb @0019c044 */
bool uvria_CContext_AttemptConfigDownload(bool agora_mesmo)
{
    int32_t agora = uvria_CXGSServerTime_GetDateTime(true, false), espera = uvria_CConfig_GetVar(0), tenta_de_novo = uvria_CConfig_GetVar(1);
    int32_t tentou = uvria_CContext_ms_iConfigDownloadAttemptedTick, conseguiu = uvria_CContext_ms_iConfigDownloadSuccessTick;
    bool vai = tentou == 0 || agora_mesmo || (conseguiu ? conseguiu + espera < agora : tentou + tenta_de_novo < agora);
    if (!vai) return false;
    uvria_CContext_ms_iConfigDownloadSuccessTick = 0;
    uvria_CContext_ms_iConfigDownloadAttemptedTick = agora;
    uvria_CDownloads_StartDownload(0, uvria_CDownloads_ConfigFileDownloadProcess, uvria_CDownloads_ConfigFileDownloadSuccess, uvria_CDownloads_ConfigFileDownloadFail);
    return true;
}

/* _ZN8CContext25AttemptDailyMatchDownloadEb @0019c140 : diferente do outro, depois que consegue conta da última tentativa */
bool uvria_CContext_AttemptDailyMatchDownload(bool agora_mesmo)
{
    int32_t agora = uvria_CXGSServerTime_GetDateTime(true, false), espera = uvria_CConfig_GetVar(2), tenta_de_novo = uvria_CConfig_GetVar(3);
    int32_t tentou = uvria_CContext_ms_iDailyMatchDownloadAttemptedTick;
    bool vai = tentou == 0 || agora_mesmo || tentou + (uvria_CContext_ms_iDailyMatchDownloadSuccessTick ? espera : tenta_de_novo) < agora;
    if (!vai) return false;
    uvria_CContext_ms_iDailyMatchDownloadSuccessTick = 0;
    uvria_CContext_ms_iDailyMatchDownloadAttemptedTick = agora;
    uvria_CDownloads_StartDownload(1, uvria_CDownloads_DailyMatchFileDownloadProcess, uvria_CDownloads_DailyMatchFileDownloadSuccess, uvria_CDownloads_DailyMatchFileDownloadFail);
    return true;
}

/* _ZN8CContext18CheckNewDailyMatchEb @0019e544 : lê o desafio quando chega um arquivo novo ou vira o dia */
bool uvria_CContext_CheckNewDailyMatch(bool a)
{
    if (uvria_CDownloads_HaveNewDailyMatchFile()) {
        uvria_CDownloads_LoadDailyMatchFile(a);
        uvria_CDownloads_SetHaveNewDailyMatchFile(false);
        if (uvria_DMC_tDailyMatchChallengeInfo[0] != uvria_CConfig_ms_iExpectedFileVersion[0] && uvria_CDownloads_HaveNewDailyMatchFile()) uvria_CDownloads_LoadDailyMatchFile(false);
        return true;
    }
    if (!uvria_DMC_tDailyMatchChallengeInfo[2]) return false;
    int32_t hoje = uvria_CXGSServerTime_GetDateTime(false, false) / 86400;
    if (uvria_DMC_tDailyMatchChallengeInfo[2] / 86400 == hoje) return false;
    uvria_CDownloads_LoadDailyMatchFile(a);
    return true;
}

/* _ZN8CContext18CheckNewConfigFileEv @0019b280 : arquivo de configuração novo: vê se há elenco e textos novos e pergunta se quer atualizar */
bool uvria_CContext_CheckNewConfigFile(void)
{
    bool novo = uvria_CDownloads_HaveNewConfigFile();
    if (novo) {
        if (uvria_CDownloads_LoadConfigFile()) {
            if (uvria_MP_bDefaultsSet) {
                uvria_CCredits_SetDefaults();
                uvria_CUnlockables_Init(true);
                uvria_CCredits_SetLastCreditAwardTime(uvria_CXGSServerTime_GetDateTime(true, true), true);
                uvria_CProfileGameSettings_SetAllDefaults(&uvria_MP_cMyProfile.opcoes);
                uvria_MP_cMyProfile.opcoes.dificuldade = (uint16_t)uvria_CConfig_GetVar(0x83);
                uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
                uvria_MP_bDefaultsSet = false;
                uvria_SNDGEN_Init();
            }
            uvria_CDataBase_SetUpdateAvailable(false);
            int32_t versao = uvria_CDataBase_GetFileVersion(2, 0);
            if (versao == -1) uvria_CDownloads_SetDownloadDatabaseFiles(0x3c);
            else if (versao < uvria_CConfig_GetVar(5)) uvria_CDataBase_SetUpdateAvailable(true);
            for (int i = 0; i < 3; i++) {
                int32_t esperada = uvria_CConfig_GetVar(8 + i);
                if (uvria_CTextDatabase_GetCurrentVersion(i) < esperada) uvria_CDownloads_SetDownloadDatabaseFiles(0x1c0);
            }
            if (uvria_CDataBase_GetUpdateAvailable() && !uvria_CDownloads_ms_bAskedToUpdate) {
                const uvria_Contexto_16 *c = uvria_CContext_ms_pThis;
                bool na_abertura = (uint32_t)c->telas[c->total - 1]->id < 2;
                uvria_CDownloads_ms_bAskedToUpdate = true;
                const uvria_letra *titulo = uvria_FTSstring(0xa3d);
                uvria_CMessageBoxHandler_NewMessageBox(na_abertura ? uvria_CFESMainMenu_ApplyDBUpdateCB : uvria_CFESSeasonHub_ApplyDBUpdateCB, NULL, 3, titulo, uvria_FTSstring(na_abertura ? 0xa3c : 0xa47), 1, NULL, 0, 0x80, false);
            }
        }
        uvria_CDownloads_SetHaveNewConfigFile(false);
    }
    if (uvria_CDownloads_GetDownloadDatabaseFiles() && uvria_CDownloads_InitialiseDBDownloads()) uvria_CDownloads_SetDownloadDatabaseFiles(0);
    uvria_CTextDatabase_ReloadIfRequired(uvria_MP_cMyProfile.opcoes.idioma);
    return novo;
}

/* ---- desenhar ---- */

/* _ZN8CContext8Render3DEi @0019c5d4 */
void uvria_CContext_Render3D(uvria_Contexto_16 *este, int32_t indice)
{
    if (indice < 0 || !este->telas[indice] || uvria_CFEComponent_s_fTransitionTime_Diff != 0.0f) return;
    uvria_CContext_End2DScene();
    uvria_CContext_Begin2DScene();
    if (!uvria_tGame.em_partida) uvria_GFXSCENE_Apply(false);
    uvria_XGSClear(false, 0, true, false, 0);
    uvria_glEnable(0xb71);              /* GL_DEPTH_TEST */
    uvria_glDepthFunc(0x203);           /* GL_LEQUAL */
    uvria_glDepthMask(1);
    este->telas[indice]->vt->Render3D(este->telas[indice]);
    uvria_CFEEffects_Render();
    uvria_CContext_End2DScene();
    uvria_CContext_Begin2DScene();
}

static void uvria_desenha_tela(uvria_Tela_16 *tela, int32_t sentido)
{
    uvria_CFEComponent_SetTransitionDirection(sentido);
    tela->vt->Render(tela);
    if (tela->titulo) tela->titulo->peca.vt->Render(&tela->titulo->peca);
}
static void uvria_desenha_ajuda(uvria_Tela_16 *tela, bool de_cima)
{
    uvria_CFEHelpTextManager_TopScreenRender(tela->ajuda, de_cima);
    uvria_CFEHelpTextManager_Render(tela->ajuda);
}

/* _ZN8CContext12RenderScreenEib @0019c6b4 : sentido 0 parada, 1 a que sai, 2 a que entra */
void uvria_CContext_RenderScreen(uvria_Contexto_16 *este, int32_t indice, bool por_cima_do_3d)
{
    if (indice < 0 || !este->telas[indice]) return;
    uvria_Tela_16 *tela = este->telas[indice];
    tela->quadros++;
    if (por_cima_do_3d) {
        tela->vt->RenderOver3D(tela);
        return;
    }
    bool parada = uvria_CFEComponent_s_fTransitionTime_Diff == 0.0f;
    if (parada || (indice == 0 && !uvria_tGame.em_partida)) {
        uvria_desenha_tela(tela, 0);
        if (tela->ajuda) uvria_CFEHelpTextManager_EnableDrawBG(tela->ajuda, !uvria_CReplay_Playing());
    } else {
        if (indice > 0 && este->desenha_a_de_baixo) {
            uvria_Tela_16 *baixo = este->telas[indice - 1];
            uvria_desenha_tela(baixo, 1);
            if (baixo->ajuda) {
                uvria_CFEHelpTextManager_TopScreenRender(baixo->ajuda, false);
                uvria_CFEHelpTextManager_EnableDrawBG(baixo->ajuda, true);
                uvria_CFEHelpTextManager_Render(baixo->ajuda);
            }
        }
        uvria_desenha_tela(tela, 2);
        if (tela->ajuda && indice > 0) uvria_CFEHelpTextManager_EnableDrawBG(tela->ajuda, false);
    }
    if (tela->ajuda) uvria_desenha_ajuda(tela, true);
    uvria_CFEScreen_Scroller_RenderScrollBar(tela);
    uvria_CXGSDisplayAchievements_Render(uvria_CGameFeats_RenderAchievement);
    uvria_CXGSBannerAds_RenderBackground(0xff3c3c3c, 0, false, uvria_CContext_s_fViewportHeight / uvria_CContext_s_fHardwareHeight);
    uvria_CFEScreen_RenderMusicPlayer();
}

static void uvria_desenha_por_cima(uvria_Contexto_16 *este, int32_t indice)
{
    if (indice < 0 || !este->telas[indice]) return;
    este->telas[indice]->quadros++;
    este->telas[indice]->vt->RenderOver3D(este->telas[indice]);
}
/* cinco barrinhas do sinal da rede, pela média do atraso */
static void uvria_desenha_sinal(void)
{
    float media = (uvria_atraso_medio * 7.0f + (float)uvria_CXNetworkKeyShareManager_s_uKeyShareStatsPacketLatency) * 0.125f;
    float sinal = floorf(1666.6667f / media), y = uvria_CContext_s_fViewportHeight - 20.0f;
    uvria_atraso_medio = media;
    for (float i = 0.0f; i < 5.0f; i += 1.0f) {
        float altura = (i + 1.0f) / 5.0f * 20.0f, topo = 20.0f - altura + 0.0f, dx = 0.0f - (4.0f - i), x = (i + 5.0f) * 4.0f + 87.0f;
        uint32_t cor = i > sinal ? 0xc8404040 : sinal > 3.0f ? 0xff00ff00 : sinal > 2.0f ? 0xffffa500 : 0xffff0000;
        uvria_FTS2D_DrawRectCol(dx + x, y + -10.0f + topo, 4.0f, altura, 0xff000000);
        uvria_FTS2D_DrawRectCol(dx + (x + 1.0f), y + -9.0f + topo, 2.0f, altura + -2.0f, cor);
    }
}

/* _ZN8CContext10RenderCoreEv @0019cd88 */
void uvria_CContext_RenderCore(uvria_Contexto_16 *este)
{
    int32_t cima = este->total - 1;
    while (cima >= 0 && !este->telas[cima]->vt->IsFullscreen(este->telas[cima])) cima--;
    uvria_CContext_RenderScreen(este, cima, false);
    uvria_GFXFADE_Render();
    if (uvria_CMessageBoxHandler_GetRenderOver3D()) {
        uvria_CContext_Render3D(este, cima);
        uvria_desenha_por_cima(este, cima);
        uvria_CMessageBoxHandler_Render();
    } else {
        uvria_CMessageBoxHandler_Render();
        uvria_CContext_Render3D(este, cima);
        uvria_desenha_por_cima(este, cima);
    }
    uvria_CFELoadingDialog_Render(NULL);
    if (uvria_CXNetworkGame_GameShowWaitingMessage()) {
        uvria_letra texto[255];
        uvria_FTS2D_DrawRectCol(0.0f, 0.0f, uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight, 0x60000000);
        uvria_FTS2D_DrawRectCol(0.0f, uvria_CContext_s_fViewportHeight * 0.5f + -48.0f, uvria_CContext_s_fViewportWidth, 96.0f, 0xa4000000);
        uvria_FESU_SetFont(3);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(0xffffffff, 0);
        memset(texto, 0, sizeof texto);
        uvria_xsnprintf(texto, UVRIA_CABEM(texto), uvria_FTSstring(0x119));
        uvria_XGSFont_PrintWrapfUnicode(uvria_CContext_s_fViewportWidth * 0.5f, uvria_CContext_s_fViewportHeight * 0.5f + -16.0f, 2, uvria_CContext_s_fViewportWidth + -16.0f, uvria_CContext_s_fViewportHeight + -16.0f, texto);
    }
    if (!uvria_XNET_bAreLinked) return;
    bool sem_sinal = false;
    if (cima >= 0) {
        int32_t id = uvria_CContext_ms_pThis->ids[cima];
        sem_sinal = id == 3 || id == 4;
    }
    if (!sem_sinal && uvria_CXNetworkGame_GameIsOnline()) uvria_desenha_sinal();
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_ms_eErrorType != 0) {
        uvria_CContext_End2DScene();
        uvria_CContext_Begin2DScene();
        uvria_CXNetworkGame_RenderError();
    }
}

static void uvria_apaga_atras_do_video(void)
{
    if (uvria_CXGSRewardedVideos_AdOnScreen()) uvria_FTS2D_DrawRectCol(0.0f, 0.0f, uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight, 0xff000000);
}
static void uvria_desenha_menu(uvria_Contexto_16 *este)
{
    uvria_quadros_do_menu++;
    if (!uvria_XGSBeginScene(NULL)) return;
    uvria_XGSClear(true, 0xff000000, true, true, 0);
    uvria_CContext_Begin2DScene();
    uvria_Imagem_2d fundo;
    float x, y, largura, altura, escala;
    uvria_FETU_GetImage(&fundo, "PKG:/Data/FE/UI/fe_background.png", false, -1, false, false);
    uvria_CContext_GetBackgroundDimensions(&x, &y, &largura, &altura, &escala, fundo);
    uvria_FTS2D_DrawTexScale_imagem(&fundo, x, y, largura, altura);
    uvria_XGSClear(true, 0xff000000, true, false, 0);
    uvria_CContext_RenderCore(este);
    uvria_apaga_atras_do_video();
    uvria_CContext_End2DScene();
    uvria_XGSEndScene();
    uvria_XGSPresentScene(true);
}
/* a marca no canto do vídeo que está sendo gravado */
static void uvria_desenha_marca(void)
{
    uvria_Imagem_2d marca;
    uvria_XGS2D_BeginScene();
    uvria_XGS2D_BeginBatch();
    uvria_FETU_GetImage(&marca, "PKG:/Data/FE/fts_logo_short.png", false, -1, false, false);
    float escala = uvria_CContext_s_fHardwareHeight * (1 / 512.0f);
    marca.meia_altura = (int32_t)(escala * (float)marca.meia_altura);
    marca.meia_largura = (int32_t)(escala * (float)marca.meia_largura);
    uvria_FTS2D_DrawTexScaleCol_imagem(&marca, 3.0f, uvria_CContext_s_fHardwareHeight - (float)marca.meia_altura + -3.0f, (float)marca.meia_largura, (float)marca.meia_altura, 0x66ffffff);
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_EndScene();
}

/* _ZN8CContext6RenderEv @0019c984 */
void uvria_CContext_Render(uvria_Contexto_16 *este)
{
    uvria_GFXRENDER_UpdateFPS();
    if (UVRIA_MENU == UVRIA_NO_MENU_16) uvria_desenha_menu(este);
    if (UVRIA_MENU != UVRIA_NA_PARTIDA_16) return;
    if (uvria_CLoadingScreen_ms_bInited) {
        uvria_CLoadingScreen_Render(true);
        return;
    }
    uvria_GFXRENDER_PreRender();
    uvria_XGSBeginScene(NULL);
    uvria_CContext_SetViewport();
    uvria_XGSClear(true, 0, true, true, 0);
    uvria_GFXRENDER_Render();
    uvria_CContext_Begin2DScene();
    if (!uvria_CGameLoop_IsPaused()) uvria_CXGSBannerAds_RenderBackground(0xff3c3c3c, 0, false, uvria_CContext_s_fViewportHeight / uvria_CContext_s_fHardwareHeight);
    uvria_GFXRENDER_RenderDebug();
    uvria_GFXFADE_Render();
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_ms_eErrorType) uvria_CXNetworkGame_RenderError();
    uvria_apaga_atras_do_video();
    uvria_CContext_End2DScene();
    if (uvria_CReplay_s_bRecordingXVID) uvria_desenha_marca();
    uvria_XGSEndScene();
    uvria_XGSPresentScene(true);
    if (uvria_CReplay_s_bRecordingXVID && !uvria_GFXFADE_IsFading() && uvria_CReplay_GetState() != 1) uvria_MR_SaveXVIDFrame();
}

/* ---- processar ---- */

/* o que cada parte manda fazer depois */
typedef enum { UVRIA_ACABA, UVRIA_SEGUE, UVRIA_TROCOU } uvria_Depois_16;

static void uvria_som_dos_anuncios(bool na_partida)
{
    if (!uvria_SNDFE_Music_pSource) return;
    if (uvria_CXGSBannerAds_HaveOpenedModal()) {
        if (na_partida) uvria_SNDGAME_Pause(true);
        else uvria_SNDFE_Music_Pause();
    } else if (uvria_CXGSBannerAds_HaveClosedModal()) {
        if (na_partida) uvria_SNDGAME_Resume();
        else uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
    }
}

/* a carga da partida; diz se já acabou */
static bool uvria_carrega_partida(float tempo)
{
    if (!uvria_CLoadingScreen_ms_bStarted) {
        if (uvria_CLoadingScreen_Process(tempo)) uvria_CLoadingScreen_Start();
        uvria_SNDFE_Process();
        return false;
    }
    if (uvria_XNET_bAreLinked) uvria_CXNetworkGame_GameTimeOutClear();
    uvria_GFXRENDER_SetForceRender(true);
    uvria_LoadGameAssets();
    if (!uvria_CContext_s_bLoadComplete) {
        if (uvria_GFXFADE_IsFadingOut() == 1) uvria_GFXFADE_Update(false);
        else {
            uvria_CLoadingScreen_Update();
            uvria_SNDFE_Process();
            uvria_XGSThread_Sleep(5);
        }
        return false;
    }
    uvria_CLoadingScreen_Shutdown(true);
    uvria_SNDGAME_Shutdown(true);
    uvria_FE_DeleteScreenStack(0, NULL);
    uvria_CXNetworkKeyShareManager_KeyShareSetActive(true, false);
    return true;
}

static uvria_Depois_16 uvria_um_passo_da_partida(float tempo)
{
    uvria_CGFXPrecipitation_Update();
    uvria_CGFXLensFlare_Update();
    if (uvria_tGame.fim) return UVRIA_TROCOU;
    if (uvria_CGameLoop_IsPaused()) {
        uvria_SYSIGM_Process(tempo);
        uvria_CGraphicsHUD_Process();
        uvria_CAM_UpdateAll();
        uvria_CGFXFX_Update(tempo);
        uvria_CAM_UpdateAll();
        return UVRIA_ACABA;
    }
    if (uvria_FE_bBackButtonPressed) {
        uvria_tGame.pediu_pausa = true;
        uvria_FE_bBackButtonPressed = false;
        return UVRIA_TROCOU;
    }
    if (uvria_CGameLoop_s_eDisplayHelp == -1) uvria_CGameLoop_Run();
    if (uvria_tGame.fim) return UVRIA_SEGUE;
    uvria_CGfxCameraFlashes_Process();
    uvria_CGraphicsHUD_Process();
    uvria_CGfxCrowd_Process(NULL);
    uvria_CGfxStadiumProps_Process();
    uvria_CGfxEnv_Process(tempo);
    uvria_CGfxAdboard_Process(-1.0f);
    uvria_GFXNET_Update();
    uvria_CGfxPitch_Update(tempo);
    uvria_CGfxPlayer_UpdateProps();
    uvria_CGFXFX_Update(tempo);
    uvria_CUI3D_Update(tempo);
    uvria_XCTRL_Process_ClearTriggers();
    return UVRIA_TROCOU;
}

static uvria_Depois_16 uvria_processa_partida(float tempo)
{
    if (uvria_CXGSInterstitials_IsDisplayed()) return UVRIA_ACABA;
    if (uvria_CMatchSetup_ms_tInfo[0] && uvria_CMessageBoxHandler_GetActive()) uvria_CMessageBoxHandler_Process();
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_ms_eErrorType) {
        uvria_CXNetworkGame_ProcessError();
        return UVRIA_ACABA;
    }
    if (uvria_CLoadingScreen_ms_bInited && !uvria_carrega_partida(tempo)) return UVRIA_ACABA;
    for (int passo = 0; passo < 2; passo++) {           /* dois passos por quadro */
        uvria_Depois_16 depois = uvria_um_passo_da_partida(tempo);
        if (depois != UVRIA_TROCOU) return depois;
        uvria_GFXFADE_Update(false);
        if (uvria_tGame.fim) {
            uvria_CGameLoop_Finish();
            break;
        }
    }
    return UVRIA_SEGUE;
}

/* o botão voltar do aparelho */
static void uvria_volta(uvria_Tela_16 *tela)
{
    switch (tela->id) {
    case 0x01: {
        const uvria_letra *titulo = uvria_FTSstring(0x135);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CContext_AndroidExitAppCB, NULL, 1, titulo, uvria_FTSstring(0xa57), 0, NULL, 0, 0x80, false);
        break;
    }
    case 0x19:
        uvria_FE_DeleteScreenStack(0, NULL);
        uvria_FE_ForwardToScreen(1, true, NULL, NULL);
        break;
    case 0x2a: uvria_CFESSeasonHub_Backout(); break;
    case 0x37: uvria_FE_FlowBack(); break;
    default:
        if (uvria_CFEScreen_HasHelpText(tela, 1)) uvria_FE_BackToScreen(true, false, true);
        break;
    }
    uvria_FE_bBackButtonPressed = false;
}

static void uvria_processa_tela(uvria_Contexto_16 *este)
{
    bool livre = true;
    if (uvria_CMessageBoxHandler_GetActive()) {
        if (uvria_FE_bBackButtonPressed && !uvria_CFEPostMatchRewardDialog_ativo) uvria_CMessageBoxHandler_ShutDown();
        else uvria_CMessageBoxHandler_Process();
        livre = false;
        uvria_FE_bBackButtonPressed = false;
    }
    if (uvria_CFELoadingDialog_GetActive()) {
        uvria_CFELoadingDialog_Process();
        return;
    }
    if (!livre) return;
    uvria_Tela_16 *tela = este->telas[este->total - 1];
    if (uvria_FE_bBackButtonPressed && !(tela->id == 0x17 && UVRIA_MENU == UVRIA_NA_PARTIDA_16)) uvria_volta(tela);
    else {
        uvria_CFEScreen_Scroller_Process_Screen(tela);
        tela = este->telas[este->total - 1];
        tela->vt->Process(tela);
    }
    uvria_CFECompControl_ProcessComponent();
    uvria_CFEScreen_ProcessMusicPlayer();
}

static uvria_Depois_16 uvria_processa_menu(uvria_Contexto_16 *este, float tempo)
{
    uvria_CDownloads_ProcessDownloads();
    if (uvria_CDownloads_ConfigFileLoaded() && uvria_CDownloads_GetDownloadFilesInfo()->faltam == 0) uvria_CContext_AttemptConfigDownload(false);
    if (uvria_CDownloads_DailyMatchFileLoaded() && uvria_CDownloads_GetDownloadFilesInfo()->faltam == 0) uvria_CContext_AttemptDailyMatchDownload(false);
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_ms_eErrorType) {
        uvria_CXNetworkGame_ProcessError();
        return UVRIA_ACABA;
    }
    if (este->total < 1 || !este->telas[este->total - 1]) return UVRIA_ACABA;
    if (!este->iniciado && uvria_quadros_do_menu >= 2) este->iniciado = true;
    uvria_GFXFADE_Update(true);
    uvria_CFEEffects_Update(tempo);
    uvria_CFETouchPointer_Update(tempo);
    bool terminou = false;
    if (tempo > 0.0f) uvria_CFEComponent_UpdateTransitionTimers(tempo, &terminou, &este->desenha_a_de_baixo);
    if (terminou) {
        if (este->apaga_a_de_cima) {
            uvria_CContext_DeleteTopScreen(este);
            este->apaga_a_de_cima = false;
        }
        if (este->vai_para_a_partida) {
            este->vai_para_a_partida = false;
            uvria_Context_SwitchTo(UVRIA_NA_PARTIDA_16, true);
            return UVRIA_TROCOU;
        }
    }
    if (uvria_CFEComponent_s_fTransitionTime_Diff == 0.0f) uvria_processa_tela(este);
    uvria_SNDFE_Process();
    return UVRIA_SEGUE;
}

/* _ZN8CContext7ProcessEfi @0019b5b4 : um quadro do menu (contexto 0) ou da partida; true se trocou do menu para a partida. Guarda: nenhuma tela aberta */
bool uvria_CContext_Process(uvria_Contexto_16 *este, float tempo, int32_t contexto)
{
    if (uvria_CXGSRewardedVideos_AdOnScreen()) return false;
    if (uvria_FE_bAddVideoCredits) {
        uvria_CCredits_AddCredits(uvria_FE_iVideoReward, false, false, true);
        uvria_FE_bAddVideoCredits = false;
    }
    uvria_Depois_16 depois = UVRIA_SEGUE;
    if (contexto == UVRIA_NO_MENU_16 || UVRIA_MENU == UVRIA_NO_MENU_16) depois = uvria_processa_menu(este, tempo);
    else if (contexto == UVRIA_NA_PARTIDA_16 || UVRIA_MENU == UVRIA_NA_PARTIDA_16) depois = uvria_processa_partida(tempo);
    if (depois != UVRIA_SEGUE) return depois == UVRIA_TROCOU;
    uvria_CCredits_CheckAwardFreeCredits();
    if (uvria_CContext_s_bForcePostVIPPurchase) {
        uvria_CContext_s_bForcePostVIPPurchase = false;
        uvria_segue_com_o_vip();
    }
    uvria_som_dos_anuncios(contexto != UVRIA_NO_MENU_16 && UVRIA_MENU != UVRIA_NO_MENU_16);
    return false;
}
