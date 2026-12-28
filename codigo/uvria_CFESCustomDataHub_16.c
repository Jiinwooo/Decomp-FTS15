/* A tela principal do Modo Editar: o time escolhido, os quatro bonecos com os uniformes dele e as opções do que mudar. */
#include "uvria_CFESCustomDataHub_16.h"

UVRIA_JOGO(_ZTV17CFESCustomDataHub) extern const void *const uvria_vt_CFESCustomDataHub[];
UVRIA_JOGO(_ZN17CFESCustomDataHub16ms_pTeamSelectorE) extern uvria_CFETeamSelectGrid *uvria_CFESCustomDataHub_ms_pTeamSelector;
UVRIA_JOGO(_ZN17CFESCustomDataHub12ms_pJobQueueE) extern uvria_FilaJobs *uvria_CFESCustomDataHub_ms_pJobQueue;
UVRIA_JOGO(_ZN17CFESCustomDataHub16ms_pHome3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFESCustomDataHub_ms_pHome3DPlayer;
UVRIA_JOGO(_ZN17CFESCustomDataHub20ms_pHome3DGoalkeeperE) extern uvria_CFE3DPlayer_2 *uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper;
UVRIA_JOGO(_ZN17CFESCustomDataHub16ms_pAway3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFESCustomDataHub_ms_pAway3DPlayer;
UVRIA_JOGO(_ZN17CFESCustomDataHub20ms_pAway3DGoalkeeperE) extern uvria_CFE3DPlayer_2 *uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_tHomePlayerE) extern uvria_Ficha_16 uvria_CFESCustomDataHub_ms_tHomePlayer;
UVRIA_JOGO(_ZN17CFESCustomDataHub18ms_tHomeGoalkeeperE) extern uvria_Ficha_16 uvria_CFESCustomDataHub_ms_tHomeGoalkeeper;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_tAwayPlayerE) extern uvria_Ficha_16 uvria_CFESCustomDataHub_ms_tAwayPlayer;
UVRIA_JOGO(_ZN17CFESCustomDataHub18ms_tAwayGoalkeeperE) extern uvria_Ficha_16 uvria_CFESCustomDataHub_ms_tAwayGoalkeeper;
UVRIA_JOGO(_ZN17CFESCustomDataHub19ms_tKitTeamTexturesE) extern uvria_KitTexturas_2 uvria_CFESCustomDataHub_ms_tKitTeamTextures;
UVRIA_JOGO(_ZN17CFESCustomDataHub24ms_tAsyncTextureLoadInfoE) extern uvria_CargaDeTexturas_16 uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReInitKitsE) extern bool uvria_CFESCustomDataHub_ms_bReInitKits;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReloadKitsE) extern bool uvria_CFESCustomDataHub_ms_bReloadKits;
UVRIA_JOGO(_ZN17CFESCustomDataHub15ms_bDataIsValidE) extern bool uvria_CFESCustomDataHub_ms_bDataIsValid;
UVRIA_JOGO(_ZN17CFESCustomDataHub17ms_pRetrievedDataE) extern void *uvria_CFESCustomDataHub_ms_pRetrievedData;
UVRIA_JOGO(_ZN17CFESCustomDataHub17ms_eCurrentLeagueE) extern int32_t uvria_CFESCustomDataHub_ms_eCurrentLeague;
UVRIA_JOGO(_ZN17CFESCustomDataHub23ms_eCurrentCustomLeagueE) extern int32_t uvria_CFESCustomDataHub_ms_eCurrentCustomLeague;
UVRIA_JOGO(iEditTeamHubMenuItems) extern int32_t uvria_iEditTeamHubMenuItems[8];
UVRIA_JOGO(g_tEditingTeam) extern uvria_TimeEditado_16 uvria_g_tEditingTeam;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(g_eCustomImageType) extern int32_t uvria_g_eCustomImageType;
UVRIA_JOGO(g_bUpdateTables) extern bool uvria_g_bUpdateTables;
UVRIA_JOGO(g_bDeleteScreenStack) extern bool uvria_g_bDeleteScreenStack;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_16 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_16 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_16 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(uvria_Trava_16 *este);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Trava_16 *este);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este, uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_da_tela *uvria_CFEPanelMenu_cria(uvria_Menu_da_tela *este, uvria_CFEPanel **paineis, int32_t *textos, int32_t total, int32_t tamanho, bool flag, int32_t selecao);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN17CFETeamSelectGridC2Ev) extern uvria_CFETeamSelectGrid *uvria_CFETeamSelectGrid_cria(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid4InitEibb) extern void uvria_CFETeamSelectGrid_Init(uvria_CFETeamSelectGrid *este, int32_t time, bool selecionar, bool mostrar_ligas);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid11GetLeagueIDEv) extern int32_t uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFETeamSelectGrid *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este, uvria_CFEScroller *rolagem, uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CFEScroller12ResetOffsetsEv) extern void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este, uint32_t indice);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este, uint32_t quantos);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEib) extern void uvria_CFEScreen_Scroller_Enable_uma(uvria_CFEScreen *este, int32_t qual, bool ativo);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este, uint32_t qual, int32_t estilo, int32_t direcao, uvria_CXGSVector32x2 area, float velocidade);
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este, int32_t qual, float y);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este, uint32_t qual, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este, uint32_t qual, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(void);
UVRIA_JOGO(_Z23FETU_RenderLoadingWheelff) extern void uvria_FETU_RenderLoadingWheel(float x, float y);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool curto, bool usa_personalizado);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN16CFELoadingDialog9GetActiveEv) extern bool uvria_CFELoadingDialog_GetActive(void);
UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_Time_16 *uvria_CTeam_cria(uvria_Time_16 *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_Time_16 *uvria_CTeam_destroi(uvria_Time_16 *este);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, void *temporada, void *personalizado, uvria_Ficha_16 *jogadores);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t vaga, bool de_novo);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_Time_16 *time, uvria_OitoFichas_16 *jogadores, uvria_Ficha_16 *tecnico, int32_t id, uvria_CTeamManagement *gestao, int32_t lado, bool a, int32_t b);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TimeEditado_16 *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN9CDataBase17DefaultCustomTeamEP15TCustomTeamDatai) extern void uvria_CDataBase_DefaultCustomTeam(uvria_TimeEditado_16 *time, int32_t id);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TimeEditado_16 *time, bool recalcula, bool grava);
UVRIA_JOGO(_ZN9CDataBase19GetCustomLeagueDataEi) extern uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueData(int32_t liga);
UVRIA_JOGO(_ZN9CDataBase19DefaultCustomLeagueEP17TCustomLeagueData13ECustomLeague) extern void uvria_CDataBase_DefaultCustomLeague(uvria_TCustomLeagueData *liga, int32_t id);
UVRIA_JOGO(_ZN9CDataBase12UpdateLeagueEP17TCustomLeagueData) extern void uvria_CDataBase_UpdateLeague(uvria_TCustomLeagueData *liga);
UVRIA_JOGO(_ZN9CDataBase24ApplyClipboardCustomDataEPcRi) extern uvria_ItemParaBaixar_16 *uvria_CDataBase_ApplyClipboardCustomData(char *texto, int32_t *lidos);
UVRIA_JOGO(_ZN11CCustomData17DeleteAllCallbackEiPv) extern bool uvria_CCustomData_DeleteAllCallback(int32_t resposta, void *dado);
UVRIA_JOGO(_ZN11CCustomData17EmailDataCallbackEiPv) extern bool uvria_CCustomData_EmailDataCallback(int32_t resposta, void *dado);
UVRIA_JOGO(_ZN11CCustomData30SetupRefreshPasteDownloadArrayEP19TCustomDownloadDataii) extern void uvria_CCustomData_SetupRefreshPasteDownloadArray(uvria_ItemParaBaixar_16 *itens, int32_t total, int32_t liga);
UVRIA_JOGO(_ZN11CCustomData21RetrieveClipboardDataERbbS0_) extern void *uvria_CCustomData_RetrieveClipboardData(bool *valido, bool avisa, bool *tem_imagem);
UVRIA_JOGO(_ZN11CCustomData32GetRefreshPasteDownloadFailCountEv) extern int uvria_CCustomData_GetRefreshPasteDownloadFailCount(void);
UVRIA_JOGO(_ZN11CCustomData34ResetRefreshPasteDownloadFailCountEv) extern void uvria_CCustomData_ResetRefreshPasteDownloadFailCount(void);
UVRIA_JOGO(_Z27PU_InsertionSortTPlayerInfoP11TPlayerInfoiPFiS0_E) extern void uvria_PU_InsertionSortTPlayerInfo(uvria_OitoFichas_16 *jogadores, int32_t quantos, int (*nota)(const uvria_Ficha_16 *jogador));
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(const uvria_Ficha_16 *j);
UVRIA_JOGO(_Z23MCU_GetFavTeamAndLeagueRiS_) extern void uvria_MCU_GetFavTeamAndLeague(int32_t *time, int32_t *liga);
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern void uvria_CGfxKits_BeginBuildKit(int32_t resolucao);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_KitTexturas_2 *kit);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(uvria_Time_16 *time, uvria_KitTexturas_2 *kit, const uvria_OpcoesTextura *opcoes, int32_t resolucao, int32_t mascara, bool a);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN11CFE3DPlayerC1Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_cria(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer4InitEiiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesb) extern void uvria_CFE3DPlayer_Init(uvria_CFE3DPlayer_2 *este, int32_t time, int32_t lado, uvria_Ficha_16 *jogador, int32_t uniforme, uvria_KitTexturas_2 *kit, bool a);
UVRIA_JOGO(_ZN11CFE3DPlayer9UpdateKitEP11TPlayerInfo12EPlayerKitID) extern void uvria_CFE3DPlayer_UpdateKit(uvria_CFE3DPlayer_2 *este, uvria_Ficha_16 *jogador, int32_t uniforme);
UVRIA_JOGO(_ZN11CFE3DPlayer17UpdatePlayerAtlasEP11TPlayerInfo) extern void uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFE3DPlayer_2 *este, uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN11CFE3DPlayer15LoadKitTexturesERK18CXGSTexLoadOptions) extern void uvria_CFE3DPlayer_LoadKitTextures(uvria_CFE3DPlayer_2 *este, const uvria_OpcoesTextura *opcoes);
UVRIA_JOGO(_ZN11CFE3DPlayer16SetPlayerKitTypeE12EPlayerKitID) extern void uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFE3DPlayer_2 *este, uint32_t tipo);
UVRIA_JOGO(_ZN11CFE3DPlayer6SetPosEffff) extern void uvria_CFE3DPlayer_SetPos(uvria_CFE3DPlayer_2 *este, float x, float y, float altura, float largura);
UVRIA_JOGO(_ZN11CFE3DPlayer8SetScaleEf) extern void uvria_CFE3DPlayer_SetScale(uvria_CFE3DPlayer_2 *este, float escala);
UVRIA_JOGO(_ZN11CFE3DPlayer7GetYRotEv) extern float uvria_CFE3DPlayer_GetYRot(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer7ProcessEv) extern void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer6RenderEb) extern void uvria_CFE3DPlayer_Render(uvria_CFE3DPlayer_2 *este, bool retrato);
UVRIA_JOGO(_ZN11CFE3DPlayer13Render3DPropsEv) extern void uvria_CFE3DPlayer_Render3DProps(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este, int32_t grupo, bool final);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *este);
UVRIA_JOGO(_ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc) extern uvria_FilaJobs *uvria_CXGSJobQueue_cria(uvria_FilaJobs *este, int32_t capacidade, int32_t prioridade, int32_t a, const char *nome);
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern uvria_FilaJobs *uvria_CXGSJobQueue_destroi(uvria_FilaJobs *este);
UVRIA_JOGO(_ZN7CXGSJobD2Ev) extern uvria_JobHTTP *uvria_CXGSJob_destroi(uvria_JobHTTP *este);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *este, uint32_t qual);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *este, uint32_t qual);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Java_16 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_Java_16 *env, void *classe, void *metodo, ...);

enum { UVRIA_LETRAS_DA_OPCAO_16 = 256 };
typedef uvria_letra uvria_Opcao_da_caixa_16[UVRIA_LETRAS_DA_OPCAO_16];

void uvria_CFESCustomDataHub_SelectPlayers(void);
void uvria_CFESCustomDataHub_ReInitPlayers(void);
void uvria_CFESCustomDataHub_SetupScroller(uvria_TelaDeEdicao_16 *este);
void uvria_CFESCustomDataHub_Set3DPlayers(bool refaz);
void uvria_CFESCustomDataHub_LoadPlayerTextures(uvria_JobHTTP *tarefa, uvria_OpcoesTextura *opcoes);
bool uvria_CFESCustomDataHub_HelpTextCallback(int32_t resposta, void *dado);
bool uvria_CFESCustomDataHub_EditLeagueCallback(int32_t resposta, void *dado);
bool uvria_CFESCustomDataHub_PasteDataCallback(int32_t resposta, void *dado);
bool uvria_CFESCustomDataHub_RefreshAssetsCallback(int32_t resposta, void *dado);
bool uvria_CFESCustomDataHub_ResetDataCallback(int32_t resposta, void *dado);
bool uvria_CFESCustomDataHub_AdvancedOptionsCallback(int32_t resposta, void *dado);

/* a copa nacional de cada divisão; o que não tem copa fica com `sem_copa` */
static int32_t uvria_copa_da_liga(int32_t liga, int32_t sem_copa)
{
    switch (liga) {
    case 0: case 1: return 0x1b;
    case 2: return 0x1c;
    case 3: return 0x1d;
    case 4: return 0x1f;
    case 5: return 0x1e;
    case 6: return 0x22;
    case 7: return 0x21;
    case 8: return 0x23;
    case 9: return 0x26;
    case 10: return 0x27;
    case 11: return 0x28;
    case 12: return 0x29;
    case 13: return 0x2a;
    case 24: return 0x20;
    default: return sem_copa;
    }
}

/* deixa a liga em edição pronta e abre a tela dela */
static void uvria_edita_a_liga(void)
{
    const uvria_TCustomLeagueData *editada = uvria_CDataBase_GetCustomLeagueData(uvria_CFESCustomDataHub_ms_eCurrentCustomLeague);
    if (editada) {
        uvria_g_tEditingLeague = *editada;
    } else {
        uvria_CDataBase_DefaultCustomLeague(&uvria_g_tEditingLeague, uvria_CFESCustomDataHub_ms_eCurrentCustomLeague);
        uvria_CDataBase_UpdateLeague(&uvria_g_tEditingLeague);
    }
    uvria_g_tEditingLeague.id = uvria_CFESCustomDataHub_ms_eCurrentCustomLeague;
    uvria_xsprintf(uvria_g_tEditingLeague.nome, uvria_FESU_GetLeagueName(uvria_CFESCustomDataHub_ms_eCurrentCustomLeague, false, true));
    uvria_FE_ForwardToScreen(0x3e, true, NULL, NULL);
}

static void uvria_pega_o_time_em_edicao(void)
{
    const uvria_TimeEditado_16 *editado = uvria_CDataBase_GetCustomTeamData(uvria_g_tEditingTeam.id);
    if (editado) {
        uvria_g_tEditingTeam = *editado;
    } else {
        uvria_CDataBase_DefaultCustomTeam(&uvria_g_tEditingTeam, uvria_g_tEditingTeam.id);
        uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, true);
    }
}

static void uvria_avisa(int32_t titulo, int32_t mensagem, uvria_Resposta_caixa resposta)
{
    const uvria_letra *cabeca = uvria_FTSstring(titulo);
    const uvria_letra *corpo = uvria_FTSstring(mensagem);
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, resposta ? 1 : 0, cabeca, corpo, 0, NULL, 0, 128, false);
}

static void uvria_mostra_a_ajuda(int32_t selecao)
{
    uvria_Opcao_da_caixa_16 opcoes[2];
    uvria_xsprintf(opcoes[0], uvria_FTSstring(0x62c));
    uvria_xsprintf(opcoes[1], uvria_FTSstring(0xe6));
    const uvria_letra *titulo = uvria_FTSstring(0x935);
    const uvria_letra *mensagem = uvria_FTSstring(0x3ba);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataHub_HelpTextCallback, NULL, 2, titulo, mensagem, selecao, opcoes[0], 2, UVRIA_LETRAS_DA_OPCAO_16, false);
}

/* _ZN17CFESCustomDataHub12IsFullscreenEv @0027887c */
bool uvria_CFESCustomDataHub_IsFullscreen(void)
{
    return true;
}

/* _ZN17CFESCustomDataHubC1Ev @00275d00 */
uvria_TelaDeEdicao_16 *uvria_CFESCustomDataHub_cria(uvria_TelaDeEdicao_16 *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataHub + 2);
    uvria_CTeam_cria(&este->time);
    uvria_CTeamManagement_cria(&este->gestao);
    uvria_CFESCustomDataHub_ms_pTeamSelector = NULL;
    este->menu = NULL;
    este->trocou_o_time = false;
    return este;
}

static void uvria_apaga_o_boneco(uvria_CFE3DPlayer_2 **boneco)
{
    if (*boneco) {
        uvria_apaga(uvria_CFE3DPlayer_destroi(*boneco));
        *boneco = NULL;
    }
}

/* _ZN17CFESCustomDataHubD1Ev @00275d64 */
uvria_TelaDeEdicao_16 *uvria_CFESCustomDataHub_destroi(uvria_TelaDeEdicao_16 *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataHub + 2);
    uvria_apaga_o_boneco(&uvria_CFESCustomDataHub_ms_pHome3DPlayer);
    uvria_apaga_o_boneco(&uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper);
    uvria_apaga_o_boneco(&uvria_CFESCustomDataHub_ms_pAway3DPlayer);
    uvria_apaga_o_boneco(&uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper);
    uvria_CTeamManagement_destroi(&este->gestao);
    uvria_CTeam_destroi(&este->time);
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN17CFESCustomDataHubD0Ev @00275eb0 */
void uvria_CFESCustomDataHub_destroi_e_apaga(uvria_TelaDeEdicao_16 *este)
{
    uvria_apaga(uvria_CFESCustomDataHub_destroi(este));
}

/* _ZN17CFESCustomDataHub12InitHelpTextEv @00275ec0 */
void uvria_CFESCustomDataHub_InitHelpText(uvria_TelaDeEdicao_16 *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(0xa40), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
}

static uvria_CFE3DPlayer_2 *uvria_novo_boneco(void)
{
    return uvria_CFE3DPlayer_cria(uvria_novo(sizeof(uvria_CFE3DPlayer_2), 0, 0));
}

/* _ZN17CFESCustomDataHub4InitEPvS0_ @002762c0
*/
void uvria_CFESCustomDataHub_Init(uvria_TelaDeEdicao_16 *este, void *a, void *b)
{
    (void)a; (void)b;
    uvria_CFEPanelScreen *tela = &este->tela;
    uvria_CDataBase_Init(0, false);
    este->giros[0] = este->giros[1] = 4.7123890f;
    uvria_CGfxKits_BeginBuildKit(uvria_GFXSPEC_pSpecification->tamanho_uniforme / 2);
    if (uvria_CContext_ms_pThis->sentido == 1) {
        uvria_CFESCustomDataHub_ms_pJobQueue = uvria_CXGSJobQueue_cria(uvria_novo(sizeof(uvria_FilaJobs), 0, 0), 0, 8, 0, NULL);
        uvria_CFESCustomDataHub_ms_eCurrentCustomLeague = 0;
        uvria_CFESCustomDataHub_ms_eCurrentLeague = 0;
        uvria_CFESCustomDataHub_ms_pHome3DPlayer = uvria_novo_boneco();
        uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper = uvria_novo_boneco();
        uvria_CFESCustomDataHub_ms_pAway3DPlayer = uvria_novo_boneco();
        uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper = uvria_novo_boneco();
        uvria_CFEPanelScreen_AddPanel(tela, 3, 1, 1.0f);
        uvria_CFEPanelScreen_AddPanel(tela, 12, 1, 5.5f);
        uvria_CFEPanelScreen_AddPanel(tela, 4, 4, 1.0f);
        uvria_CFEPanelScreen_AddPanel(tela, 8, 4, 1.0f);
        int32_t time, liga;
        uvria_MCU_GetFavTeamAndLeague(&time, &liga);
        if (uvria_CFESCustomDataHub_ms_pTeamSelector) {
            uvria_CFEPanel_NullComponent(uvria_CFEPanelScreen_GetPanel(tela, 0, 0), &uvria_CFESCustomDataHub_ms_pTeamSelector->peca);
            if (uvria_CFESCustomDataHub_ms_pTeamSelector)
                uvria_CFESCustomDataHub_ms_pTeamSelector->peca.vt->destroi_e_apaga(&uvria_CFESCustomDataHub_ms_pTeamSelector->peca);
            uvria_CFESCustomDataHub_ms_pTeamSelector = NULL;
        }
        uvria_CFESCustomDataHub_ms_pTeamSelector = uvria_CFETeamSelectGrid_cria(uvria_novo(sizeof(uvria_CFETeamSelectGrid), 0, 0));
        uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(tela, 0, 0), &uvria_CFESCustomDataHub_ms_pTeamSelector->peca, 0.0f, 0.0f, 0, false, false);
        uvria_CFETeamSelectGrid_Init(uvria_CFESCustomDataHub_ms_pTeamSelector, -1, true, true);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 0, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x66f));
        uvria_g_tEditingTeam.id = time;
        painel = uvria_CFEPanelScreen_GetPanel(tela, 3, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
        uvria_CFESCustomDataHub_Set3DPlayers(false);
        uvria_PaineisDeEdicao_16 *paineis = uvria_novo_vetor(sizeof *paineis, 0, 0);
        *paineis = (uvria_PaineisDeEdicao_16){0};
        for (int32_t i = 0; i < 8; i++) paineis->itens[i] = uvria_CFEPanelScreen_GetPanel(tela, 2 + i % 2, 1 + i / 2);
        este->menu = uvria_CFEPanelMenu_cria(uvria_novo(sizeof(uvria_Menu_da_tela), 0, 0), paineis->itens, uvria_iEditTeamHubMenuItems, 8, 90, false, -1);
        uvria_CFETitle_Setup_id(tela->tela.titulo, 0x36e, -1);
    } else {
        if (uvria_CFESCustomDataHub_ms_bReloadKits) {
            uvria_CFESCustomDataHub_Set3DPlayers(true);
            uvria_CFESCustomDataHub_ms_bReloadKits = false;
        }
        int32_t time = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESCustomDataHub_ms_pTeamSelector);
        uvria_CFETeamSelectGrid_Init(uvria_CFESCustomDataHub_ms_pTeamSelector, time, true, false);
    }
    uvria_CFESCustomDataHub_ms_pRetrievedData = NULL;
    este->sem_ajuda = false;
    uvria_CFESCustomDataHub_SetupScroller(este);
}

/* _ZN17CFESCustomDataHub4ExitEv @0027703c
*/
void uvria_CFESCustomDataHub_Exit(uvria_TelaDeEdicao_16 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESCustomDataHub_ms_pJobQueue) {
        uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CFESCustomDataHub_ms_pJobQueue));
        uvria_CFESCustomDataHub_ms_pJobQueue = NULL;
    }
    if (uvria_CContext_ms_pThis->sentido == 2 || uvria_g_bDeleteScreenStack) uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESCustomDataHub_ms_tKitTeamTextures);
    uvria_CGfxKits_EndBuildKit();
    if (este->menu) {
        este->menu->vt->destroi_e_apaga(este->menu);
        este->menu = NULL;
    }
    uvria_CGfxPlayer_FreeKits();
    if (uvria_CFESCustomDataHub_ms_pRetrievedData) {
        uvria_apaga_vetor(uvria_CFESCustomDataHub_ms_pRetrievedData);
        uvria_CFESCustomDataHub_ms_pRetrievedData = NULL;
    }
    if (uvria_CFESCustomDataHub_ms_pTeamSelector) {
        uvria_CFESCustomDataHub_ms_pTeamSelector->peca.vt->destroi_e_apaga(&uvria_CFESCustomDataHub_ms_pTeamSelector->peca);
        uvria_CFESCustomDataHub_ms_pTeamSelector = NULL;
    }
}

/* _ZN17CFESCustomDataHub13SetupScrollerEv @00276918 */
void uvria_CFESCustomDataHub_SetupScroller(uvria_TelaDeEdicao_16 *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    if (!uvria_CFEScreen_Scroller_Get(tela, 0)) uvria_CFEScreen_Scroller_Init(tela, 1);
    uvria_CFEComponent *painel = &uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0)->peca;
    uvria_CFEComponent *grade = &uvria_CFESCustomDataHub_ms_pTeamSelector->peca;
    uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela, 0));
    float altura = uvria_CFEComponent_GetDrawH(grade);
    bool nao_cabe = altura > uvria_CFEComponent_GetDrawH(painel) + 1.0f;
    if (nao_cabe) {
        uvria_CFEComponent_Scroller_Process_Component(grade);
        float x = uvria_CFEComponent_GetDrawX(painel);
        float y = uvria_CFEComponent_GetDrawY(grade);
        float largura = uvria_CFEComponent_GetDrawW(painel);
        uvria_CFEScreen_Scroller_SetScrollableArea(tela, 0, x, y, largura, uvria_CFEComponent_GetDrawH(grade) - 50.0f);
        x = uvria_CFEComponent_GetDrawX(painel);
        y = uvria_CFEComponent_GetDrawY(painel) + 50.0f;
        largura = uvria_CFEComponent_GetDrawW(painel);
        uvria_CFEScreen_Scroller_SetTouchableArea(tela, 0, x, y, largura, uvria_CFEComponent_GetDrawH(painel) - 50.0f);
        uvria_CFEComponent_SetScroller(grade, uvria_CFEScreen_Scroller_Get(tela, 0), tela);
        uvria_CXGSVector32x2 area = {uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight};
        uvria_CFEScreen_Scroller_SetStyle(tela, 0, 1, 0, area, 3.0f);
        uvria_CFEScreen_Scroller_SetOffset(tela, 0, 0.0f);
    }
    uvria_CFEScreen_Scroller_Enable_uma(tela, 0, nao_cabe);
    uvria_CFEComponent_Scroller_Process_Component(grade);
}

/* _ZN17CFESCustomDataHub13SelectPlayersEv @00276c10
*/
void uvria_CFESCustomDataHub_SelectPlayers(void)
{
    uvria_Ficha_16 *casa = &uvria_CFESCustomDataHub_ms_tHomePlayer, *goleiro_casa = &uvria_CFESCustomDataHub_ms_tHomeGoalkeeper;
    uvria_Ficha_16 *fora = &uvria_CFESCustomDataHub_ms_tAwayPlayer, *goleiro_fora = &uvria_CFESCustomDataHub_ms_tAwayGoalkeeper;
    uvria_Ficha_16 jogadores[UVRIA_VAGAS_16];
    uvria_OitoFichas_16 *fichas = (uvria_OitoFichas_16 *)jogadores;
    uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(uvria_g_tEditingTeam.id);
    uvria_CDataBase_ExpandTeam(time, fichas, NULL, time->id, NULL, -1, false, 0);
    uvria_PU_InsertionSortTPlayerInfo(fichas, time->total_jogadores, uvria_PU_GetPlayerRating_ficha);
    for (int32_t i = 0; i < time->total_jogadores; i++) {
        if (jogadores[i].posicao == 0) {
            *goleiro_casa = jogadores[i];
            break;
        }
    }
    /* o capitão veste a camisa de casa; se ele é goleiro, vai o próximo da lista de funções */
    if (uvria_CDataBase_GetPlayerInfo(casa, time->papeis[0], time->id, true, NULL, -1) && casa->posicao == 0)
        uvria_CDataBase_GetPlayerInfo(casa, time->papeis[1], time->id, true, NULL, -1);
    for (int32_t i = 0; i < time->total_jogadores; i++) {
        const uvria_Ficha_16 *j = &jogadores[i];
        if (j->id != goleiro_casa->id && j->id != casa->id && j->posicao == 0) {
            *goleiro_fora = *j;
            break;
        }
    }
    for (int32_t i = 0; i < time->total_jogadores; i++) {
        const uvria_Ficha_16 *j = &jogadores[i];
        if (j->id != goleiro_casa->id && j->id != casa->id && j->id != goleiro_fora->id && j->posicao != 0) {
            *fora = *j;
            break;
        }
    }
}

/* _ZN17CFESCustomDataHub13ReInitPlayersEv @00276b20 */
void uvria_CFESCustomDataHub_ReInitPlayers(void)
{
    uvria_CFESCustomDataHub_SelectPlayers();
    uvria_CFE3DPlayer_UpdateKit(uvria_CFESCustomDataHub_ms_pHome3DPlayer, &uvria_CFESCustomDataHub_ms_tHomePlayer, UVRIA_VESTE_CASA_16);
    uvria_CFE3DPlayer_UpdateKit(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, &uvria_CFESCustomDataHub_ms_tHomeGoalkeeper, UVRIA_VESTE_GOLEIRO_CASA_16);
    uvria_CFE3DPlayer_UpdateKit(uvria_CFESCustomDataHub_ms_pAway3DPlayer, &uvria_CFESCustomDataHub_ms_tAwayPlayer, UVRIA_VESTE_FORA_16);
    uvria_CFE3DPlayer_UpdateKit(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, &uvria_CFESCustomDataHub_ms_tAwayGoalkeeper, UVRIA_VESTE_GOLEIRO_FORA_16);
    uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFESCustomDataHub_ms_pHome3DPlayer, &uvria_CFESCustomDataHub_ms_tHomePlayer);
    uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, &uvria_CFESCustomDataHub_ms_tHomeGoalkeeper);
    uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFESCustomDataHub_ms_pAway3DPlayer, &uvria_CFESCustomDataHub_ms_tAwayPlayer);
    uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, &uvria_CFESCustomDataHub_ms_tAwayGoalkeeper);
}

/* _ZN17CFESCustomDataHub12Set3DPlayersEb @00276794
*/
void uvria_CFESCustomDataHub_Set3DPlayers(bool refaz)
{
    uvria_KitTexturas_2 *kit = &uvria_CFESCustomDataHub_ms_tKitTeamTextures;
    uvria_CGfxKits_BeginBuildKit(uvria_GFXSPEC_pSpecification->tamanho_uniforme / 2);
    uvria_CFESCustomDataHub_SelectPlayers();
    uvria_CFESCustomDataHub_ms_bReInitKits = refaz;
    uvria_CFE3DPlayer_Init(uvria_CFESCustomDataHub_ms_pHome3DPlayer, uvria_g_tEditingTeam.id, 0, &uvria_CFESCustomDataHub_ms_tHomePlayer, UVRIA_VESTE_CASA_16, kit, false);
    uvria_CFE3DPlayer_Init(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, uvria_g_tEditingTeam.id, 0, &uvria_CFESCustomDataHub_ms_tHomeGoalkeeper, UVRIA_VESTE_GOLEIRO_CASA_16, kit, false);
    uvria_CFE3DPlayer_Init(uvria_CFESCustomDataHub_ms_pAway3DPlayer, uvria_g_tEditingTeam.id, 1, &uvria_CFESCustomDataHub_ms_tAwayPlayer, UVRIA_VESTE_FORA_16, kit, false);
    uvria_CFE3DPlayer_Init(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, uvria_g_tEditingTeam.id, 1, &uvria_CFESCustomDataHub_ms_tAwayGoalkeeper, UVRIA_VESTE_GOLEIRO_FORA_16, kit, false);
    uvria_OpcoesTextura *opcoes = uvria_novo(sizeof *opcoes, 0, 0);
    uvria_CXGSTexLoadOptions_cria(opcoes);
    *opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    uvria_CFESCustomDataHub_LoadPlayerTextures(NULL, opcoes);
}

/* _ZN17CFESCustomDataHub18LoadPlayerTexturesEP7CXGSJobPv @00276e68 : apaga a tarefa e as opções que recebe */
void uvria_CFESCustomDataHub_LoadPlayerTextures(uvria_JobHTTP *tarefa, uvria_OpcoesTextura *opcoes)
{
    uvria_CargaDeTexturas_16 *carga = &uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
    uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(uvria_g_tEditingTeam.id);
    uvria_XGSMutex_Lock(&carga->trava);
    uvria_CGfxPlayer_FreeKits();
    uvria_XGSMutex_Unlock(&carga->trava);
    carga->estado = UVRIA_TEXTURAS_CARREGANDO_16;
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESCustomDataHub_ms_tKitTeamTextures);
    uvria_CGfxKits_LoadKitTeamTextures(time, &uvria_CFESCustomDataHub_ms_tKitTeamTextures, opcoes, uvria_GFXSPEC_pSpecification->tamanho_uniforme / 2, 15, true);
    uvria_CFE3DPlayer_LoadKitTextures(uvria_CFESCustomDataHub_ms_pHome3DPlayer, opcoes);
    uvria_CFE3DPlayer_LoadKitTextures(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, opcoes);
    uvria_CFE3DPlayer_LoadKitTextures(uvria_CFESCustomDataHub_ms_pAway3DPlayer, opcoes);
    uvria_CFE3DPlayer_LoadKitTextures(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, opcoes);
    uvria_XGSMutex_Lock(&carga->trava);
    uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFESCustomDataHub_ms_pHome3DPlayer, UVRIA_VESTE_CASA_16);
    uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, UVRIA_VESTE_GOLEIRO_CASA_16);
    uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFESCustomDataHub_ms_pAway3DPlayer, UVRIA_VESTE_FORA_16);
    uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, UVRIA_VESTE_GOLEIRO_FORA_16);
    uvria_XGSMutex_Unlock(&carga->trava);
    if (tarefa) {
        uvria_CXGSJob_destroi(tarefa);
        uvria_apaga(tarefa);
    }
    if (opcoes) uvria_apaga(opcoes);
    carga->estado = UVRIA_TEXTURAS_CARREGADAS_16;
}

static void uvria_desenha_o_boneco(uvria_CFE3DPlayer_2 *boneco, float x, float y, float altura)
{
    uvria_CFE3DPlayer_SetPos(boneco, x, y, altura, -1.0f);
}

/* _ZN17CFESCustomDataHub8Render3DEv @00275f20
*/
void uvria_CFESCustomDataHub_Render3D(uvria_TelaDeEdicao_16 *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera();
    if (uvria_CMessageBoxHandler_GetActive() || uvria_CFELoadingDialog_GetActive()) return;
    uvria_CargaDeTexturas_16 *carga = &uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
    uvria_XGSMutex_Lock(&carga->trava);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    if (carga->estado == UVRIA_TEXTURAS_PRONTAS_16) {
        const float escala = 0.65f;
        uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 0)->peca);
        float chao = r.y + r.altura - 4.0f;
        uvria_desenha_o_boneco(uvria_CFESCustomDataHub_ms_pHome3DPlayer, r.x + 30.0f, chao, r.altura);
        uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFESCustomDataHub_ms_pHome3DPlayer, UVRIA_VESTE_CASA_16);
        uvria_CFE3DPlayer_SetScale(uvria_CFESCustomDataHub_ms_pHome3DPlayer, escala);
        uvria_CFE3DPlayer_Render(uvria_CFESCustomDataHub_ms_pHome3DPlayer, false);
        uvria_desenha_o_boneco(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, r.x + 90.0f, chao, r.altura);
        uvria_CFE3DPlayer_SetScale(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, escala);
        uvria_CFE3DPlayer_Render(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper, false);
        uvria_CFE3DPlayer_GetYRot(uvria_CFESCustomDataHub_ms_pAway3DPlayer);
        uvria_desenha_o_boneco(uvria_CFESCustomDataHub_ms_pAway3DPlayer, r.x + r.largura - 90.0f, chao, r.altura);
        uvria_CFE3DPlayer_SetScale(uvria_CFESCustomDataHub_ms_pAway3DPlayer, escala);
        uvria_CFE3DPlayer_Render(uvria_CFESCustomDataHub_ms_pAway3DPlayer, false);
        uvria_desenha_o_boneco(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, r.x + r.largura - 30.0f, chao, r.altura);
        uvria_CFE3DPlayer_SetScale(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, escala);
        uvria_CFE3DPlayer_Render(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper, false);
    }
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    if (carga->estado == UVRIA_TEXTURAS_PRONTAS_16) {
        uvria_CFE3DPlayer_Render3DProps(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper);
        uvria_CFE3DPlayer_Render3DProps(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper);
    }
    uvria_XGSMutex_Unlock(&carga->trava);
}

/* _ZN17CFESCustomDataHub6RenderEv @002787b0
*/
void uvria_CFESCustomDataHub_Render(uvria_TelaDeEdicao_16 *este)
{
    uvria_CargaDeTexturas_16 *carga = &uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
    uvria_XGSMutex_Lock(&carga->trava);
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    este->menu->vt->Render(este->menu);
    if (carga->estado == UVRIA_TEXTURAS_CARREGANDO_16) {
        uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 0)->peca);
        uvria_FETU_RenderLoadingWheel(r.x + r.largura * 0.5f, r.y + r.altura * 0.5f);
    }
    uvria_XGSMutex_Unlock(&carga->trava);
}

/* _ZN17CFESCustomDataHub16HelpTextCallbackEiPv @002761a4 : o botão de ler mais abre a página da ajuda
*/
bool uvria_CFESCustomDataHub_HelpTextCallback(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        char endereco[128];
        snprintf(endereco, sizeof endereco, "%s/customdata.html", "http://s3.ftpub.net/fts15a");
        uvria_Java_16 *java = uvria_AndroidApp_GetJNI();
        uvria_AndroidApp_FindJavaClass("MainActivity");
        void *classe = uvria_AndroidApp_FindJavaClass("URLManager");
        void *metodo = java->vt->GetStaticMethodID(java, classe, "OpenWebpage", "(Ljava/lang/String;Z)V");
        uvria__JNIEnv_CallStaticVoidMethod(java, classe, metodo, java->vt->NewStringUTF(java, endereco), true);
    }
    return false;
}

/* _ZN17CFESCustomDataHub17ResetDataCallbackEiPv @0027829c */
bool uvria_CFESCustomDataHub_ResetDataCallback(int32_t resposta, void *dado)
{
    uvria_CCustomData_DeleteAllCallback(resposta, dado);
    return false;
}

/* _ZN17CFESCustomDataHub17PasteDataCallbackEiPv @002786f0
*/
bool uvria_CFESCustomDataHub_PasteDataCallback(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        int32_t total = 0;
        uvria_ItemParaBaixar_16 *itens = uvria_CDataBase_ApplyClipboardCustomData(uvria_CFESCustomDataHub_ms_pRetrievedData, &total);
        uvria_CCustomData_SetupRefreshPasteDownloadArray(itens, total, -1);
    }
    return false;
}

/* _ZN17CFESCustomDataHub21RefreshAssetsCallbackEiPv @00278744 : baixar de novo as imagens de tudo (0) ou só da liga (1)
*/
bool uvria_CFESCustomDataHub_RefreshAssetsCallback(int32_t resposta, void *dado)
{
    (void)dado;
    uvria_g_tEditingLeague.id = uvria_CFESCustomDataHub_ms_eCurrentCustomLeague;
    if (resposta == 0 || resposta == 1)
        uvria_CCustomData_SetupRefreshPasteDownloadArray(NULL, 0, resposta == 1 ? uvria_CFESCustomDataHub_ms_eCurrentCustomLeague : UVRIA_SEM_LIGA_16);
    return false;
}

/* _ZN17CFESCustomDataHub18EditLeagueCallbackEiPv @002782ac : 0 a liga, 1 a copa, 2 e 3 os torneios do continente
*/
bool uvria_CFESCustomDataHub_EditLeagueCallback(int32_t resposta, void *dado)
{
    (void)dado;
    int32_t liga = uvria_CFESCustomDataHub_ms_eCurrentLeague;
    int32_t *escolhida = &uvria_CFESCustomDataHub_ms_eCurrentCustomLeague;
    bool europa = (liga >= 0 && liga <= 5) || liga == 7;
    if (resposta < 0) return false;
    if (resposta == 0) *escolhida = liga;
    else if (resposta == 1) *escolhida = uvria_copa_da_liga(liga, *escolhida);
    else if (resposta == 2 && europa) *escolhida = UVRIA_TACA_EUROPA_16;
    else if (resposta == 2 && ((liga >= 9 && liga <= 13) || liga == 24)) *escolhida = UVRIA_TACA_AMERICA_16;
    else if (resposta == 3 && europa) *escolhida = UVRIA_SUPERTACA_EUROPA_16;
    uvria_edita_a_liga();
    return false;
}

static void uvria_poe_a_liga(uvria_Opcao_da_caixa_16 opcao, int32_t liga)
{
    uvria_xstrcpy(opcao, uvria_FESU_GetLeagueName(liga, false, true));
}

/* _ZN17CFESCustomDataHub23AdvancedOptionsCallbackEiPv @00277ae4 : editar a liga, as placas, mandar por e-mail, colar, baixar de novo, apagar tudo
*/
bool uvria_CFESCustomDataHub_AdvancedOptionsCallback(int32_t resposta, void *dado)
{
    (void)dado;
    int32_t liga = uvria_CFESCustomDataHub_ms_eCurrentLeague;
    switch (resposta) {
    case 0: {
        if (liga >= 14 && liga <= 17) {
            uvria_CFESCustomDataHub_ms_eCurrentCustomLeague = liga;
            uvria_edita_a_liga();
            break;
        }
        uvria_Opcao_da_caixa_16 opcoes[4];
        int32_t copa = uvria_copa_da_liga(liga, UVRIA_SEM_LIGA_16), total = -1;
        if (copa != UVRIA_SEM_LIGA_16) {
            uvria_poe_a_liga(opcoes[0], liga);
            uvria_poe_a_liga(opcoes[1], copa);
            if (liga == 6 || liga == 8) {
                total = 2;
            } else if (liga >= 9 && liga <= 13) {
                uvria_poe_a_liga(opcoes[2], UVRIA_TACA_AMERICA_16);
                total = 3;
            } else {
                uvria_poe_a_liga(opcoes[2], UVRIA_TACA_EUROPA_16);
                uvria_poe_a_liga(opcoes[3], UVRIA_SUPERTACA_EUROPA_16);
                total = 4;
            }
        }
        const uvria_letra *titulo = uvria_FTSstring(0x649);
        const uvria_letra *mensagem = uvria_FTSstring(0xa66);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataHub_EditLeagueCallback, (void *)1, 2, titulo, mensagem, 0, opcoes[0], total, UVRIA_LETRAS_DA_OPCAO_16, false);
        break;
    }
    case 1:
        uvria_g_eCustomImageType = 6;
        uvria_FE_ForwardToScreen(0x42, true, NULL, NULL);
        break;
    case 2:
        uvria_avisa(0x693, 0x3af, uvria_CCustomData_EmailDataCallback);
        uvria_g_bUpdateTables = true;
        break;
    case 3: {
        bool tem_imagem;
        uvria_CFESCustomDataHub_ms_pRetrievedData = uvria_CCustomData_RetrieveClipboardData(&uvria_CFESCustomDataHub_ms_bDataIsValid, true, &tem_imagem);
        if (uvria_CFESCustomDataHub_ms_pRetrievedData) {
            uvria_avisa(0x694, 0x3b4, uvria_CFESCustomDataHub_PasteDataCallback);
            uvria_g_bUpdateTables = true;
        } else {
            uvria_avisa(0x93b, 0x9b6, NULL);
        }
        uvria_FootballAnalytics_LogEvent(0x33, false);
        break;
    }
    case 4: {
        uvria_letra opcoes[2][128];
        uvria_xsprintf(opcoes[0], uvria_FTSstring(0x623));
        const uvria_letra *formato = uvria_FTSstring(0x624);
        uvria_xsprintf(opcoes[1], formato, uvria_FESU_GetLeagueName(uvria_CFESCustomDataHub_ms_eCurrentCustomLeague, false, true));
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataHub_RefreshAssetsCallback, NULL, 2, uvria_FTSstring(0x625), NULL, 0, opcoes[0], 2, 128, false);
        break;
    }
    case 5:
        uvria_avisa(0x8bf, 0x3ae, uvria_CFESCustomDataHub_ResetDataCallback);
        uvria_g_bUpdateTables = true;
        break;
    default:
        break;
    }
    return false;
}

/* _ZN17CFESCustomDataHub7ProcessEv @0027719c

 * uvria_CFESCustomDataHub_ms_eCurrentLeague=-1,3,15 ret(uvria_CFETeamSelectGrid_GetLeagueID)=-1,-1,3,13,14,17,18 liga=-1,2,13,14,17,18 ret(uvria_CCustomData_GetRefreshPasteDownloadFailCount)=0,3 uvria_g_bUpdateTables=0,0,0,1
 * ret(uvria_FTSstring)=texto:Texto|Apagar */
void uvria_CFESCustomDataHub_Process(uvria_TelaDeEdicao_16 *este)
{
    if (!este->sem_ajuda && !uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile, 0x100)) {
        uvria_mostra_a_ajuda(1);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile, 0x100);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    uvria_CFEPanelScreen_Process(&este->tela);
    if (!uvria_CFESCustomDataHub_ms_bDataIsValid) {
        uvria_avisa(0x93b, 0x631, NULL);
        uvria_CFESCustomDataHub_ms_bDataIsValid = true;
    }
    int32_t *carga = &uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo.estado;
    if (*carga == UVRIA_TEXTURAS_PRONTAS_16) {
        uvria_CFE3DPlayer_Process(uvria_CFESCustomDataHub_ms_pHome3DPlayer);
        uvria_CFE3DPlayer_Process(uvria_CFESCustomDataHub_ms_pHome3DGoalkeeper);
        uvria_CFE3DPlayer_Process(uvria_CFESCustomDataHub_ms_pAway3DPlayer);
        uvria_CFE3DPlayer_Process(uvria_CFESCustomDataHub_ms_pAway3DGoalkeeper);
    } else if (*carga == UVRIA_TEXTURAS_CARREGADAS_16) {
        if (uvria_CFESCustomDataHub_ms_bReInitKits) uvria_CFESCustomDataHub_ReInitPlayers();
        *carga = UVRIA_TEXTURAS_PRONTAS_16;
    }
    if (uvria_g_bUpdateTables) {
        uvria_g_bUpdateTables = false;
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
        int32_t falhas = uvria_CCustomData_GetRefreshPasteDownloadFailCount();
        if (falhas) {
            uvria_letra mensagem[UVRIA_LETRAS_DA_OPCAO_16];
            uvria_xsprintf(mensagem, uvria_FTSstring(0x7a0), falhas);
            uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x93b), mensagem, 0, NULL, 0, 128, false);
            uvria_CCustomData_ResetRefreshPasteDownloadFailCount();
        }
        return;
    }
    uvria_CFETeamSelectGrid *grade = uvria_CFESCustomDataHub_ms_pTeamSelector;
    if (!uvria_CMessageBoxHandler_GetActive() && grade->peca.vt->Process(&grade->peca)) {
        uvria_CFESCustomDataHub_SetupScroller(este);
        int32_t liga = uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFESCustomDataHub_ms_pTeamSelector);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(liga < 0 ? 0x66f : 0x1e8));
    }
    int32_t time = uvria_g_tEditingTeam.id;
    if (time == uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESCustomDataHub_ms_pTeamSelector) || uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESCustomDataHub_ms_pTeamSelector) == -1) {
        /* os bonecos só mudam um quadro depois da troca */
        if (este->trocou_o_time) {
            uvria_CFESCustomDataHub_Set3DPlayers(false);
            este->trocou_o_time = false;
        }
    } else {
        uvria_g_tEditingTeam.id = uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESCustomDataHub_ms_pTeamSelector);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
        uvria_pega_o_time_em_edicao();
        este->trocou_o_time = true;
    }
    if (este->menu->vt->Process(este->menu)) {
        uvria_g_bUpdateTables = true;
        uvria_pega_o_time_em_edicao();
        int32_t opcao = este->menu->selecao;
        if (opcao == 0) {
            uvria_FE_ForwardToScreen(0x21, true, NULL, NULL);
        } else if (opcao == 1) {
            uvria_CTeamManagement_SetDefaults(&este->gestao, uvria_g_tEditingTeam.id, 0, NULL, NULL, NULL);
            uvria_CDataBase_ExpandTeam(&este->time, (uvria_OitoFichas_16 *)este->jogadores, NULL, uvria_g_tEditingTeam.id, &este->gestao, -1, false, 0);
            uvria_FE_ForwardToScreen(0x27, true, &este->time, NULL);
        } else if (opcao == 2) {
            uvria_FE_ForwardToScreen(0x3f, true, NULL, NULL);
        } else if (opcao >= 3 && opcao <= 7) {
            uvria_g_eCustomImageType = opcao - 3;
            uvria_FE_ForwardToScreen(0x42, true, NULL, NULL);
        }
    }
    int32_t *liga = &uvria_CFESCustomDataHub_ms_eCurrentLeague;
    *liga = uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFESCustomDataHub_ms_pTeamSelector);
    if (*liga == UVRIA_SEM_LIGA_16) *liga = uvria_CDataBase_GetTeamByID(uvria_g_tEditingTeam.id)->liga;
    uvria_CFETitle *titulo = este->tela.tela.titulo;
    uvria_CFETitle_Setup_texto(titulo, *liga == UVRIA_SEM_LIGA_16 ? uvria_FTSstring(0x66f) : uvria_FESU_GetLeagueName(*liga, false, true), -1);
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) {
        uvria_g_tEditingTeam.id = 0;
        uvria_FE_BackToScreen(true, false, true);
        return;
    }
    if (botao == 6) {
        uvria_mostra_a_ajuda(0);
    } else if (botao == 0) {
        static const int16_t textos[7] = {0xa74, 0x845, 0x693, 0x694, 0x625, 0x8bf, 0x66d};
        uvria_Opcao_da_caixa_16 opcoes[7];
        for (int32_t i = 0; i < 7; i++) {
            bool selecoes = i == 0 && *liga >= 14 && *liga <= 17;
            uvria_xsprintf(opcoes[i], uvria_FTSstring(selecoes ? 0xa73 : textos[i]));
        }
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataHub_AdvancedOptionsCallback, NULL, 2, uvria_FTSstring(0x696), NULL, 0, opcoes[0], 6, UVRIA_LETRAS_DA_OPCAO_16, false);
    } else {
        return;
    }
    uvria_g_bUpdateTables = true;
}
