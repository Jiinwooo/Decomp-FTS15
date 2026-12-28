/* Temporada: começa, joga a semana, resume e vira o ano. */
#include "uvria_CSeason_16.h"
#include "uvria_CClubHistory_11.h"
#include "uvria_Contratados_11.h"
#include "uvria_CTransferHistory.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasDaLiga_16 *uvria_CTournament_GetRules(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament9GetWinnerEv) extern int32_t uvria_CTournament_GetWinner(const uvria_CTournament *este);
UVRIA_JOGO(MC_bSimmingAllSeasonsTesthook) extern bool uvria_MC_bSimmingAllSeasonsTesthook;
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(const uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable11GetNumTeamsEv) extern uint8_t uvria_CLeagueTable_GetNumTeams(const uvria_CLeagueTable *este);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_LinhaDaTabela_16 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *este, int32_t lugar);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_16 uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CCompEmails11ClearEmailsEv) extern void uvria_CCompEmails_ClearEmails(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN7CSeason16ProcessContractsEv) extern void uvria_CSeason_ProcessContracts(void);
UVRIA_JOGO(_ZN7CSeason20ProcessChairmanLogicEv) extern void uvria_CSeason_ProcessChairmanLogic(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern bool uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(sp_ManagerModeSaveBackupFileName) extern const char *uvria_sp_ManagerModeSaveBackupFileName;
UVRIA_JOGO(sp_DatabaseSaveBackupFileName) extern const char *uvria_sp_DatabaseSaveBackupFileName;
UVRIA_JOGO(sp_PlayerDevelopmentSaveBackupFileName) extern const char *uvria_sp_PlayerDevelopmentSaveBackupFileName;
UVRIA_JOGO(_ZN18CPlayerDevelopment4SaveEPKc) extern void uvria_CPlayerDevelopment_Save(const char *nome);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN15CTeamManagement10NextSeasonEv) extern void uvria_CTeamManagement_NextSeason(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason32CalculateContLeagueQualificationERbS0_) extern void uvria_CSeason_CalculateContLeagueQualification(uvria_Temporada_16 *este, bool *primeira, bool *segunda);
UVRIA_JOGO(_ZN12CCompFinance10NextSeasonEv) extern void uvria_CCompFinance_NextSeason(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN7CSeason33CalculateDomSuperCupQualificationERbRi) extern void uvria_CSeason_CalculateDomSuperCupQualification(uvria_Temporada_16 *este, bool *joga, int32_t *adversario);
UVRIA_JOGO(_ZN7CSeason34CalculateContSuperCupQualificationERbRi) extern void uvria_CSeason_CalculateContSuperCupQualification(uvria_Temporada_16 *este, bool *classificado, int32_t *adversario);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoTemporada_16 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN7CSeason21DoPromotionRelegationE9ESeasonID) extern void uvria_CSeason_DoPromotionRelegation(uvria_Temporada_16 *este, int32_t temporada);
UVRIA_JOGO(_Z15MCU_GetSeasonIDi) extern int32_t uvria_MCU_GetSeasonID(int32_t liga);
UVRIA_JOGO(_ZN7CSeason26SetupNextSeasonContLeaguesEv) extern void uvria_CSeason_SetupNextSeasonContLeagues(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason23SetupNextSeasonContCupsEv) extern void uvria_CSeason_SetupNextSeasonContCups(uvria_Temporada_16 *este);
UVRIA_JOGO(_Z23MCU_IsDomLeaguePlayable13ETournamentID) extern bool uvria_MCU_IsDomLeaguePlayable(int32_t torneio);
UVRIA_JOGO(_ZN7CSeason24SetupNextSeasonDomLeagueE13ETournamentIDS0_) extern void uvria_CSeason_SetupNextSeasonDomLeague(uvria_Temporada_16 *este, int32_t atual, int32_t nova);
UVRIA_JOGO(_ZN7CSeason21SetupNextSeasonDomCupEv) extern void uvria_CSeason_SetupNextSeasonDomCup(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason13SetupSuperCupE19ESeasonSuperCupTypei) extern void uvria_CSeason_SetupSuperCup(uvria_Temporada_16 *este, int32_t tipo, uint16_t adversario);
UVRIA_JOGO(_ZN7CSeason15SetFriendlyInfoEv) extern void uvria_CSeason_SetFriendlyInfo(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason17SetupNextFriendlyEv) extern void uvria_CSeason_SetupNextFriendly(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason26SetupNextSeasonMLSPlayoffsEv) extern void uvria_CSeason_SetupNextSeasonMLSPlayoffs(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason23SetupNextSeasonPlayoffsEv) extern void uvria_CSeason_SetupNextSeasonPlayoffs(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN11CTournamentD2Ev) extern uvria_CTournament *uvria_CTournament_destroi(uvria_CTournament *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN7CSeason25SetupNextSeasonQualLeagueEv) extern void uvria_CSeason_SetupNextSeasonQualLeague(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason19SetSeasonObjectivesEv) extern void uvria_CSeason_SetSeasonObjectives(void);
UVRIA_JOGO(_ZN15CSeasonSchedule4InitE9ESeasonIDii) extern void uvria_CSeasonSchedule_Init(uvria_CSeasonSchedule *este, int32_t temporada, int32_t divisao, int32_t ano);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *info);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela, int32_t *semanas);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t vaga, bool a);
UVRIA_JOGO(_ZN7CSeason12FreePointersEv) extern void uvria_CSeason_FreePointers(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN7CSeason16ResetStadiumInfoEv) extern void uvria_CSeason_ResetStadiumInfo(void);
UVRIA_JOGO(_ZN7CSeason22SetupInitialLeagueTreeE9ESeasonID) extern void uvria_CSeason_SetupInitialLeagueTree(uvria_Temporada_16 *este, int32_t temporada);
UVRIA_JOGO(_ZN7CSeason25SetupNewSeasonTournamentsEv) extern void uvria_CSeason_SetupNewSeasonTournaments(uvria_Temporada_16 *este);
UVRIA_JOGO(_Z19MCU_IsInternational9ESeasonID) extern bool uvria_MCU_IsInternational(int32_t temporada);
UVRIA_JOGO(_ZN15CSeasonSchedule20InitInternationalCupE9ESeasonID) extern void uvria_CSeasonSchedule_InitInternationalCup(uvria_CSeasonSchedule *este, int32_t temporada);
UVRIA_JOGO(_ZN7CSeason30UpdateLeagueTreeWithUserLeagueE9ESeasonID) extern void uvria_CSeason_UpdateLeagueTreeWithUserLeague(uvria_Temporada_16 *este, int32_t temporada);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, uvria_Temporada_16 *temporada, void *personalizado, uvria_Ficha_16 *jogadores);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CCompEmailsC2Ev) extern uvria_CCompEmails *uvria_CCompEmails_cria(uvria_CCompEmails *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, ...);
UVRIA_JOGO(_ZN12CCompCoachesC1Ev) extern uvria_CCompCoaches *uvria_CCompCoaches_cria(uvria_CCompCoaches *este);
UVRIA_JOGO(_ZN12CClubHistoryC2EiP18TSeasonStadiumInfo) extern uvria_CClubHistory *uvria_CClubHistory_cria_com(uvria_CClubHistory *este, int32_t time, uvria_EstadioTemporada *estadio);
UVRIA_JOGO(_ZN16CTransferHistoryC2Ev) extern uvria_CTransferHistory *uvria_CTransferHistory_cria(uvria_CTransferHistory *este);
UVRIA_JOGO(_ZN7CSeason20SetMonthlyObjectivesEbbb) extern void uvria_CSeason_SetMonthlyObjectives(bool avancar, bool avisar, bool inicial);
UVRIA_JOGO(_ZN12CCompFinanceC1Ev) extern uvria_CCompFinance *uvria_CCompFinance_cria(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN11CCompAgentsC1Ev) extern uvria_CCompAgents *uvria_CCompAgents_cria(uvria_CCompAgents *este);
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(_ZN9CDataBase14InitFreeMarketEv) extern void uvria_CDataBase_InitFreeMarket(void);
UVRIA_JOGO(_ZN12CCompFinance9NewSeasonEv) extern void uvria_CCompFinance_NewSeason(uvria_CCompFinance *financas);
UVRIA_JOGO(_ZN10TCoachInfoC2Ev) extern uvria_Treinador_11 *uvria_TCoachInfo_cria(uvria_Treinador_11 *este);
UVRIA_JOGO(_ZN12CCompCoaches13GenerateCoachEP10TCoachInfob) extern void uvria_CCompCoaches_GenerateCoach(uvria_CCompCoaches *este, uvria_Treinador_11 *treinador, bool iniciante);
UVRIA_JOGO(_ZN12CCompCoaches8AddCoachEP10TCoachInfo) extern void uvria_CCompCoaches_AddCoach(uvria_CCompCoaches *este, const uvria_Treinador_11 *treinador);
UVRIA_JOGO(_ZN15CSeasonSchedule14InitAllstarCupE9ESeasonID) extern void uvria_CSeasonSchedule_InitAllstarCup(uvria_CSeasonSchedule *este, int32_t temporada);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern const uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(const uvria_CTournament *este);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ehhb) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_cria(uvria_RodadaBasica_16 *este, uint8_t times, uint8_t grupos, bool completa);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(const uvria_CTournament *este, uvria_RodadaBasica_16 *sai);
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(const uvria_CTournament *este, int32_t time, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(const uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(MC_tCurrentRoundUserScores) extern uvria_Rodada_16 uvria_MC_tCurrentRoundUserScores;
UVRIA_JOGO(_ZN7CSeason29AddUserScoreAndSetResultFlagsEP20TTournamentRoundInfo) extern void uvria_CSeason_AddUserScoreAndSetResultFlags(uvria_Temporada_16 *este, uvria_Rodada_16 *rodada);
UVRIA_JOGO(_ZN11CTournament6UpdateEP20TTournamentRoundInfoibR21TSeasonMatchOtherInfo) extern void uvria_CTournament_Update(uvria_CTournament *este, uvria_Rodada_16 *rodada, int32_t fase, bool simulada, uvria_TSeasonMatchOtherInfo *resultado);
UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN7CSeason29CheckSeasonObjectivesCompleteEbb) extern void uvria_CSeason_CheckSeasonObjectivesComplete(bool premiar, bool salvar);
UVRIA_JOGO(_ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb) extern void uvria_CSeason_CheckMonthlyObjectivesComplete(bool fim_do_mes, bool avisar, bool salvar);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern uvria_PlacarDoUsuario_16 *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(_ZN7CSeason18CheckFeatsCompleteEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_CheckFeatsComplete(uvria_PlacarDoUsuario_16 *placar);
UVRIA_JOGO(_ZN15CSeasonSchedule7IncTurnEb) extern void uvria_CSeasonSchedule_IncTurn(uvria_CSeasonSchedule *este, bool avisar);
UVRIA_JOGO(_ZN7CSeason6IsOverEv) extern bool uvria_CSeason_IsOver(void);
UVRIA_JOGO(_ZN11CTournament22IsTeamAlreadyRelegatedEi) extern bool uvria_CTournament_IsTeamAlreadyRelegated(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN7CSeason22PayCompetitionWinningsEv) extern void uvria_CSeason_PayCompetitionWinnings(void);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_16 *este);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_FORMATO_DO_SAVE = 4, UVRIA_VERSAO_DO_SAVE = 0x82a, UVRIA_NENHUM_TIME = -2, UVRIA_TEMPORADAS = 20, UVRIA_TEMPORADA_MLS = 8, UVRIA_TEMPORADA_ALLSTAR = 19 };
enum { UVRIA_JOGO_LIGA = 1, UVRIA_JOGO_COPA = 2, UVRIA_JOGO_CONTINENTAL = 4, UVRIA_JOGO_CONTINENTAL_B = 8, UVRIA_JOGO_SUPERCOPA = 0x40, UVRIA_JOGO_SUPERCOPA_CONTINENTAL = 0x80,
       UVRIA_JOGO_AMISTOSO = 0x1000, UVRIA_JOGO_ELIMINATORIAS = 0x2000 };
enum { UVRIA_AINDA_NAO_CAIU = 7 };      /* ultima_fase_…: começo do ano */

/* a divisão do time do usuário na árvore das ligas; -1 = não está em nenhuma */
static int32_t uvria_divisao_na_arvore(const uvria_ArvoreLigas *a, int32_t time)
{
    for (int i = 0; i < a->quantas; i++)
        for (int j = 0; j < a->contagens[i]; j++)
            if (a->times[i][j] == time) return i;
    return -1;
}
static int32_t uvria_divisao_do_usuario(void)
{
    if (!T->modo_tecnico) return (uint16_t)T->arvore_avulsa;
    return uvria_divisao_na_arvore(&T->arvores[T->temporada], T->time_do_usuario);
}
/* a ordem na memória não é a de ETournamentIndex */
static uvria_CTournament **uvria_vaga_do_torneio(uvria_Temporada_16 *este, int32_t qual)
{
    static const uint8_t uvria_vagas[UVRIA_TIPOS_DE_TORNEIO_16] = {0, 1, 2, 3, 4, 5, 8, 9, 6, 7, 10, 11, 12, 13};
    return &este->torneios[uvria_vagas[qual]];
}
static uvria_CTournament *uvria_torneio_do_indice(uvria_Temporada_16 *este, int32_t qual)
{
    return qual >= 0 && qual < UVRIA_TIPOS_DE_TORNEIO_16 ? *uvria_vaga_do_torneio(este, qual) : NULL;
}

static bool uvria_de_selecoes(int32_t temporada)
{
    return temporada >= 9 && temporada <= 18;
}
static bool uvria_venceu(const uvria_CTournament *torneio)
{
    return torneio && uvria_CTournament_GetWinner(torneio) == T->time_do_usuario;
}
static uvria_CTournament *uvria_torneio_da_vez(void)
{
    return uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario)->jogos);
}
/* zera o resumo; as fases em que o time caiu só saem quando se troca de emprego */
static void uvria_zera_resumo(bool fases)
{
    T->posicao = 0xff;
    T->venceu_copa = false;
    memset(T->desconhecido_11b6, 0, sizeof T->desconhecido_11b6);
    T->venceu_continental = T->venceu_continental_b = false;
    memset(T->desconhecido_11bd, 0, sizeof T->desconhecido_11bd);
    memset(T->desconhecido_11c5, 0, sizeof T->desconhecido_11c5);
    if (fases) T->ultima_fase_copa = T->ultima_fase_continental = T->ultima_fase_continental_b = 0;
    T->venceu_supercopa = T->venceu_supercopa_continental = T->promovido = T->rebaixado = false;
    T->campeao_nacional = T->campeao_continental = T->classificado_continental = T->classificado_continental_b = false;
    for (int i = 0; i < 3; i++) T->promovidos[i] = T->rebaixados[i] = 0;
}
/* quem sobe da divisão de baixo, já que a do usuário não tem acesso */
static void uvria_sobem_da_divisao_de_baixo(int32_t divisao)
{
    const uvria_ArvoreLigas *a = &T->arvores[T->temporada];
    if (divisao >= a->quantas || a->ligas[divisao] == -1) return;
    const uvria_RegrasDaLiga_16 *regras = &uvria_MC_tTournamentHardCodedInfo[a->ligas[divisao]].regras;
    int32_t times[256] = {0};
    bool completa = true;
    int quantos = a->contagens[divisao];
    for (int i = 0; i < quantos; i++) {
        times[i] = a->times[divisao][i];
        if (times[i] == 0xffff) completa = false;
    }
    if (completa) uvria_MCU_InsertionSortTeamRating(times, quantos, uvria_CDataBase_GetTeamRating);
    for (int i = 0; i < 3; i++) T->promovidos[i] = i < regras->vagas ? times[i] : UVRIA_NENHUM_TIME;
    if (regras->repescagem && regras->vagas < 3) T->promovidos[regras->vagas] = times[regras->vagas];
}
static void uvria_resume_a_liga(uvria_CTournament *liga)
{
    T->posicao = uvria_CTournament_GetTeamLeaguePos(liga, T->time_do_usuario);
    const uvria_RegrasDaLiga_16 *r = uvria_CTournament_GetRules(liga);
    int32_t posicao = T->posicao, total = uvria_CTournament_GetNumStartingTeams(liga);
    if (posicao < r->vagas) T->promovido = true;
    if (r->rebaixam && posicao >= total - r->rebaixam) T->rebaixado = true;
    if (posicao < r->vagas_continental) T->classificado_continental = true;
    else if (r->vagas_continental_b && posicao < r->vagas_continental + r->vagas_continental_b) T->classificado_continental_b = true;
    uvria_CTournament *playoff = T->torneios[UVRIA_LUGAR_PLAYOFF_16];
    if (r->repescagem && !T->promovido) T->promovido = uvria_CTournament_GetWinner(playoff) == T->time_do_usuario;
    if (!T->modo_tecnico || T->temporada == UVRIA_TEMPORADA_MLS || uvria_MC_bSimmingAllSeasonsTesthook) return;
    int32_t divisao = uvria_divisao_do_usuario();
    const uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(T->torneios[UVRIA_LUGAR_LIGA_16]);
    int32_t times = uvria_CLeagueTable_GetNumTeams(tabela);
    if (!r->vagas) uvria_sobem_da_divisao_de_baixo(divisao + 1);
    else {
        for (int i = 0; i < 3; i++) T->promovidos[i] = i < r->vagas ? uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, i)->time : UVRIA_NENHUM_TIME;
        if (r->repescagem) {
            int32_t time = playoff ? uvria_CTournament_GetWinner(playoff) : uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, r->vagas)->time;
            if (r->vagas < 3) T->promovidos[r->vagas] = time;
        }
    }
    for (int i = 0; i < 3; i++) T->rebaixados[i] = i < r->rebaixam ? uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, times - 1 - i)->time : UVRIA_NENHUM_TIME;
}
static int32_t uvria_liga_do_usuario(void)
{
    const uvria_InfoTemporada_16 *info = &uvria_MC_tSeasonInfo[T->temporada];
    int32_t divisao = uvria_divisao_do_usuario();
    return divisao < 0 ? info->desconhecido_4 : info->ligas[divisao];
}
static void uvria_apaga_torneio(int lugar)
{
    if (!T->torneios[lugar]) return;
    uvria_apaga(uvria_CTournament_destroi(T->torneios[lugar]));
    T->torneios[lugar] = NULL;
}
static void uvria_classifica_para_a_continental(void)
{
    bool primeira = false, segunda = false;
    uvria_CSeason_CalculateContLeagueQualification(T, &primeira, &segunda);
    if (primeira) T->competicoes_iniciais |= UVRIA_JOGO_CONTINENTAL;
    else if (segunda) T->competicoes_iniciais |= UVRIA_JOGO_CONTINENTAL_B;
}
static void uvria_vira_o_ano_do_clube(bool mantem)
{
    if (T->financas) uvria_CCompFinance_NextSeason(T->financas);
    T->competicoes_iniciais = UVRIA_JOGO_LIGA | UVRIA_JOGO_COPA | UVRIA_JOGO_AMISTOSO;
    uvria_classifica_para_a_continental();
    bool joga = false, joga_continental = false;
    int32_t adversario = UVRIA_NENHUM_TIME, adversario_continental = UVRIA_NENHUM_TIME;
    uvria_CSeason_CalculateDomSuperCupQualification(T, &joga, &adversario);
    if (joga) T->competicoes_iniciais |= UVRIA_JOGO_SUPERCOPA;
    uvria_CSeason_CalculateContSuperCupQualification(T, &joga_continental, &adversario_continental);
    if (joga_continental) T->competicoes_iniciais |= UVRIA_JOGO_SUPERCOPA_CONTINENTAL;
    T->competicoes_totais = T->competicoes_atuais = T->competicoes_iniciais;
    int32_t antiga = uvria_liga_do_usuario();
    if (!mantem)
        for (int i = 0; i < UVRIA_TEMPORADAS; i++) uvria_CSeason_DoPromotionRelegation(T, i);
    int32_t nova = uvria_liga_do_usuario();
    T->temporada = uvria_MCU_GetSeasonID(nova);
    uvria_CSeason_SetupNextSeasonContLeagues(T);
    uvria_CSeason_SetupNextSeasonContCups(T);
    if (uvria_MCU_IsDomLeaguePlayable(nova)) uvria_CSeason_SetupNextSeasonDomLeague(T, antiga, nova);
    uvria_CSeason_SetupNextSeasonDomCup(T);
    uvria_CSeason_SetupSuperCup(T, 0, adversario);
    uvria_CSeason_SetupSuperCup(T, 1, adversario_continental);
    uvria_CSeason_SetFriendlyInfo(T);
    uvria_CSeason_SetupNextFriendly(T);
    uvria_CSeason_SetupNextSeasonMLSPlayoffs(T);
    uvria_CSeason_SetupNextSeasonPlayoffs(T);
}
/* seleções: um ano de eliminatórias, outro de copa; a temporada 11 segue o ciclo de quatro anos */
static void uvria_vira_o_ano_da_selecao(void)
{
    bool ciclo_de_quatro = T->temporada == 11;
    int32_t ano = T->temporadas + T->ano_inicial;
    T->competicoes_iniciais = UVRIA_JOGO_AMISTOSO;
    if (!(ano & 1)) {
        if (!(ano & (ciclo_de_quatro ? 3 : 1))) T->competicoes_iniciais |= UVRIA_JOGO_ELIMINATORIAS;
        T->competicoes_totais = T->competicoes_atuais = T->competicoes_iniciais;
        uvria_apaga_torneio(UVRIA_LUGAR_LIGA_CONTINENTAL_16);
        uvria_apaga_torneio(UVRIA_LUGAR_CONTINENTAL_16);
        uvria_CSeason_SetupNextSeasonQualLeague(T);
    } else {
        if (ciclo_de_quatro && (ano & 3) == 3) T->competicoes_iniciais |= UVRIA_JOGO_CONTINENTAL;
        else uvria_classifica_para_a_continental();
        T->competicoes_totais = T->competicoes_atuais = T->competicoes_iniciais;
        uvria_CSeason_SetupNextSeasonContLeagues(T);
        uvria_CSeason_SetupNextSeasonContCups(T);
        uvria_apaga_torneio(UVRIA_LUGAR_ELIMINATORIAS_16);
    }
    uvria_CSeason_SetFriendlyInfo(T);
}
static void uvria_zera_o_ano(void)
{
    T->ultima_fase_copa = T->ultima_fase_continental = T->ultima_fase_continental_b = UVRIA_AINDA_NAO_CAIU;
    T->publico_acumulado = T->jogos_em_casa = 0;
    memset(T->recebeu_oferta, 0, sizeof T->recebeu_oferta);
    memset(T->placares, 0, sizeof T->placares);
    T->janela.semanas_no_vermelho = 0;
    int32_t janela = -1, semanas = -1;
    T->janela.desconhecido_0 = uvria_CSeason_GetInTransferWindow(&janela, &semanas);
    memset(T->mensagem_vista, 0, sizeof T->mensagem_vista);
    T->entregou_premio = T->mostrou_objetivos = T->mostrou_emails = T->achou_primeiro_turno = 0;
    T->avisou_troca_de_copa = false;
}
static void uvria_monta_a_carreira(int32_t time)
{
    T->emails = uvria_CCompEmails_cria(uvria_novo(sizeof(uvria_CCompEmails), 0, 0));
    uvria_letra texto[256];
    uvria_xsnprintf(texto, UVRIA_CABEM(texto), uvria_FTSstring(0x90d), *T->nome_tecnico ? T->nome_tecnico : NULL);
    uvria_CSeason_NewEmail(0, 0xf, 0, uvria_FTSstring(0x90e), texto);
    T->treinadores = uvria_CCompCoaches_cria(uvria_novo(sizeof(uvria_CCompCoaches), 0, 0));
    T->historico_clubes = uvria_CClubHistory_cria_com(uvria_novo(sizeof(uvria_CClubHistory), 0, 0), time, &T->estadio);
    T->historico_transferencias = uvria_CTransferHistory_cria(uvria_novo(sizeof(uvria_CTransferHistory), 0, 0));
    uvria_CSeason_SetSeasonObjectives();
    uvria_CSeason_SetMonthlyObjectives(false, true, false);
    if (!uvria_de_selecoes(T->temporada)) T->financas = uvria_CCompFinance_cria(uvria_novo(sizeof(uvria_CCompFinance), 0, 0));
    T->agentes = uvria_CCompAgents_cria(uvria_novo(sizeof(uvria_CCompAgents), 0, 0));
    if (!uvria_MC_bSearchJobs) uvria_CDataBase_InitFreeMarket();
}

/* _ZN7CSeason20SetSeasonSummaryInfoEv @00330fe0 : o resumo do ano: posição, títulos, quem sobe e quem cai. Morto: árvore vazia */
void uvria_CSeason_SetSeasonSummaryInfo(void)
{
    uvria_zera_resumo(false);
    if (uvria_de_selecoes(T->temporada)) {
        uvria_CTournament *liga = T->torneios[UVRIA_LUGAR_LIGA_16], *eliminatorias = T->torneios[UVRIA_LUGAR_ELIMINATORIAS_16];
        if (liga) T->posicao = uvria_CTournament_GetTeamLeaguePos(liga, T->time_do_usuario);
        if (eliminatorias) {
            T->posicao = uvria_CTournament_GetTeamLeaguePos(eliminatorias, T->time_do_usuario);
            bool passou = T->posicao < uvria_CTournament_GetRules(eliminatorias)->vagas_continental;
            (void)uvria_CTournament_GetNumStartingTeams(eliminatorias);
            if (passou) T->classificado_continental = true;
        } else T->classificado_continental = false;
        T->venceu_continental = uvria_venceu(T->torneios[UVRIA_LUGAR_CONTINENTAL_16]);
        return;
    }
    if (T->torneios[UVRIA_LUGAR_LIGA_16]) uvria_resume_a_liga(T->torneios[UVRIA_LUGAR_LIGA_16]);
    else {
        T->promovido = T->rebaixado = T->classificado_continental = T->classificado_continental_b = false;
        for (int i = 0; i < 3; i++) T->promovidos[i] = T->rebaixados[i] = UVRIA_NENHUM_TIME;
    }
    if (T->torneios[UVRIA_LUGAR_COPA_16]) {
        T->venceu_copa = uvria_venceu(T->torneios[UVRIA_LUGAR_COPA_16]);
        T->campeao_nacional = T->posicao == 0 || T->venceu_copa;
    } else T->campeao_nacional = false;
    T->venceu_continental = uvria_venceu(T->torneios[UVRIA_LUGAR_CONTINENTAL_16]);
    T->venceu_continental_b = uvria_venceu(T->torneios[UVRIA_LUGAR_CONTINENTAL_B_16]);
    T->campeao_continental = T->venceu_continental || T->venceu_continental_b;
    T->venceu_supercopa = uvria_venceu(T->torneios[UVRIA_LUGAR_SUPERCOPA_16]);
    uvria_CTournament *super = T->torneios[UVRIA_LUGAR_SUPERCOPA_CONTINENTAL_16];
    T->venceu_supercopa_continental = super && uvria_CTournament_DidTeamEnter(super, T->time_do_usuario) && uvria_venceu(super);
}

/* _ZN7CSeason10NextSeasonEb @0032bf24 : vira o ano da carreira. mantem = ninguém sobe nem cai */
void uvria_CSeason_NextSeason(bool mantem)
{
    uvria_CCompEmails_ClearEmails(T->emails);
    uvria_CSeason_ProcessContracts();
    uvria_CSeason_ProcessChairmanLogic(T);
    uvria_CDataBase_Save(NULL);
    uvria_CSeason_Save(false, NULL);
    uvria_CSeason_Save(true, uvria_sp_ManagerModeSaveBackupFileName);
    uvria_CDataBase_Save(uvria_sp_DatabaseSaveBackupFileName);
    uvria_CPlayerDevelopment_Save(uvria_sp_PlayerDevelopmentSaveBackupFileName);
    T->formato = UVRIA_FORMATO_DO_SAVE;
    T->simulando = true;
    T->temporadas++;
    T->temporadas_no_clube++;
    uint8_t semente;
    int tentativas = 0;
    do semente = uvria_XSYS_Random(0xffff);
    while (semente == T->semente && ++tentativas < 5);
    T->semente = semente;
    uvria_CTeamManagement_NextSeason(&T->gestao);
    if (uvria_de_selecoes(T->temporada)) uvria_vira_o_ano_da_selecao();
    else uvria_vira_o_ano_do_clube(mantem);
    uvria_CSeason_SetSeasonObjectives();
    uvria_CSeasonSchedule_Init(&T->calendario, T->temporada, uvria_divisao_do_usuario(), T->temporadas);
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
    uvria_zera_o_ano();
    int32_t janela = -1, semanas = -1;
    T->janela.desconhecido_0 = uvria_CSeason_GetInTransferWindow(&janela, &semanas);
    if (uvria_de_selecoes(T->temporada)) return;
    T->suspensoes.torneio = 0;
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason9NewSeasonEib9ESeasonIDiiibb @00320550 : começa uma carreira ou um campeonato avulso */
void uvria_CSeason_NewSeason(int32_t semente, bool tecnico, int32_t temporada, int32_t ano, int32_t time, int32_t jogos, bool de_novo, bool premios)
{
    (void)uvria_CDataBase_IsTeamIDValid(time);
    T->modo_tecnico = tecnico;
    uvria_CDataBase_Init(T->slot, de_novo);
    uvria_CSeason_FreePointers();
    T->temporada = temporada;
    T->competicoes_iniciais = T->competicoes_totais = T->competicoes_atuais = jogos;
    T->semente = semente;
    T->formato = UVRIA_FORMATO_DO_SAVE;
    T->versao = UVRIA_VERSAO_DO_SAVE;
    T->temporadas = ano;
    T->temporadas_no_clube = 0;
    T->popularidade = 0.5f;
    T->time_do_usuario = time;
    if (tecnico) T->ano_inicial = uvria_MC_tSeasonInfo[T->temporada].ano_base + uvria_CConfig_GetVar(0xb);
    T->simulando = true;
    uvria_CSeason_ResetStadiumInfo();
    for (int i = 0; i < UVRIA_TEMPORADAS; i++) uvria_CSeason_SetupInitialLeagueTree(T, i);
    T->premios_mensais = premios;
    uvria_CSeason_SetupNewSeasonTournaments(T);
    bool internacional = uvria_MCU_IsInternational(T->temporada);
    if (jogos == 4 && internacional) uvria_CSeasonSchedule_InitInternationalCup(&T->calendario, T->temporada);
    else if (T->temporada == UVRIA_TEMPORADA_ALLSTAR) uvria_CSeasonSchedule_InitAllstarCup(&T->calendario, UVRIA_TEMPORADA_ALLSTAR);
    else uvria_CSeasonSchedule_Init(&T->calendario, T->temporada, uvria_divisao_do_usuario(), T->temporadas);
    if (T->modo_tecnico && !uvria_de_selecoes(T->temporada))
        for (int i = 0; i < UVRIA_TEMPORADAS; i++) uvria_CSeason_UpdateLeagueTreeWithUserLeague(T, i);
    uvria_CTeamManagement_SetDefaults(&T->gestao, T->time_do_usuario, 1, T, NULL, NULL);
    T->suspensoes.torneio = -1;
    T->jogos_por_amarelos = 1;
    T->jogos_por_vermelho = 2;
    T->emails = NULL;
    T->financas = NULL;
    T->treinadores = T->agentes = T->historico_clubes = NULL;
    if (T->modo_tecnico) uvria_monta_a_carreira(time);
    else memset(&T->objetivos, 0, sizeof T->objetivos);
    if (T->financas) uvria_CCompFinance_NewSeason(T->financas);
    if (T->modo_tecnico) {
        uvria_CSeason_SetFriendlyInfo(T);
        uvria_CSeason_SetupNextFriendly(T);
    }
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
    uvria_zera_o_ano();
    if (T->modo_tecnico) {
        uvria_Treinador_11 treinador;
        uvria_TCoachInfo_cria(&treinador);
        uvria_CCompCoaches_GenerateCoach(T->treinadores, &treinador, true);
        uvria_CCompCoaches_AddCoach(T->treinadores, &treinador);
    }
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason8PlayTurnER21TSeasonMatchOtherInfob @003253bc : fecha a semana: soma os resultados, confere objetivos e passa ao turno seguinte */
int32_t uvria_CSeason_PlayTurn(uvria_TSeasonMatchOtherInfo *resultado, bool avisa)
{
    uvria_CTournament *torneio = uvria_torneio_da_vez();
    int32_t times = uvria_CTournament_GetNumStartingTeams(torneio), grupos = uvria_CTournament_GetNumStartingGroups(torneio);
    uvria_RodadaBasica_16 rodada;
    uvria_TTournamentRoundInfoBasic_cria(&rodada, times, grupos, true);
    const uvria_TTurnInfo *turno = uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario);
    uint32_t jogos = turno->jogos;
    int32_t mao = turno->desconhecido_4;
    if (jogos & UVRIA_JOGO_AMISTOSO) T->amistoso_atual++;
    uvria_CTournament_GetCurRoundInfo(uvria_torneio_da_vez(), &rodada);
    int32_t casa = -2, fora = -2;
    int32_t time = T->time_do_usuario;
    (void)uvria_CTournament_GetCurTeamFixture(uvria_torneio_da_vez(), time, &casa, &fora);
    bool simulada = uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo);
    uvria_CSeason_AddUserScoreAndSetResultFlags(T, &uvria_MC_tCurrentRoundUserScores);
    uvria_CTournament_Update(uvria_torneio_da_vez(), &uvria_MC_tCurrentRoundUserScores, mao, simulada, resultado);
    if (T->modo_tecnico && uvria_CSeason_GetNumSeasonObjectives()) {
        uvria_CSeason_CheckSeasonObjectivesComplete(false, false);
        uvria_CSeason_CheckMonthlyObjectivesComplete(false, false, false);
    }
    if (T->competicoes_atuais & jogos) {
        bool acabou = uvria_CTournament_IsOver(uvria_torneio_do_indice(T, uvria_MCU_GetTournamentIndex(jogos)));
        bool fora_dele = true;
        if (!acabou) {
            casa = fora = -2;
            time = T->time_do_usuario;
            fora_dele = !uvria_CTournament_GetCurTeamFixture(uvria_torneio_da_vez(), time, &casa, &fora);
        }
        int32_t id = uvria_CTournament_GetID(uvria_torneio_do_indice(T, uvria_MCU_GetTournamentIndex(jogos)));
        if (jogos != UVRIA_JOGO_AMISTOSO && fora_dele && id != 0x27 && !(jogos == 1 && T->temporada == UVRIA_TEMPORADA_MLS)) T->competicoes_atuais ^= jogos;
    }
    uvria_PlacarDoTurno_16 *guarda = &T->placares[uvria_CSeasonSchedule_GetCurrentTurn(&T->calendario)];
    const uvria_PlacarDoUsuario_16 *placar = uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
    if (placar->valido) {
        guarda->valido = placar->valido;
        guarda->casa = placar->casa;
        guarda->fora = placar->fora;
        for (int i = 0; i < 2; i++) {
            guarda->gols[i] = placar->gols[i];
            guarda->penaltis[i] = placar->penaltis[i];
        }
    }
    uvria_CSeason_CheckFeatsComplete(uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo));
    uvria_CSeasonSchedule_IncTurn(&T->calendario, avisa);
    if (T->modo_tecnico) {
        bool fim = uvria_CSeason_IsOver();
        bool caiu = uvria_CTournament_IsTeamAlreadyRelegated(uvria_CSeason_GetSpecificTournament_partida(1), T->time_do_usuario);
        if ((fim || caiu) && avisa) uvria_CSeason_PayCompetitionWinnings();
    }
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
    return 1;
}
