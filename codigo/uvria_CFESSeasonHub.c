/* Resumo da temporada, próximos jogos, objetivos e agentes. */
#include "uvria_CFESSeasonHub.h"

typedef struct { uint8_t desconhecido_0[0x114]; } uvria_Turno_hub;
typedef struct {
    uint8_t desconhecido_0[2];
    uint16_t mandante, visitante;
    uint8_t desconhecido_6[0xfc - 6];
} uvria_Partida_hub;
UVRIA_LAYOUT32(uvria_Partida_hub, mandante, 2);
UVRIA_LAYOUT32(uvria_Partida_hub, visitante, 4);
UVRIA_TAMANHO32(uvria_Partida_hub, 0xfc);

/* As fichas de partida e de texto usam formatos distintos de CStat. */
typedef struct {
    uint8_t desconhecido_0[0x200];
    uvria_letra competicao[256], rodada[256];
    int32_t mandante, visitante, data;
    uint8_t desconhecido_60c[0x7c10 - 0x60c];
} uvria_FichaPartida;
UVRIA_LAYOUT32(uvria_FichaPartida, competicao, 0x200);
UVRIA_LAYOUT32(uvria_FichaPartida, rodada, 0x400);
UVRIA_LAYOUT32(uvria_FichaPartida, mandante, 0x600);
UVRIA_LAYOUT32(uvria_FichaPartida, visitante, 0x604);
UVRIA_LAYOUT32(uvria_FichaPartida, data, 0x608);
UVRIA_TAMANHO32(uvria_FichaPartida, 0x7c10);

typedef struct {
    int32_t total;
    uvria_letra linhas[31][512];
    uint8_t desconhecido_7c04[12];
} uvria_FichaTexto;
UVRIA_LAYOUT32(uvria_FichaTexto, linhas, 4);
UVRIA_TAMANHO32(uvria_FichaTexto, 0x7c10);

UVRIA_JOGO(_ZTV13CFESSeasonHub) extern const void *const uvria_vt_CFESSeasonHub[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN10CDownloads24SetDownloadDatabaseFilesEi) extern void uvria_CDownloads_SetDownloadDatabaseFiles(int32_t quadros);
UVRIA_JOGO(_ZN10CDownloads17ms_bAskedToUpdateE) extern bool uvria_CDownloads_ms_bAskedToUpdate;
UVRIA_JOGO(_Z26CM_DeleteCurrentMatchStatev) extern void uvria_CM_DeleteCurrentMatchState(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *dados, void *extra);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t total, int32_t *telas);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool automatico, const char *nome);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN13CFESSeasonHub14m_bManagerModeE) extern bool uvria_CFESSeasonHub_m_bManagerMode;
UVRIA_JOGO(_ZN12CFESMainMenu17ms_bApplyDBUpdateE) extern bool uvria_CFESMainMenu_ms_bApplyDBUpdate;
UVRIA_JOGO(_ZN7CSeason7IncTurnEv) extern void uvria_CSeason_IncTurn(void);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativo);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_Turno_hub uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_Turno_hub *turno);
UVRIA_JOGO(_ZN7CSeason19GetTurnHasUserMatchEiRb) extern bool uvria_CSeason_GetTurnHasUserMatch(int32_t turno, bool *em_casa);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_ZN7CSeason18GetNextUserFixtureER21TSeasonMatchScoreInfoPiP16ETournamentIndex) extern bool uvria_CSeason_GetNextUserFixture(uvria_Partida_hub *partida, int32_t *data, int32_t *torneio);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t torneio, bool curto);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN7CSeason32GetSpecificTournamentRoundStringE16ETournamentIndexiib) extern const uvria_letra *uvria_CSeason_GetSpecificTournamentRoundString(int32_t torneio, int32_t turno, int32_t rodada, bool curto);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_FichaTexto *uvria_CStat_cria_tipo(uvria_FichaTexto *ficha, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(void *caixa, uvria_FichaTexto *ficha);
UVRIA_JOGO(_ZN7CSeason23GetNumMonthlyObjectivesEv) extern int32_t uvria_CSeason_GetNumMonthlyObjectives(void);
UVRIA_JOGO(_ZN7CSeason19GetMonthlyObjectiveEi) extern void *uvria_CSeason_GetMonthlyObjective(int32_t indice);
UVRIA_JOGO(_Z30FESU_GetMonthlyObjectiveStringP17TMonthlyObjectivePw) extern void uvria_FESU_GetMonthlyObjectiveString(void *objetivo, uvria_letra *texto);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN11CCompAgents21GetNumAvailableAgentsEv) extern int32_t uvria_CCompAgents_GetNumAvailableAgents(void *agentes);

/* _ZN13CFESSeasonHub22InjSuspWarningCallbackEiPv @0024db64 */
bool uvria_CFESSeasonHub_InjSuspWarningCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) uvria_FE_FlowForward();
    return false;
}

/* _ZN13CFESSeasonHub11AdvanceWeekEv @0024db7c */
void uvria_CFESSeasonHub_AdvanceWeek(void)
{
    bool em_casa;
    uvria_CSeason_IncTurn();
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
    if (!uvria_CSeason_GetTurnHasUserMatch(uvria_CSeason_GetCurrentTurn(), &em_casa))
        uvria_CSeason_IncTurn();
    uvria_FE_SetFlowStep(7);
    uvria_FE_FlowForward();
}

/* _ZN13CFESSeasonHub15ApplyDBUpdateCBEiPv @0024dbd0 */
bool uvria_CFESSeasonHub_ApplyDBUpdateCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_CDownloads_SetDownloadDatabaseFiles(60);
        uvria_CFESMainMenu_ms_bApplyDBUpdate = true;
        uvria_CDownloads_ms_bAskedToUpdate = false;
        uvria_CSeason_SetActive(false);
        uvria_CSeason_Save(false, NULL);
        uvria_CM_DeleteCurrentMatchState();
        uvria_FE_DeleteScreenStack(0, NULL);
        uvria_FE_ForwardToScreen(1, true, NULL, NULL);
    }
    return false;
}

/* _ZN13CFESSeasonHubC1Ev @0024e25c */
uvria_CFESSeasonHub *uvria_CFESSeasonHub_cria(uvria_CFESSeasonHub *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonHub + 2);
    este->menu = NULL;
    este->estatisticas = NULL;
    uvria_CFESSeasonHub_m_bManagerMode = uvria_CSeason_GetIsManagerMode();
    return este;
}

/* _ZN13CFESSeasonHubD2Ev @0024e2b0 */
uvria_CFESSeasonHub *uvria_CFESSeasonHub_destroi(uvria_CFESSeasonHub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN13CFESSeasonHubD0Ev @0024e2b4 */
void uvria_CFESSeasonHub_destroi_e_apaga(uvria_CFESSeasonHub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN13CFESSeasonHub12InitHelpTextEv @0024e2c4 */
void uvria_CFESSeasonHub_InitHelpText(uvria_CFESSeasonHub *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 21, NULL, -1);
    if (!uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 0))
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 21, false);
}

/* _ZN13CFESSeasonHub14GetNextFixtureER5CStat @0024f7ac
*/
bool uvria_CFESSeasonHub_GetNextFixture(uvria_FichaPartida *ficha)
{
    uvria_Partida_hub partida;
    int32_t data, torneio;
    if (!uvria_CSeason_GetNextUserFixture(&partida, &data, &torneio)) return false;
    uvria_xsprintf(ficha->competicao, uvria_FESU_GetTournamentName_indice(torneio, false));
    int32_t turno = uvria_CSeason_GetCurrentTurn();
    int32_t rodada = uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(torneio));
    uvria_xsprintf(ficha->rodada, uvria_CSeason_GetSpecificTournamentRoundString(torneio, turno, rodada, false));
    ficha->data = data;
    ficha->mandante = partida.mandante;
    ficha->visitante = partida.visitante;
    return true;
}

/* _ZN13CFESSeasonHub18GetObjectivesStatsEP11CFEStatsBox @00250ea8
*/
void uvria_CFESSeasonHub_GetObjectivesStats(void *caixa)
{
    uvria_FichaTexto ficha;
    uvria_letra texto[256];
    uvria_CStat_cria_tipo(&ficha, 0);
    int32_t total = uvria_CSeason_GetNumMonthlyObjectives();
    if (!total) return;
    uvria_xsprintf(ficha.linhas[0], uvria_FTSstring(0x9af));
    for (int i = 0; i < total; ++i) {
        uvria_FESU_GetMonthlyObjectiveString(uvria_CSeason_GetMonthlyObjective(i), texto);
        uvria_xsprintf(ficha.linhas[i + 1], texto);
    }
    ficha.total = total + 1;
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* _ZN13CFESSeasonHub13GetAgentStatsEP11CFEStatsBoxb @002510e0
*/
void uvria_CFESSeasonHub_GetAgentStats(void *caixa, bool mostrar)
{
    void *agentes = uvria_CSeason_GetAgents();
    uvria_FichaTexto ficha;
    if (mostrar && uvria_CCompAgents_GetNumAvailableAgents(agentes) > 0) {
        uvria_CStat_cria_tipo(&ficha, 9);
    } else {
        uvria_CStat_cria_tipo(&ficha, 0);
        uvria_xsprintf(ficha.linhas[0], uvria_FTSstring(0x8dd));
        uvria_xsprintf(ficha.linhas[1], uvria_FTSstring(0x8de));
        ficha.total = 2;
    }
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* _ZN13CFESSeasonHub12IsFullscreenEv @0025197c */
bool uvria_CFESSeasonHub_IsFullscreen(uvria_CFESSeasonHub *este)
{
    (void)este;
    return true;
}
