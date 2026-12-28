/* Estatísticas da partida: destruição, revanche, processo da tela e montagem das tabelas. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CTeam.h"
#include "uvria_CFETable_14.h"

typedef struct { uvria_CFEComponent peca; uint8_t desconhecido_a4[0xb4 - 0xa4]; int32_t acionada; } uvria_MenuMatchStats_14;
UVRIA_LAYOUT32(uvria_MenuMatchStats_14, acionada, 0xb4);
typedef struct { uint16_t jogador; uint8_t minuto, tipo; } uvria_GolRodada_14;
enum { UVRIA_GOLS_POR_TIME = 30, UVRIA_TIMES_POR_RODADA = 48 };
typedef struct {                        /* TTournamentRoundInfo */
    uint8_t desconhecido_0[2];
    uint8_t total, grupos;
    uint16_t *times;                    /* 0xffff = folga */
    uint8_t *gols;
    uint8_t *marcas;                    /* 1 = classificado, 2 = eliminado */
    uint8_t *por_grupo;
    uvria_GolRodada_14 **autores;
} uvria_RodadaTorneio_14;
UVRIA_TAMANHO32(uvria_RodadaTorneio_14, 0x18);
typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[8 + UVRIA_PONTEIROS(2)];
    int32_t modo;
    uvria_CFETable_14 *resultados[12], *classificacao[12];
    float posicao_esquerda, posicao_direita;    /* 0x158 */
    int32_t total_grupos, grupo;
    bool pronto[2];                     /* 0x168: quem já pediu a revanche */
    uint8_t desconhecido_16a[2];
    uvria_MenuMatchStats_14 *menu;
    uvria_CFEComponent *seletor;
    int32_t aba;
    uvria_RodadaTorneio_14 *rodadas[12];
    bool rolagem_ativa, carga_encerrada;
    uint8_t desconhecido_1aa[2];
    int32_t torneio;
} uvria_CFESMatchStats_14;
UVRIA_LAYOUT32(uvria_CFESMatchStats_14, resultados, 0xf8);
UVRIA_LAYOUT32(uvria_CFESMatchStats_14, total_grupos, 0x160);
UVRIA_LAYOUT32(uvria_CFESMatchStats_14, menu, 0x16c);
UVRIA_LAYOUT32(uvria_CFESMatchStats_14, carga_encerrada, 0x1a9);
UVRIA_LAYOUT32(uvria_CFESMatchStats_14, torneio, 0x1ac);
typedef struct { uint8_t desconhecido_0[5]; bool pronto; } uvria_MatchStatsLink_14;
UVRIA_TAMANHO_FIXO(uvria_MatchStatsLink_14, 6);

typedef struct { void *base, *tipo; uvria_CFEScreen_vt vt; } uvria_Tabela_MatchStats_14;
UVRIA_JOGO(_ZTV14CFESMatchStats) extern const uvria_Tabela_MatchStats_14 uvria_vt_CFESMatchStats;
UVRIA_JOGO(_ZN14CFESMatchStats9s_bActiveE) extern bool uvria_CFESMatchStats_s_bActive;
UVRIA_JOGO(g_cMatchStatsLink) extern uvria_MatchStatsLink_14 uvria_g_cMatchStatsLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_MatchStatsLink_14 *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN14CFESMatchStatsD1Ev @0022d850 */
uvria_CFESMatchStats_14 *uvria_CFESMatchStats_destroi(uvria_CFESMatchStats_14 *este)
{
    este->tela.tela.vt = &uvria_vt_CFESMatchStats.vt;
    uvria_CFESMatchStats_s_bActive = false;
    uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[0]);
    uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[1]);
    este->tela.tela.vt->Exit(&este->tela.tela);
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN14CFESMatchStatsD0Ev @0022d8c4 */
void uvria_CFESMatchStats_destroi_e_apaga(uvria_CFESMatchStats_14 *este)
{
    este->tela.tela.vt = &uvria_vt_CFESMatchStats.vt;
    uvria_CFESMatchStats_s_bActive = false;
    uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[0]);
    uvria_CXSyncPacket_Clear(&uvria_g_cMatchStatsLink[1]);
    este->tela.tela.vt->Exit(&este->tela.tela);
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

typedef struct { uint32_t desconhecido_0[0x5680 / 4]; } uvria_EstatisticasLado_14;   /* 32 fichas de 0x2b4 */
typedef struct {
    uint8_t desconhecido_0[0x94 + UVRIA_PONTEIROS(35)];
    uvria_TPlayerInfo jogadores[2][32];     /* 0x94 */
    uvria_TPlayerInfo fixos[2];             /* 0x1d94 */
    uint8_t desconhecido_1e7c[0x2840 - 0x1e7c];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8a91 - 0x4a30 + UVRIA_PONTEIROS(52)];
    bool desistencia;
    uint8_t desconhecido_8a92[0x8aab - 0x8a92];
    uint8_t lados_invertidos;
    uint8_t desconhecido_8aac[4];
    int32_t rede;                           /* 0x8ab0 */
    uint8_t placar[2];
    uint8_t desconhecido_8ab6[0x8abe - 0x8ab6];
    bool em_partida;
    uint8_t desconhecido_8abf[0x91e0 - 0x8abf + UVRIA_PONTEIROS(12)];
    int32_t minuto;                         /* 0x91e0 */
} uvria_TGame_stats_14;
UVRIA_LAYOUT32(uvria_TGame_stats_14, fixos, 0x1d94);
UVRIA_LAYOUT32(uvria_TGame_stats_14, desistencia, 0x8a91);
UVRIA_LAYOUT32(uvria_TGame_stats_14, lados_invertidos, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_stats_14, rede, 0x8ab0);
UVRIA_LAYOUT32(uvria_TGame_stats_14, em_partida, 0x8abe);
UVRIA_LAYOUT32(uvria_TGame_stats_14, minuto, 0x91e0);
typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_MatchSetup_stats_14;

UVRIA_JOGO(tGame) extern uvria_TGame_stats_14 uvria_tGame;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_EstatisticasLado_14 uvria_STAT_tPlayerStats[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchSetup_stats_14 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z16SNDGAME_Shutdownb) extern void uvria_SNDGAME_Shutdown(bool);
UVRIA_JOGO(_ZN11CMatchSetup12ReMatchSetupEv) extern void uvria_CMatchSetup_ReMatchSetup(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow19GameFlowStepForwardEv) extern void uvria_CXNetworkGameFlow_GameFlowStepForward(void);
UVRIA_JOGO(_Z23GM_SetupPenaltyShootoutv) extern void uvria_GM_SetupPenaltyShootout(void);
UVRIA_JOGO(_ZN11CMatchSetup24GetPreGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t lado);
UVRIA_JOGO(_ZN15CTeamManagement9GetTeamIDEv) extern int32_t uvria_CTeamManagement_GetTeamID(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time, uvria_TPlayerInfo *jogadores, uvria_TPlayerInfo *fixo, int32_t id, uvria_CTeamManagement *tecnico, int32_t lado, bool a, int32_t b);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);

/* Mandante e visitante trocam de lugar, com as estatísticas dos jogadores. */
static void troca_lados(void)
{
    uvria_CTeam time = uvria_tGame.times[0];
    uvria_tGame.times[0] = uvria_tGame.times[1];
    uvria_tGame.times[1] = time;
    uvria_EstatisticasLado_14 estatisticas = uvria_STAT_tPlayerStats[0];
    uvria_STAT_tPlayerStats[0] = uvria_STAT_tPlayerStats[1];
    uvria_STAT_tPlayerStats[1] = estatisticas;
    uvria_CTeam_destroi(&time);
}

static void remonta_time(int32_t lado)
{
    uvria_CTeam *time = &uvria_tGame.times[lado];
    int32_t id = time->id;
    uvria_CDataBase_ExpandTeam(time, uvria_tGame.jogadores[lado], &uvria_tGame.fixos[lado], id, uvria_CMatchSetup_GetPreGameTeamManagement(lado), -1, false, 0);
}

/* _ZN14CFESMatchStats7RematchEv @00230d28
*/
void uvria_CFESMatchStats_Rematch(void)
{
    uvria_SNDGAME_Shutdown(true);
    uvria_CMatchSetup_ReMatchSetup();
    uvria_tGame.rede = 2;
    if (uvria_XNET_bAreLinked) {
        uvria_CXNetworkGameFlow_GameFlowStepForward();
    } else {
        if (uvria_CMatchSetup_ms_tInfo.modo == 10) {
            uvria_GM_SetupPenaltyShootout();
            uvria_FE_eMode = 6;
            uvria_FE_SetFlowStep(1);
        } else if (uvria_CMatchSetup_ms_tInfo.modo == 0) {
            int32_t mandante = uvria_tGame.times[0].id;
            if (mandante != uvria_CTeamManagement_GetTeamID(uvria_CMatchSetup_GetPreGameTeamManagement(0))) {
                uvria_tGame.lados_invertidos = 0;
                troca_lados();
            }
            remonta_time(0);
            remonta_time(1);
            uvria_FE_eMode = 1;
            uvria_FE_SetFlowStep(2);
        }
        uvria_FE_FlowForward();
    }
    if (uvria_tGame.lados_invertidos) {
        uvria_tGame.lados_invertidos ^= 1;
        troca_lados();
    }
}

typedef struct uvria_CMessageBox uvria_CMessageBox;
typedef bool uvria_resposta_stats_14(int32_t resposta, void *dados);
UVRIA_JOGO(_Z36SNDGAME_Commentary_ShutdownIfStoppedv) extern void uvria_SNDGAME_Commentary_ShutdownIfStopped(void);
UVRIA_JOGO(_ZN20CLeaderboardDownload15ProcessDownloadEv) extern void uvria_CLeaderboardDownload_ProcessDownload(void);
UVRIA_JOGO(_ZN8CContext31LookAtDisplayingAdvertPostMatchEv) extern void uvria_CContext_LookAtDisplayingAdvertPostMatch(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10AdOnScreenEv) extern bool uvria_CXGSRewardedVideos_AdOnScreen(void);
UVRIA_JOGO(_ZN14CFESMatchStats14ms_iRematchSelE) extern int32_t uvria_CFESMatchStats_ms_iRematchSel;
UVRIA_JOGO(_ZN10CFEEffects19StopTicketAnimationEv) extern void uvria_CFEEffects_StopTicketAnimation(void);
UVRIA_JOGO(_ZN14CFESMatchStats12ms_bGoFowardE) extern bool uvria_CFESMatchStats_ms_bGoFoward;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog13ms_bPlayVideoE) extern bool uvria_CFEPostMatchRewardDialog_ms_bPlayVideo;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bShowFullPageAdE) extern bool uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd;
UVRIA_JOGO(_ZN14CFESMatchStats11GoForwardCBEiPv) extern bool uvria_CFESMatchStats_GoForwardCB(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN14CFESMatchStats9RematchCBEiPv) extern bool uvria_CFESMatchStats_RematchCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN13CFESTeamStats22m_bHomeTeamPlayerStatsE) extern bool uvria_CFESTeamStats_m_bHomeTeamPlayerStats;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_ZN12CFEPanelMenu13OptionChangedEi) extern bool uvria_CFEPanelMenu_OptionChanged(uvria_CFEComponent *este, int32_t opcao);
UVRIA_JOGO(_ZN14CFESMatchStats11SetupPanelsEv) extern void uvria_CFESMatchStats_SetupPanels(uvria_CFESMatchStats_14 *este);
UVRIA_JOGO(_ZN14CFESMatchStats19SetActiveComponentsEbb) extern void uvria_CFESMatchStats_SetActiveComponents(uvria_CFESMatchStats_14 *este, bool a, bool b);
UVRIA_JOGO(_ZN14CFESMatchStats13SetupScrollerEv) extern void uvria_CFESMatchStats_SetupScroller(uvria_CFESMatchStats_14 *este);
UVRIA_JOGO(_ZN15CMatchStatsLink6UpdateEv) extern void uvria_CMatchStatsLink_Update(void);
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN13CXNetworkGame21FinishMessageReceivedEv) extern bool uvria_CXNetworkGame_FinishMessageReceived(void);
UVRIA_JOGO(_ZN13CXNetworkGame16GameTimeOutCheckEi) extern bool uvria_CXNetworkGame_GameTimeOutCheck(int32_t tempo);
UVRIA_JOGO(_ZN13CXNetworkGame8GameKillEv) extern void uvria_CXNetworkGame_GameKill(void);
UVRIA_JOGO(_ZN13CXNetworkGame21GameSetWaitingMessageEb) extern void uvria_CXNetworkGame_GameSetWaitingMessage(bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_ZN14CLoadingScreen8ShutdownEb) extern void uvria_CLoadingScreen_Shutdown(bool);
UVRIA_JOGO(FE_bPlayedGame) extern bool uvria_FE_bPlayedGame;
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_ZN14CFESMatchStats20m_bShownRewardDialogE) extern bool uvria_CFESMatchStats_m_bShownRewardDialog;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bAwardCreditsXPE) extern bool uvria_CFEPostMatchRewardDialog_dar;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_bAllowAdvertsE) extern bool uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog4InitEP11CMessageBox) extern void uvria_CFEPostMatchRewardDialog_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog8ShutdownEv) extern void uvria_CFEPostMatchRewardDialog_Shutdown(void);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog6RenderEPv) extern void uvria_CFEPostMatchRewardDialog_Render(void *dados);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog7ProcessEv) extern int32_t uvria_CFEPostMatchRewardDialog_Process(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_resposta_stats_14 *resposta, void *dados, void (*abre)(uvria_CMessageBox *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool modal);
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t tipo, int32_t zona);
UVRIA_JOGO(_Z16SYS_RandomMinMaxii) extern int32_t uvria_SYS_RandomMinMax(int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
UVRIA_JOGO(_ZN8CContext30AttemptToDisplayInterstitialAdEv) extern void uvria_CContext_AttemptToDisplayInterstitialAd(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_ZN14CFESMatchStats11ms_bRematchE) extern bool uvria_CFESMatchStats_ms_bRematch;

static void processa_menu(uvria_CFESMatchStats_14 *este)
{
    if (!este->menu->peca.vt->Process(&este->menu->peca)) return;
    int32_t acionada = este->menu->acionada;
    if (acionada == 1 || acionada == 2) {
        uvria_CFESTeamStats_m_bHomeTeamPlayerStats = acionada == 1;
        uvria_FE_ForwardToScreen(17, true, NULL, NULL);
    } else if (este->aba != acionada) {
        este->aba = acionada;
        uvria_CFESMatchStats_SetupPanels(este);
        uvria_CFESMatchStats_SetActiveComponents(este, true, false);
        if (este->aba == 3) uvria_CFESMatchStats_SetupScroller(este);
    }
}

static void processa_seletor(uvria_CFESMatchStats_14 *este)
{
    if (!este->seletor || este->aba != 3) return;
    este->seletor->vt->Process(este->seletor);
    if (uvria_CFEPanelMenu_OptionChanged(este->seletor, -1)) {
        uvria_CFESMatchStats_SetActiveComponents(este, false, false);
        uvria_CFESMatchStats_SetupScroller(este);
    }
}

/* Diz se a tela continua: na pausa de rede, a perda da ligação volta para a tela anterior. */
static bool processa_rede(uvria_CFESMatchStats_14 *este)
{
    if (!uvria_XNET_bAreLinked) return true;
    if (uvria_tGame.rede != 0) {
        uvria_CMatchStatsLink_Update();
        este->pronto[0] = uvria_g_cMatchStatsLink[0].pronto;
        este->pronto[1] = uvria_g_cMatchStatsLink[1].pronto;
    } else if (!uvria_IGM_MPPauseUpdateLink()) {
        uvria_FE_BackToScreen(true, false, true);
        return false;
    }
    if (uvria_CXNetworkGame_FinishMessageReceived() || uvria_CXNetworkGame_GameTimeOutCheck(3000)) {
        uvria_g_cMatchStatsLink[0].pronto = false;
        este->pronto[0] = false;
        uvria_g_cMatchStatsLink[1].pronto = false;
        este->pronto[1] = false;
        uvria_CXNetworkGame_GameKill();
        uvria_FE_SetFlowStep(1);
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 10, false);
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, true);
    }
    return true;
}

static void processa_se_visivel(uvria_CFETable_14 *peca)
{
    if (peca && peca->visivel) peca->vt->Process(peca);
}

static bool mostra_recompensa(void)
{
    return uvria_FE_bPlayedGame && uvria_CCredits_ms_bDuringMatchCredits && !uvria_tGame.desistencia;
}

static void abre_recompensa(uvria_resposta_stats_14 *resposta, bool anuncios, bool modal)
{
    uvria_CFEPostMatchRewardDialog_dar = !uvria_CFESMatchStats_m_bShownRewardDialog;
    uvria_CFEPostMatchRewardDialog_ms_bAllowAdverts = anuncios;
    uvria_CFESMatchStats_m_bShownRewardDialog = true;
    uvria_CMessageBoxHandler_NewCustomMessageBox(resposta, NULL, uvria_CFEPostMatchRewardDialog_Init, uvria_CFEPostMatchRewardDialog_Shutdown,
        uvria_CFEPostMatchRewardDialog_Render, uvria_CFEPostMatchRewardDialog_Process, NULL, 1, modal);
}

static void mostra_anuncio(void)
{
    if (!uvria_FE_bPlayedGame) return;
    if (!uvria_CFEPostMatchRewardDialog_ms_bPlayVideo && !uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd) return;
    bool video = uvria_CFEPostMatchRewardDialog_ms_bPlayVideo && uvria_CConfig_GetShowAdvert(0, 4);
    if (uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd) {
        bool pagina = uvria_CConfig_GetShowAdvert(1, 4);
        if (video && pagina) video = uvria_SYS_RandomMinMax(0, 99) > 49;
    }
    if (video) uvria_CContext_DisplayVideoAd(true, 2);
    else uvria_CContext_AttemptToDisplayInterstitialAd();
    uvria_CFEPostMatchRewardDialog_ms_bPlayVideo = false;
    uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd = false;
}

/* Devolve falso quando a tela foi abandonada. */
static bool processa_ajuda(uvria_CFESMatchStats_14 *este, int32_t lado)
{
    float x, y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) {
        uvria_FE_BackToScreen(true, false, true);
        return false;
    }
    if (botao == 10) {
        if (uvria_XNET_bAreLinked) {
            uvria_g_cMatchStatsLink[lado].pronto = true;
            uvria_CXNetworkGame_GameSetWaitingMessage(true);
            uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 10, false);
            uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, false);
        } else {
            este->pronto[lado] = true;
        }
    } else if (botao == 0) {
        if (!este->carga_encerrada && uvria_CFESMatchStats_ms_eMode == 3) {
            uvria_CLoadingScreen_Shutdown(false);
            este->carga_encerrada = true;
        }
        if (mostra_recompensa()) {
            abre_recompensa(uvria_CFESMatchStats_GoForwardCB, true, false);
        } else {
            uvria_CFESMatchStats_GoForwardCB(0, NULL);
            uvria_tGame.desistencia = false;
            mostra_anuncio();
        }
    }
    return true;
}

static void pede_revanche(void)
{
    if (mostra_recompensa()) {
        uvria_CFESMatchStats_ms_iRematchSel = -1;
        abre_recompensa(uvria_CFESMatchStats_RematchCB, false, true);
    } else {
        uvria_CFESMatchStats_ms_iRematchSel = 0;
        uvria_SNDFE_PlaySFX(36, 1.0f);
        uvria_CFESMatchStats_ms_bRematch = true;
    }
}

/* _ZN14CFESMatchStats7ProcessEv @002310b4 : o segundo argumento de GoForwardCB é lixo, a chamada não o usa.

 *        uvria_XNET_iLinkNumber=0,1 uvria_tGame.rede=0,1,2 ret(uvria_CXNetworkGame_FinishMessageReceived)=0,0,1 ret(uvria_CFEHelpTextManager_Process)=0,0,0,1,10,-1
 *        uvria_CFESMatchStats_ms_eMode=0,3 ret(uvria_SYS_RandomMinMax)=0,49,50,99 ignora=uvria_CFESMatchStats_GoForwardCB.dados */
void uvria_CFESMatchStats_Process(uvria_CFESMatchStats_14 *este)
{
    if (!uvria_tGame.em_partida) uvria_SNDGAME_Commentary_ShutdownIfStopped();
    uvria_CLeaderboardDownload_ProcessDownload();
    uvria_CContext_LookAtDisplayingAdvertPostMatch();
    if (!uvria_CXGSRewardedVideos_AdOnScreen() && uvria_CFESMatchStats_ms_iRematchSel != -1) {
        uvria_CFEEffects_StopTicketAnimation();
        uvria_CFESMatchStats_Rematch();
        uvria_CFESMatchStats_ms_iRematchSel = -1;
        return;
    }
    if (uvria_CFESMatchStats_ms_bGoFoward) {
        uvria_CFEPostMatchRewardDialog_ms_bPlayVideo = false;
        uvria_CFEPostMatchRewardDialog_ms_bShowFullPageAd = false;
        uvria_CFESMatchStats_GoForwardCB(0, NULL);
        return;
    }
    processa_menu(este);
    processa_seletor(este);
    if (!processa_rede(este)) return;
    for (int32_t i = 0; i < este->total_grupos; ++i) {
        processa_se_visivel(este->resultados[i]);
        processa_se_visivel(este->classificacao[i]);
    }
    int32_t lado = uvria_XNET_bAreLinked ? uvria_XNET_iLinkNumber : 0;
    if (!este->pronto[lado] && !processa_ajuda(este, lado)) return;
    if (este->pronto[0] || uvria_XNET_bAreLinked) {
        if (uvria_XNET_bAreLinked && !(este->pronto[0] && este->pronto[1])) return;
        pede_revanche();
    }
}

typedef struct uvria_CTournament uvria_CTournament;
typedef struct {                        /* TLeagueTableEntry */
    uint16_t time;
    uint8_t desconhecido_2[4];
    uint16_t gols_pro, gols_contra;
    uint8_t desconhecido_a[2];
    int32_t movimento;                  /* 1 = subiu, 2 = caiu */
} uvria_LinhaLiga_14;
UVRIA_TAMANHO_FIXO(uvria_LinhaLiga_14, 16);
typedef struct {                        /* CLeagueTable */
    uint8_t total, grupos;
    uint8_t desconhecido_2[2];
    uvria_LinhaLiga_14 *linhas;
    uint8_t *por_grupo;
    uint8_t regra;
    uint8_t desconhecido_d[3];
} uvria_TabelaLiga_14;
UVRIA_TAMANHO32(uvria_TabelaLiga_14, 16);
typedef struct { uvria_RodadaTorneio_14 *rodada; uvria_TabelaLiga_14 *tabela; } uvria_PlacaresAoVivo_14;
typedef struct {                        /* quantos sobem, caem... e jogam a repescagem */
    uint8_t acesso, queda, repescagem, desconhecido_3, limite_b, desconhecido_5, limite_a, repescagem_a;
} uvria_RegrasTorneio_14;
typedef struct { uint8_t desconhecido_0[0x8be4 + UVRIA_PONTEIROS(6)]; int32_t idioma; } uvria_Perfil_stats_14;

UVRIA_JOGO(STAT_tScores) extern uvria_PlacaresAoVivo_14 uvria_gols_stat;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_stats_14 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN12CLeagueTableC2Ev) extern void uvria_CLeagueTable_cria(uvria_TabelaLiga_14 *este);
UVRIA_JOGO(_ZN12CLeagueTableD2Ev) extern void uvria_CLeagueTable_destroi(uvria_TabelaLiga_14 *este);
UVRIA_JOGO(_ZN12CLeagueTable6UpdateEP20TTournamentRoundInfo) extern void uvria_CLeagueTable_Update(uvria_TabelaLiga_14 *este, uvria_RodadaTorneio_14 *rodada);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentEi) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_turno(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_TabelaLiga_14 *uvria_CTournament_GetLeagueTable(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasTorneio_14 *uvria_CTournament_GetRules(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_TabelaLiga_14 *este, int32_t grupo);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_LinhaLiga_14 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_TabelaLiga_14 *este, int32_t indice);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int32_t uvria_TLeagueTableEntry_GetNumPoints(const uvria_LinhaLiga_14 *linha);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_14 *uvria_CFETable_cria(uvria_CFETable_14 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_14 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_14 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_14 *este, int32_t coluna, int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool maiusculas, int32_t opcoes);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_14 *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_CFETable_14 *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, int32_t tipo, const char *imagem, int32_t time, float largura, float altura, int32_t cor);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_CFETable_14 *este, int32_t coluna, int32_t linha, int32_t marca);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);

enum { UVRIA_TEXTO_STATS = 256 };


UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);/* Guarda os gols da rodada enquanto a tela mostra a classificação ao vivo. */
static void copia_tabela(uvria_TabelaLiga_14 *copia, const uvria_TabelaLiga_14 *tabela)
{
    copia->total = tabela->total;
    copia->grupos = tabela->grupos;
    copia->linhas = uvria_novo_vetor((uint32_t)(tabela->total * sizeof *copia->linhas), 0, 0);
    for (int32_t i = 0; i < tabela->total; ++i) copia->linhas[i] = tabela->linhas[i];
    copia->por_grupo = uvria_novo_vetor(tabela->grupos, 0, 0);
    for (int32_t i = 0; i < tabela->grupos; ++i) copia->por_grupo[i] = tabela->por_grupo[i];
    copia->regra = tabela->regra;
}

static void devolve_tabela(uvria_TabelaLiga_14 *tabela, const uvria_TabelaLiga_14 *copia)
{
    tabela->total = copia->total;
    tabela->grupos = copia->grupos;
    for (int32_t i = 0; i < tabela->total; ++i) tabela->linhas[i] = copia->linhas[i];
    for (int32_t i = 0; i < tabela->grupos; ++i) tabela->por_grupo[i] = copia->por_grupo[i];
    tabela->regra = copia->regra;
}

/* Nos jogos dos outros, só contam os gols que já aconteceram neste minuto. */
static void poe_gols_ao_vivo(uvria_RodadaTorneio_14 *rodada, uint8_t *salvos)
{
    for (int32_t i = 0; i < rodada->total && i < UVRIA_TIMES_POR_RODADA; ++i) {
        uint16_t time = rodada->times[i];
        salvos[i] = rodada->gols[i];
        if (time == uvria_tGame.times[0].id || time == uvria_tGame.times[1].id) {
            rodada->gols[i] = uvria_tGame.placar[time != uvria_tGame.times[0].id];
            continue;
        }
        rodada->gols[i] = 0;
        for (int32_t gol = 0; gol < salvos[i]; ++gol)
            if (uvria_tGame.minuto >= uvria_gols_stat.rodada->autores[i][gol].minuto) ++rodada->gols[i];
    }
}

static void rotulo(uvria_CFETable_14 *tabela, int32_t coluna, int32_t linha, const uvria_letra *texto)
{
    uvria_CFETable_SetCellLabel(tabela, coluna, linha, texto, false, 0);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void rotulo_numero(uvria_CFETable_14 *tabela, int32_t coluna, int32_t linha, int32_t numero)
{
    uvria_letra texto[UVRIA_TEXTO_STATS];
    uvria_xsnprintf(texto, UVRIA_TEXTO_STATS, u"%i", numero);
    rotulo(tabela, coluna, linha, texto);
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
static float altura_da_celula(uvria_CFETable_14 *tabela, int32_t coluna, int32_t linha)
{
    return uvria_CFEComponent_GetDrawH(tabela->celulas[uvria_CFETable_GetCellIndex(tabela, coluna, linha)]);
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_CFETable_14 *cria_classificacao(int32_t linhas, bool com_movimento)
{
    uvria_CFETable_14 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), linhas, com_movimento ? 6 : 5, 2, 2, NULL);
    return t;
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static void formata_classificacao(uvria_CFETable_14 *t)
{
    uvria_CFETable_SetColWidth(t, -2, 20.0f);
    uvria_CFETable_SetColWidth(t, 0, 16.0f);
    uvria_CFETable_SetColWidth(t, 1, 16.0f);
    uvria_CFETable_SetColWidth(t, 2, 28.0f);
    uvria_CFETable_SetRowHeight(t, -2, 16.0f);
    uvria_CFETable_SetColTextAlign(t, 2, 0);
    uvria_CFETable_SetColTextAlign(t, 1, 1);
    uvria_CFETable_SetColTextAlign(t, 4, 2);
    rotulo(t, 0, -1, uvria_FTSstring(0xb2));
    if (uvria_MP_cMyProfile.idioma != 2) rotulo(t, 2, -1, uvria_FTSstring(0xb1));
    rotulo(t, 3, -1, uvria_FTSstring(0x856));
    rotulo(t, 4, -1, uvria_FTSstring(0xb8));
}


UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);/* Rola a tabela até a linha do time do jogador. */
static void mostra_linha_do_usuario(uvria_CFESMatchStats_14 *este, uvria_CFETable_14 *t, int32_t grupo, int32_t linha)
{
    if (t->linhas >= 2) uvria_CFETable_SetSelection(t, 4, linha);
    float celula = altura_da_celula(t, 0, 0);
    float painel = uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0));
    float excesso = (float)(linha + 1) * celula + 5.0f - (painel - celula);
    if (excesso > 0.0f) este->posicao_direita = -excesso;
    este->grupo = grupo;
}

UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
static void preenche_linha(uvria_CFESMatchStats_14 *este, uvria_TabelaLiga_14 *tabela, int32_t grupo, int32_t linha, int32_t rodada)
{
    uvria_CFETable_14 *t = este->classificacao[grupo];
    uvria_LinhaLiga_14 *e = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, 0) * grupo + linha);
    rotulo_numero(t, 0, linha, linha + 1);
    rotulo(t, 2, linha, uvria_CDataBase_GetTeamName(e->time, 0, true, -1));
    rotulo_numero(t, 3, linha, e->gols_pro - e->gols_contra);
    if (e->time == uvria_CSeason_GetUserTeamID()) mostra_linha_do_usuario(este, t, grupo, linha);
    uvria_CFETable_SetCellImageOverride(t, 1, linha, 0, NULL, e->time, -1.0f, -1.0f, -1);
    rotulo_numero(t, 4, linha, uvria_TLeagueTableEntry_GetNumPoints(e));
    if (rodada > 1) {
        const char *seta = e->movimento == 1 ? "fe_table_up.png" : e->movimento == 2 ? "fe_table_down.png" : "fe_table_middle.png";
        uvria_CFETable_SetCellImageOverride(t, 5, linha, 0, seta, -1, -1.0f, -1.0f, -1);
    }
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void posiciona_classificacao(uvria_CFESMatchStats_14 *este, int32_t grupo)
{
    uvria_CFETable_14 *t = este->classificacao[grupo];
    float largura = uvria_CContext_s_fViewportWidth;
    float x = (float)grupo * largura + (largura - 104.0f - 44.0f);
    float y;
    if (t->linhas >= 5) y = uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)este->resultados[grupo]);
    else {
        float tela = uvria_CContext_s_fViewportHeight;
        y = tela * 0.5f - uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)t) * 0.5f;
    }
    t->vt->SetPosition(t, x, y, 0);
    t->interativa = false;
}

static void marca_linha(uvria_CFETable_14 *t, int32_t linha, int32_t marca)
{
    uvria_CFETable_SetCellFlag(t, -2, linha, marca);
}

/* Riscos de acesso, queda e repescagem do modo carreira. */
static void marca_zonas(uvria_CFETable_14 *t, int32_t torneio, const uvria_RegrasTorneio_14 *r)
{
    if (uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament_turno(torneio)) == 24) {
        marca_linha(t, 3, 0x20);
        marca_linha(t, 5, 0x40);
        return;
    }
    if (r->acesso) marca_linha(t, r->acesso, 0x20);
    if (r->limite_a) marca_linha(t, r->limite_a, 0x20);
    if (r->limite_b) marca_linha(t, r->limite_b, 0x20);
    if (r->repescagem) marca_linha(t, r->acesso + r->repescagem, 0x40);
    if (r->repescagem_a) marca_linha(t, r->limite_a + r->repescagem_a, 0x40);
    if (r->queda) marca_linha(t, t->linhas - r->queda, 0x80);
}

UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(uvria_CTournament *torneio,int32_t time);
static int32_t grupo_do_usuario(uvria_CTournament *torneio, int32_t numero)
{
    if (!uvria_CTournament_IsTeamInTournament(torneio, uvria_CSeason_GetUserTeamID())) return 0;
    torneio = uvria_CSeason_GetSpecificTournament_turno(numero);
    return uvria_CTournament_GetTeamGroup(torneio, uvria_CSeason_GetUserTeamID());
}

UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
/* _ZN14CFESMatchStats24SetupAndFillLeagueTablesEbi @0022fe84 : os dois argumentos não são usados.
 * guarda: a original copia os gols para 48 bytes sem conferir o total da rodada.

 *        uvria_gols_stat.tabela.total=0..6 uvria_gols_stat.tabela.grupos=0..3 uvria_tGame.minuto=0..90 uvria_gols_stat.rodada.times=5,6,7 uvria_tGame.times.id=5,6
 *        ret(uvria_CFETable_GetCellIndex)=0 ret(uvria_CTournament_GetLeagueTable)=! ret(uvria_CTournament_GetRules)=! ret(uvria_CTournament_GetCurRound)=0..3 ret(uvria_CTournament_GetID)=24,3
 *        novo=uvria_LinhaLiga_14|uvria_CFETable_14,uint8_t|uvria_CFETable_14,uvria_CFETable_14 uvria_MP_cMyProfile.idioma=0,2 ret(uvria_CSeason_GetUserTeamID)=5,6 ret(uvria_CLeagueTable_GetLeagueTableEntryByIndex.time)=5,6
 *        ret(uvria_CLeagueTable_GetLeagueTableEntryByIndex.movimento)=0,1,2 ret(uvria_CTournament_GetRules.acesso)=0..3 ret(uvria_CTournament_GetRules.queda)=0..3
 *        ret(uvria_CTournament_GetRules.repescagem)=0..3 ret(uvria_CTournament_GetRules.limite_a)=0..3 ret(uvria_CTournament_GetRules.limite_b)=0..3 ret(uvria_CTournament_GetRules.repescagem_a)=0..3 */
void uvria_CFESMatchStats_SetupAndFillLeagueTables(uvria_CFESMatchStats_14 *este, bool a, int32_t b)
{
    (void)a; (void)b;
    uvria_TabelaLiga_14 copia, *tabela;
    uvria_RodadaTorneio_14 *rodada = NULL;
    uint8_t gols[UVRIA_TIMES_POR_RODADA];
    este->posicao_direita = 0.0f;
    uvria_CLeagueTable_cria(&copia);
    if (uvria_tGame.em_partida) tabela = uvria_gols_stat.tabela;
    else tabela = uvria_CTournament_GetLeagueTable(uvria_CSeason_GetSpecificTournament_turno(este->torneio));
    const uvria_RegrasTorneio_14 *regras = uvria_CTournament_GetRules(uvria_CSeason_GetSpecificTournament_turno(este->torneio));
    int32_t numero = uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament_turno(este->torneio));
    if (uvria_tGame.em_partida) {
        rodada = uvria_gols_stat.rodada;
        copia_tabela(&copia, tabela);
        poe_gols_ao_vivo(rodada, gols);
        uvria_CLeagueTable_Update(tabela, rodada);
    }
    este->grupo = grupo_do_usuario(uvria_CSeason_GetSpecificTournament_turno(este->torneio), este->torneio);
    for (int32_t g = 0; g < este->total_grupos; ++g) {
        uvria_CFETable_14 *t = cria_classificacao(uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, g), numero > 1);
        este->classificacao[g] = t;
        formata_classificacao(t);
        uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, g);
        int32_t linhas = t->linhas;
        for (int32_t l = 0; l < linhas; ++l) preenche_linha(este, tabela, g, l, numero);
        posiciona_classificacao(este, g);
        if (uvria_CSeason_GetIsManagerMode()) marca_zonas(t, este->torneio, regras);
    }
    if (uvria_tGame.em_partida) {
        devolve_tabela(tabela, &copia);
        for (int32_t i = 0; i < rodada->total && i < UVRIA_TIMES_POR_RODADA; ++i) rodada->gols[i] = gols[i];
    }
    uvria_CLeagueTable_destroi(&copia);
}

typedef struct { int32_t minuto; uint8_t tipo; } uvria_TempoDoGol_14;
typedef struct { int32_t tipo, perna, desconhecido_8, desconhecido_c; } uvria_Turno_stats_14;
UVRIA_JOGO(_Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime) extern void uvria_STAT_GetGoalTimes(int32_t lado, uvria_TPlayerInfo *jogador, int32_t *quantidade, uvria_TempoDoGol_14 *gols);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_RodadaTorneio_14 *uvria_CTournament_GetPrevRoundInfo(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament20GetPrevPrevRoundInfoEv) extern uvria_RodadaTorneio_14 *uvria_CTournament_GetPrevPrevRoundInfo(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_Turno_stats_14 *info, int32_t turno);
UVRIA_JOGO(_ZN20TTournamentRoundInfoC2Ehhb) extern uvria_RodadaTorneio_14 *uvria_TTournamentRoundInfo_cria(uvria_RodadaTorneio_14 *este, uint8_t times, uint8_t grupos, bool detalhes);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable_14 *este, int32_t linha, uvria_RodadaTorneio_14 *dados, int32_t tipo);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t torneio, bool curto);

enum { UVRIA_SEM_TIME = 0xffff, UVRIA_GOLS_DO_JOGADOR = 64 };
typedef struct {                        /* a rodada como estava, para devolver depois de montar a tela */
    uint8_t gols[UVRIA_TIMES_POR_RODADA];
    uvria_GolRodada_14 autores[UVRIA_TIMES_POR_RODADA][UVRIA_GOLS_POR_TIME];
} uvria_RodadaSalva_14;

/* No jogo do usuário, os gols vêm das estatísticas da partida em andamento. */
static void poe_autores_da_partida(uvria_RodadaTorneio_14 *rodada, int32_t indice, int32_t lado)
{
    uvria_CTeam *time = &uvria_tGame.times[lado];
    rodada->gols[indice] = 0;
    for (int32_t j = 0; j < time->total_jogadores; ++j) {
        uvria_TempoDoGol_14 tempos[UVRIA_GOLS_DO_JOGADOR];
        memset(tempos, 0, sizeof tempos);
        uvria_TPlayerInfo *jogador = &time->jogadores[j];
        int32_t quantidade = 0;
        uvria_STAT_GetGoalTimes(lado, jogador, &quantidade, tempos);
        for (int32_t k = 0; k < quantidade; ++k) {
            uvria_GolRodada_14 *gol = &rodada->autores[indice][rodada->gols[indice]];
            gol->jogador = jogador->id;
            gol->minuto = (uint8_t)tempos[k].minuto;
            gol->tipo = tempos[k].tipo;
            ++rodada->gols[indice];
        }
    }
}

static void poe_rodada_ao_vivo(uvria_RodadaTorneio_14 *rodada, uvria_RodadaSalva_14 *salva)
{
    for (int32_t i = 0; i < rodada->total && i < UVRIA_TIMES_POR_RODADA; ++i) {
        salva->gols[i] = rodada->gols[i];
        memcpy(salva->autores[i], rodada->autores[i], sizeof salva->autores[i]);
        uint16_t time = rodada->times[i];
        if (time == uvria_tGame.times[0].id || time == uvria_tGame.times[1].id) {
            poe_autores_da_partida(rodada, i, time != uvria_tGame.times[0].id);
            continue;
        }
        rodada->gols[i] = 0;
        for (int32_t gol = 0; gol < salva->gols[i]; ++gol) {
            if (uvria_tGame.minuto < uvria_gols_stat.rodada->autores[i][gol].minuto) continue;
            rodada->autores[i][rodada->gols[i]] = salva->autores[i][gol];
            ++rodada->gols[i];
        }
    }
}

static void devolve_rodada(uvria_RodadaTorneio_14 *rodada, const uvria_RodadaSalva_14 *salva)
{
    for (int32_t i = 0; i < rodada->total && i < UVRIA_TIMES_POR_RODADA; ++i) {
        rodada->gols[i] = salva->gols[i];
        for (int32_t gol = 0; gol < UVRIA_GOLS_POR_TIME; ++gol) rodada->autores[i][gol] = salva->autores[i][gol];
    }
}

static void formata_colunas(uvria_CFETable_14 *t, float nome, float soma)
{
    const float larguras[9] = { nome, 20.0f, soma, 20.0f, 20.0f, 20.0f, soma, 20.0f, nome };
    for (int32_t i = 0; i < 9; ++i) uvria_CFETable_SetColWidth(t, i, larguras[i]);
}

static void alinha_colunas(uvria_CFETable_14 *t)
{
    const int32_t alinhamentos[9] = { 1, 0, 1, 1, 2, 0, 0, 1, 0 };
    for (int32_t i = 0; i < 9; ++i) uvria_CFETable_SetColTextAlign(t, i, alinhamentos[i]);
}

/* Linhas pares: o placar. Linhas ímpares: quem fez os gols, lido da cópia da rodada deste grupo. */
static void prepara_linhas(uvria_CFETable_14 *t, int32_t linhas, const uvria_RodadaTorneio_14 *rodada, int32_t inicio, uvria_RodadaTorneio_14 *copia)
{
    for (int32_t l = 0; l < linhas; ++l) {
        if (!(l & 1)) {
            uvria_CFETable_SetRowHeight(t, l, 16.0f);
            rotulo(t, 4, l, u"-");
            continue;
        }
        uvria_CFETable_SetRowHeight(t, l, 64.0f);
        int32_t resto = (uint8_t)(rodada->total - inicio);
        for (int32_t k = 0; k < resto; ++k) {
            copia->times[k] = rodada->times[inicio + k];
            copia->gols[k] = rodada->gols[inicio + k];
            for (int32_t gol = 0; gol < UVRIA_GOLS_POR_TIME; ++gol) copia->autores[k][gol] = rodada->autores[inicio + k][gol];
        }
        uvria_CFETable_SetCustomRowRenderData(t, l, copia, 4);
    }
}

static void poe_titulo(uvria_CFESMatchStats_14 *este, uvria_CFETable_14 *t, int32_t grupo)
{
    int32_t id = uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament_turno(este->torneio));
    const uvria_letra *titulo;
    if (este->total_grupos < 2) titulo = uvria_FESU_GetTournamentName_id(id, false);
    else titulo = uvria_FTSstring(grupo + (id == 24 ? 0x799 : 0xda));
    rotulo(t, 4, -1, titulo);
}

static const uvria_letra *nome_do_time(int32_t time)
{
    return uvria_CDataBase_GetTeamName(time, 2, true, -1);
}

static void copia_texto(uvria_letra *destino, const uvria_letra *texto)
{
    uvria_xsprintf_c(destino, "%s", texto);
}

/* Nome do time, com o aviso de classificado ou eliminado do lado de fora do placar. */
static void escreve_time(uvria_letra *texto, const uvria_RodadaTorneio_14 *rodada, int32_t indice, bool visitante)
{
    uint8_t marca = rodada->marcas[indice];
    int32_t time = rodada->times[indice];
    if (!(marca & 3)) {
        copia_texto(texto, nome_do_time(time));
        return;
    }
    int32_t aviso = marca & 1 ? 0x3cd : 0x390;
    if (visitante) {
        const uvria_letra *a = uvria_FTSstring(aviso);
        uvria_xsnprintf(texto, UVRIA_TEXTO_STATS, u"(%s) %s", a, nome_do_time(time));
    } else {
        const uvria_letra *nome = nome_do_time(time);
        uvria_xsnprintf(texto, UVRIA_TEXTO_STATS, u"%s (%s)", nome, uvria_FTSstring(aviso));
    }
}

static void mostra_jogo_do_usuario(uvria_CFESMatchStats_14 *este, uvria_CFETable_14 *t, const uvria_RodadaTorneio_14 *rodada, int32_t grupo, int32_t linha)
{
    este->grupo = grupo;
    int32_t ultimo = (rodada->por_grupo[grupo] >> 1) - 3;
    float jogo = altura_da_celula(t, 0, 0);
    jogo += altura_da_celula(t, 0, 1);
    int32_t pular = linha / 2;
    if (pular > ultimo) pular = ultimo;
    este->posicao_esquerda = -((float)pular * jogo);
}

/* Um lado do jogo: nome, escudo, gols e, na volta de um mata-mata, a soma dos dois jogos. */
static void poe_lado(uvria_CFESMatchStats_14 *este, const uvria_RodadaTorneio_14 *rodada, const uvria_RodadaTorneio_14 *ida, bool volta,
                     int32_t grupo, int32_t linha, int32_t indice, bool visitante)
{
    uvria_CFETable_14 *t = este->resultados[grupo];
    uvria_letra texto[UVRIA_TEXTO_STATS], placar[UVRIA_TEXTO_STATS];
    int32_t time = rodada->times[indice];
    int32_t coluna = visitante ? 8 : 0;
    if (time != UVRIA_SEM_TIME) {
        uvria_xsnprintf(placar, UVRIA_TEXTO_STATS, u"%i", rodada->gols[indice]);
        escreve_time(texto, rodada, indice, visitante);
        uvria_CFETable_SetCellImageOverride(t, visitante ? 7 : 1, linha, 0, NULL, time, -1.0f, -1.0f, -1);
    } else {
        copia_texto(texto, uvria_FTSstring(0x717));
        copia_texto(placar, uvria_FTSstring(0x717));
    }
    if (time == uvria_CSeason_GetUserTeamID() && t->linhas >= 2) {
        uvria_CFETable_SetSelection(t, coluna, linha);
        mostra_jogo_do_usuario(este, t, rodada, grupo, linha);
    }
    rotulo(t, coluna, linha, texto);
    rotulo(t, visitante ? 5 : 3, linha, placar);
    if (volta) {
        int32_t gols = rodada->gols[indice];
        int32_t na_ida = indice & 1 ? indice - 1 : indice + 1;     /* na ida o mando era o contrário */
        uvria_xsnprintf(texto, UVRIA_TEXTO_STATS, u"(%i)", ida ? ida->gols[na_ida] + gols : 0);
        rotulo(t, visitante ? 6 : 2, linha, texto);
    }
}

UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
/* _ZN14CFESMatchStats25SetupAndFillResultsTablesEv @0022ee30

 *        uvria_tGame.minuto=0..90 uvria_gols_stat.rodada.times=5,6,7,0xffff uvria_tGame.times.id=5,6 uvria_tGame.times.total_jogadores=0..3 uvria_STAT_GetGoalTimes.quantidade=0..2
 *        ret(uvria_CTournament_GetPrevRoundInfo)=! ret(uvria_CTournament_GetPrevRoundInfo.total)=0..6 ret(uvria_CTournament_GetPrevRoundInfo.grupos)=0..3 ret(uvria_CTournament_GetPrevRoundInfo.por_grupo)=0..5
 *        ret(uvria_CTournament_GetPrevRoundInfo.times)=5,6,7,0xffff ret(uvria_CTournament_GetID)=24,3 uvria_CSeason_GetTurnMatchInfo.info.perna=1,2 ret(uvria_CFETable_GetCellIndex)=0
 *        novo=uvria_RodadaTorneio_14|uvria_CFETable_14 ret(uvria_CSeason_GetUserTeamID)=5,6 ret(uvria_CFEPanelScreen_GetPanel)=! */
void uvria_CFESMatchStats_SetupAndFillResultsTables(uvria_CFESMatchStats_14 *este)
{
    uvria_RodadaSalva_14 salva;
    este->posicao_esquerda = 0.0f;
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament_turno(este->torneio);
    uvria_RodadaTorneio_14 *rodada;
    if (uvria_tGame.em_partida) {
        rodada = uvria_gols_stat.rodada;
        poe_rodada_ao_vivo(rodada, &salva);
    } else {
        rodada = uvria_CTournament_GetPrevRoundInfo(torneio);
    }
    uvria_Turno_stats_14 turno = { -1, -1, -1, -1 };
    uvria_CSeason_GetTurnMatchInfo(&turno, este->torneio);
    bool volta = turno.perna == 2;
    uvria_RodadaTorneio_14 *ida = NULL;
    if (volta) ida = uvria_tGame.em_partida ? uvria_CTournament_GetPrevRoundInfo(torneio) : uvria_CTournament_GetPrevPrevRoundInfo(torneio);
    este->total_grupos = rodada->grupos;
    este->grupo = grupo_do_usuario(torneio, este->torneio);
    for (int32_t i = 0; i < 12; ++i)
        este->rodadas[i] = i < este->total_grupos ? uvria_TTournamentRoundInfo_cria(uvria_novo(sizeof(uvria_RodadaTorneio_14), 0, 0), UVRIA_TIMES_POR_RODADA, 12, true) : NULL;
    float largura = (uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0)) - 100.0f) * 0.5f;
    int32_t inicio = 0;
    for (int32_t g = 0; g < este->total_grupos; ++g) {
        int32_t linhas = rodada->por_grupo[g] & ~1;
        uvria_CFETable_14 *t = uvria_CFETable_cria(uvria_novo(sizeof *t, 0, 0), linhas, 9, 2, 2, NULL);
        este->resultados[g] = t;
        formata_colunas(t, largura, volta ? 30.0f : 0.0f);
        prepara_linhas(t, linhas, rodada, inicio, este->rodadas[g]);
        alinha_colunas(t);
        poe_titulo(este, t, g);
        for (int32_t l = 0; l < linhas; l += 2) {
            int32_t mandante = rodada->por_grupo[0] * g + l;
            poe_lado(este, rodada, ida, volta, g, l, mandante, false);
            poe_lado(este, rodada, ida, volta, g, l, mandante + 1, true);
            t->interativa = false;
        }
        inicio += rodada->por_grupo[g];
    }
    if (uvria_tGame.em_partida) devolve_rodada(rodada, &salva);
}
