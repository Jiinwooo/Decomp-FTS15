/* Temporada: acesso, arquivos, avisos e a preparação do ano seguinte. */
#include "uvria_CSeason_16.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN7CSeason11ms_tPlayersE) extern uvria_Ficha_16 uvria_CSeason_ms_tPlayers[32];
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoTemporada_16 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_tJobOfferInfo) extern uvria_OfertaDeEmprego_16 uvria_oferta;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(XNET_cTeams) extern uvria_TimeEmRede_16 uvria_XNET_cTeams[2];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(sSeasonRoundString) extern uvria_letra uvria_sSeasonRoundString[256];
UVRIA_JOGO(sTmpName) extern uvria_letra uvria_sTmpName[256];
UVRIA_JOGO(sp_SeasonSaveFileName) extern const char *uvria_sp_SeasonSaveFileName;
UVRIA_JOGO(sp_SeasonSaveFileNameTemp) extern const char *uvria_sp_SeasonSaveFileNameTemp;
UVRIA_JOGO(dado_007de460) extern char uvria_nome_do_save[256];
UVRIA_JOGO(dado_007de360) extern char uvria_nome_do_save_temporario[256];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int diretorio);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *caminho);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN7CSeason12FreePointersEv) extern void uvria_CSeason_FreePointers(void);
UVRIA_JOGO(_ZN7CSeason15NullAllPointersEv) extern void uvria_CSeason_NullAllPointers(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_partida(uint32_t jogos);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, ...);
UVRIA_JOGO(_ZN7CSeason19JobOfferIsValidTeamEi9ESeasonIDi) extern bool uvria_CSeason_JobOfferIsValidTeam(uvria_Temporada_16 *este, int32_t atual, int32_t temporada, int32_t candidato);
UVRIA_JOGO(_ZN7CSeason16GenerateJobOfferEv) extern void uvria_CSeason_GenerateJobOffer(void);
UVRIA_JOGO(_ZN7CSeason9ChangeJobEi9ESeasonIDi9CDateInfoi) extern void uvria_CSeason_ChangeJob(int32_t semana, int32_t temporada, int32_t time, uvria_CDateInfo data, int32_t temporadas);
UVRIA_JOGO(_ZN15CSeasonScheduleD1Ev) extern uvria_CSeasonSchedule *uvria_CSeasonSchedule_destroi(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfoD1Ev) extern uvria_CSeasonMonthlyInfo *uvria_CSeasonMonthlyInfo_destroi(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagementC1ERKS_) extern uvria_CTeamManagement *uvria_CTeamManagement_cria_copia(uvria_CTeamManagement *este, const uvria_CTeamManagement *outra);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, uvria_Temporada_16 *temporada, void *personalizado, uvria_Ficha_16 *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement13GetBestPlayerER11TPlayerInfoii) extern void uvria_CTeamManagement_GetBestPlayer(uvria_CTeamManagement *este, uvria_Ficha_16 *sai, int32_t a, int32_t b);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoDoJogador_16 *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int uvria_CTeamLineup_GetID(const uvria_CTeamLineup *este, int32_t lugar);
UVRIA_JOGO(_ZN11CTournamentC1Eb13ETournamentIDibbb) extern uvria_CTournament *uvria_CTournament_cria(uvria_CTournament *este, bool liga, int32_t id, int32_t time, bool joga, bool estatistica, bool completo);
UVRIA_JOGO(_ZN11CTournamentD2Ev) extern uvria_CTournament *uvria_CTournament_destroi(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament5ResetEv) extern void uvria_CTournament_Reset(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament8GetStatsEv) extern const uvria_EstatDoTime_16 *uvria_CTournament_GetStats(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern uvria_EstatDoTime_16 *uvria_CTournament_GetTeamStats(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament27GetRoundStringFromCupFinishE10ECupFinishb) extern const uvria_letra *uvria_CTournament_GetRoundStringFromCupFinish(uvria_CTournament *este, int32_t fase, bool curto);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(uvria_CTournament *este, uvria_RodadaBasica_16 *sai);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ev) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_16 *este);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_16 *este);
UVRIA_JOGO(_ZN11CCompAgents14SetAgentSackedEv) extern void uvria_CCompAgents_SetAgentSacked(uvria_CCompAgents_16 *este);
UVRIA_JOGO(_ZN12CClubHistory11SetClubInfoEiP18TSeasonStadiumInfo) extern void uvria_CClubHistory_SetClubInfo(uvria_CClubHistory_16 *este, int32_t time, uvria_EstadioTemporada *estadio);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_EstadioTemporada *este, uvria_ConfigDoEstadio_16 *config, bool futuro);
UVRIA_JOGO(_ZN7CGfxEnv29GetOrientedSectionFromSectionE15EStadiumSectioni) extern int uvria_CGfxEnv_GetOrientedSectionFromSection(int secao, int graus);
UVRIA_JOGO(_ZN18CPlayerDevelopment15GetPlayerDeltasEi) extern uvria_Evolucao_16 *uvria_CPlayerDevelopment_GetPlayerDeltas(int32_t jogador);
UVRIA_JOGO(_ZN18CPlayerDevelopment6DeleteE9ESaveSlot) extern void uvria_CPlayerDevelopment_Delete(int32_t vaga);
UVRIA_JOGO(_ZN11CMatchSetup9MatchKillEv) extern void uvria_CMatchSetup_MatchKill(void);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_Z19FESU_GetMonthString6EMonth) extern const uvria_letra *uvria_FESU_GetMonthString(int32_t mes);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, const uvria_Ficha_16 *jogador, float largura);
UVRIA_JOGO(_Z29MCU_GetEndOfTheYearEmailMonth9ESeasonID) extern int32_t uvria_MCU_GetEndOfTheYearEmailMonth(int32_t temporada);
UVRIA_JOGO(_Z25MCU_GetSeasonPlayerRatingP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetSeasonPlayerRating(uvria_EstatDoJogador_16 *jogador);
UVRIA_JOGO(_Z26MCU_GetMonthlyPlayerRatingP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetMonthlyPlayerRating(uvria_EstatDoJogador_16 *jogador);
UVRIA_JOGO(_Z29MCU_InsertionSortSeasonRatingP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortSeasonRating(uvria_EstatDoJogador_16 *jogadores, int32_t total, int32_t (*nota)(uvria_EstatDoJogador_16 *));
UVRIA_JOGO(_Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_EstatDoJogador_16 *jogadores, int32_t total, int32_t (*nota)(uvria_EstatDoJogador_16 *));
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_Z21MCU_GetCustomLeagueID13ETournamentID) extern int32_t uvria_MCU_GetCustomLeagueID(int32_t torneio);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase15DeleteLinksFileE9ESaveSlot) extern void uvria_CDataBase_DeleteLinksFile(int32_t vaga);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uvria_DadosNoTime_16 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t id, uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern int32_t uvria_CDataBase_AddPlayer(uvria_Ficha_16 *jogador, int32_t destino, int32_t origem, uvria_DadosNoTime_16 dados, bool tira, bool grava, bool a, int32_t b, bool c);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_Elenco_16 *uvria_CDataBase_GetTeamLink(int32_t time, uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase12GetTeamCountEv) extern int32_t uvria_CDataBase_GetTeamCount(void);
UVRIA_JOGO(_ZN9CDataBase7GetTeamEi) extern uvria_Time_16 *uvria_CDataBase_GetTeam(int32_t indice);
UVRIA_JOGO(_ZN11CTournamentC1Ev) extern uvria_CTournament *uvria_CTournament_cria_vazio(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament15ChangeDomLeagueEb13ETournamentIDibbi) extern void uvria_CTournament_ChangeDomLeague(uvria_CTournament *este, bool liga, int32_t id, int32_t time, bool a, bool b, int32_t total);
UVRIA_JOGO(_ZN11CTournament18ClearStartingTeamsEv) extern void uvria_CTournament_ClearStartingTeams(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16SetStartingTeamsEPthibP19TTournamentTeamStathb) extern void uvria_CTournament_SetStartingTeams(uvria_CTournament *este, const uint16_t *times, uint8_t total, int32_t time, bool joga, const uvria_EstatDoTime_16 *estatisticas, uint8_t quantas, bool a);
UVRIA_JOGO(_ZN11CTournament23GetRoundStringFromRoundEib) extern const uvria_letra *uvria_CTournament_GetRoundStringFromRound(uvria_CTournament *este, int32_t rodada, bool curto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament9GetWinnerEv) extern int32_t uvria_CTournament_GetWinner(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasDaLiga_16 *uvria_CTournament_GetRules(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern const uvria_Rodada_16 *uvria_CTournament_GetPrevRoundInfo(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_LinhaDaTabela_16 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_CLeagueTable *este, int32_t lugar);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CLeagueTable *este, int32_t grupo);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern const uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern const uvria_TTurnInfo *uvria_CSeasonSchedule_GetTurnInfo(const uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(MC_tCurrentRoundUserScores) extern uvria_RodadaBasica_16 uvria_MC_tCurrentRoundUserScores;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern const uvria_PlacarDoUsuario_16 *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv) extern int32_t uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(uvria_SuspensoesTemporada *este);
UVRIA_JOGO(_ZN7CSeason18GetTurnTeamFixtureEiiRiS0_S0_) extern bool uvria_CSeason_GetTurnTeamFixture(int32_t time, int32_t turno, int32_t *indice, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN7CSeason4SackEv) extern bool uvria_CSeason_Sack(void);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern int32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_ZN7CSeason12GetStartYearEv) extern int32_t uvria_CSeason_GetStartYear(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason22IsSeasonObjectiveValidE16ESeasonObjectivei) extern bool uvria_CSeason_IsSeasonObjectiveValid(int32_t tipo, int32_t lugar);
UVRIA_JOGO(_ZN7CSeason25GetDataForSeasonObjectiveE16ESeasonObjective) extern int32_t uvria_CSeason_GetDataForSeasonObjective(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason23IsMonthlyObjectiveValidE17EMonthlyObjectivei) extern bool uvria_CSeason_IsMonthlyObjectiveValid(int32_t tipo, int32_t lugar);
UVRIA_JOGO(_ZN7CSeason26GetDataForMonthlyObjectiveE17EMonthlyObjective21EMonthlyObjectiveType) extern int32_t uvria_CSeason_GetDataForMonthlyObjective(int32_t tipo, int32_t lugar);
UVRIA_JOGO(_ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb) extern void uvria_CSeason_CheckMonthlyObjectivesComplete(bool fim_do_mes, bool avisar, bool salvar);
UVRIA_JOGO(_ZN7CSeason22ResetMontlyCleanSheetsEv) extern void uvria_CSeason_ResetMontlyCleanSheets(void);
UVRIA_JOGO(_ZN7CSeason18GetCurMonthHasGameERiRb) extern bool uvria_CSeason_GetCurMonthHasGame(int32_t *quantos, bool *oficial);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a, const char *nome);
UVRIA_JOGO(_ZN7CSeason11NewTransferEiiiib) extern void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar);
UVRIA_JOGO(_ZN10CTransfers15CanRemovePlayerEiP11TPlayerInfo) extern int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, const uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN14CFEEmailReader23DeletePlayerOfferEmailsEii) extern void uvria_CFEEmailReader_DeletePlayerOfferEmails(int32_t jogador, int32_t time);
UVRIA_JOGO(_ZN12CCompFinance8AddMoneyE11EIncomeTypeib) extern void uvria_CCompFinance_AddMoney(uvria_CCompFinance *este, int32_t tipo, int32_t valor, bool transacao);
UVRIA_JOGO(_ZN10CFEEffects20InitParticleFountainEff11EFEParticlei) extern void uvria_CFEEffects_InitParticleFountain(float x, float y, int32_t particula, int32_t quantas);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13IsTeamClassicEi) extern bool uvria_CDataBase_IsTeamClassic(int32_t time);
UVRIA_JOGO(_Z21MCU_MatchTypeHasGames18EScheduleMatchType) extern bool uvria_MCU_MatchTypeHasGames(uint32_t jogos);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z17MCU_GetIsCupMatch18EScheduleMatchType) extern bool uvria_MCU_GetIsCupMatch(uint32_t jogos);
UVRIA_JOGO(_Z18MCU_GetEmailSender16ETournamentIndex) extern int32_t uvria_MCU_GetEmailSender(int32_t torneio);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t torneio, bool curto);
UVRIA_JOGO(_Z27FESU_GetSeasonCountryString9ESeasonID) extern const uvria_letra *uvria_FESU_GetSeasonCountryString(int32_t temporada);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_ENERGIA_CHEIA_16 = 37500, UVRIA_ENERGIA_LESAO_16 = 18374 };
/* TEmailData… de um jogador: a ficha e a mensagem */
typedef struct { uvria_Ficha_16 jogador; uvria_letra texto[256]; } uvria_EmailDoJogador_16;

int32_t uvria_CSeason_FindFriendlyOpponent(uvria_Temporada_16 *este, int32_t qual);
void uvria_CSeason_ValidateLeagueTree(uvria_Temporada_16 *este, int32_t temporada);
void uvria_CSeason_FindReplacementLeagueTreeTeam(uvria_Temporada_16 *este, int32_t temporada, int32_t time);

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
/* o torneio que o time do usuário joga neste ano do ciclo de quatro; -1 = nenhum */
static int32_t uvria_torneio_do_ano(const uvria_Temporada_16 *este, int32_t qual)
{
    int32_t divisao = uvria_divisao_do_usuario();
    if (divisao < 0) return -1;
    return uvria_MC_tSeasonInfo[este->temporada].torneios[divisao][(T->temporadas + T->ano_inicial) & 3][qual];
}
static uvria_CTournament *uvria_novo_torneio(const uvria_Temporada_16 *este, bool liga, int32_t id, bool joga, bool completo)
{
    return uvria_CTournament_cria(uvria_novo(sizeof(uvria_CTournament), 0, 0), liga, id, este->time_do_usuario, joga, T->premios_mensais, completo);
}
static const char *uvria_monta_nome_do_save(int32_t vaga, bool temporario)
{
    char *nome = temporario ? uvria_nome_do_save_temporario : uvria_nome_do_save;
    snprintf(nome, 256, temporario ? uvria_sp_SeasonSaveFileNameTemp : uvria_sp_SeasonSaveFileName, vaga);
    return nome;
}
static bool uvria_existe_save(int32_t vaga)
{
    for (int temporario = 0; temporario < 2; temporario++) {
        const char *nome = uvria_monta_nome_do_save(vaga, temporario);
        uvria_SYSCORE_SetGameDirectory(2);
        if (uvria_CXGSFileSystem_FileExists(nome)) return true;
    }
    return false;
}
static const uvria_letra *uvria_nome_do_setor(int32_t setor)
{
    static const uint16_t uvria_textos[8] = {0xaba, 0xab5, 0xabb, 0xab7, 0xab9, 0xab4, 0xab8, 0xab6};
    return uvria_FTSstring(uvria_textos[setor]);
}
/* o nome depende da rotação do estádio */
static uvria_letra *uvria_copia_nome_do_setor(int32_t setor)
{
    uvria_ConfigDoEstadio_16 config;
    uvria_TSeasonStadiumInfo_GetEnvConfig(&T->estadio, &config, false);
    uvria_xstrlcpy(uvria_sTmpName, uvria_nome_do_setor(uvria_CGfxEnv_GetOrientedSectionFromSection(setor, config.graus)), UVRIA_CABEM(uvria_sTmpName));
    return uvria_sTmpName;
}

/* _ZN7CSeason17GetLeagueTreeInfoE9ESeasonID @00330624 */
uvria_ArvoreLigas *uvria_CSeason_GetLeagueTreeInfo(int32_t temporada)
{
    return &T->arvores[temporada];
}

/* _ZN7CSeason15GetMessageShownEi @0033bc98 */
bool uvria_CSeason_GetMessageShown(int32_t mensagem)
{
    return T->mensagem_vista[mensagem];
}

/* _ZN7CSeason14SetManagerNameEPKw @00334258 */
void uvria_CSeason_SetManagerName(const uvria_letra *nome)
{
    uvria_xstrlcpy(T->nome_tecnico, nome, UVRIA_CABEM(T->nome_tecnico));
}

/* _ZN7CSeason21GetUserMatchScoreInfoEi @003365ec */
uvria_PlacarDoTurno_16 *uvria_CSeason_GetUserMatchScoreInfo(int32_t turno)
{
    return &T->placares[turno];
}

/* _ZN7CSeason18GetSeasonObjectiveEi @00345090 */
uvria_TObjetivoCarreira *uvria_CSeason_GetSeasonObjective(int32_t qual)
{
    return &T->objetivos.itens[qual];
}

/* _ZN7CSeason19GetMonthlyObjectiveEi @003463c0 */
uvria_TObjetivoCarreira *uvria_CSeason_GetMonthlyObjective(int32_t qual)
{
    return &T->objetivos_mensais.itens[qual];
}

/* _ZN7CSeason19GetFriendlyOpponentEiRiRb @00335ba8 */
void uvria_CSeason_GetFriendlyOpponent(int32_t qual, int32_t *time, bool *em_casa)
{
    *time = T->amistosos[qual];
    *em_casa = T->amistoso_em_casa[qual];
}

/* _ZN7CSeason32GetSpecificTournamentRoundStringE18EScheduleMatchType10ECupFinishb @0032bab4 */
const uvria_letra *uvria_CSeason_GetSpecificTournamentRoundString_partida(uint32_t jogos, int32_t fase, bool curto)
{
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament_partida(jogos);
    uvria_xsnprintf(uvria_sSeasonRoundString, UVRIA_CABEM(uvria_sSeasonRoundString), u"%s", uvria_CTournament_GetRoundStringFromCupFinish(torneio, fase, curto));
    return uvria_sSeasonRoundString;
}

/* _ZN7CSeason11GetFileNameEib @00320398 */
const char *uvria_CSeason_GetFileName(int32_t vaga, bool temporario)
{
    return uvria_monta_nome_do_save(vaga, temporario);
}

/* _ZN7CSeason8ShutdownEb @0031fc5c : guarda: temporada que não existe */
void uvria_CSeason_Shutdown(bool tudo)
{
    uvria_CSeason_FreePointers();
    if (!T) return;
    if (!tudo) {
        memset(T, 0, sizeof *T);
        return;
    }
    uvria_Temporada_16 *t = T;
    uvria_CSeason_FreePointers();
    uvria_CTeamManagement_destroi(&t->gestao);
    uvria_CSeasonMonthlyInfo_destroi(&t->resumo_mensal);
    uvria_CSeasonSchedule_destroi(&t->calendario);
    uvria_apaga(t);
    T = NULL;
}

/* _ZN7CSeason10SaveExistsE9ESaveSlot @0032ab64 */
bool uvria_CSeason_SaveExists(int32_t vaga)
{
    return uvria_existe_save(vaga);
}

/* _ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi @0032232c : sem o modo carreira, vale a divisão avulsa. Guarda: temporada que não existe */
int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t temporada, int32_t time)
{
    if (!T) return -1;
    if (!T->modo_tecnico) return (uint16_t)T->arvore_avulsa;
    return uvria_divisao_na_arvore(&T->arvores[temporada], time);
}

/* _ZN7CSeason21GetStadiumSectionNameE15EStadiumSection @003368a8 */
const uvria_letra *uvria_CSeason_GetStadiumSectionName(int32_t setor)
{
    return uvria_copia_nome_do_setor(setor);
}

/* _ZN7CSeason13AnySavesExistEb @0032ac04 : a vaga 1 é a da carreira ativa; 2 a 9 são as outras. Ela confere todas, mesmo depois de achar. Morto: não ter vaga nenhuma para conferir */
bool uvria_CSeason_AnySavesExist(bool so_ativo)
{
    bool existe = false;
    for (int vaga = so_ativo ? 1 : 2; vaga < (so_ativo ? 2 : 10); vaga++) existe |= uvria_existe_save(vaga);
    return existe;
}

/* _ZN7CSeason20FindFriendlyOpponentEi @00335a98 : o primeiro amistoso é contra o 4º ou o 5º da lista, o segundo, contra um dos 2 primeiros. Defeito da original: do terceiro em diante ela lê a vaga antes da lista, onde está o próprio número do amistoso */
int32_t uvria_CSeason_FindFriendlyOpponent(uvria_Temporada_16 *este, int32_t qual)
{
    int32_t de = qual == 0 ? 3 : 0, quantos = qual > 1 || qual < 0 ? 0 : 2;
    for (;;) {
        const uvria_ArvoreLigas *a = &este->arvores[T->arvore_amistosos];
        int32_t times[48], total = a->contagens[0] < 48 ? a->contagens[0] : 48;
        for (int i = 0; i < total; i++) times[i] = a->times[0][i];
        uvria_MCU_InsertionSortTeamRating(times, total, uvria_CDataBase_GetTeamRating);
        int32_t sorteado = uvria_XSYS_Random(quantos), time = quantos ? times[de + sorteado] : qual;
        bool repetido = time == este->time_do_usuario;
        for (int i = 0; i < este->total_amistosos; i++) repetido |= este->amistosos[i] == time;
        if (!repetido) return time;
    }
}

/* _ZN7CSeason6DeleteE9ESaveSlotb @00320268 : -1 = a vaga da carreira aberta */
void uvria_CSeason_Delete(int32_t vaga, bool fecha)
{
    if (vaga == -1) vaga = T->slot;
    uvria_SYSCORE_SetGameDirectory(2);
    if (fecha) {
        uvria_CSeason_FreePointers();
        memset(T, 0, sizeof *T);
    }
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if (docs) {
        docs->vt->Delete(docs, uvria_monta_nome_do_save(vaga, false));
        docs->vt->Delete(docs, uvria_monta_nome_do_save(vaga, true));
    }
    uvria_CDataBase_DeleteLinksFile(vaga);
    uvria_CPlayerDevelopment_Delete(vaga);
    uvria_SYSCORE_SetGameDirectory(0);
    uvria_CMatchSetup_MatchKill();
}

/* _ZN7CSeason21JobOfferFindValidTeamEi9ESeasonIDiiiR13TJobOfferInfo @0033789c : sorteia até achar um time da liga com nota na faixa. Guarda: liga vazia */
void uvria_CSeason_JobOfferFindValidTeam(uvria_Temporada_16 *este, int32_t atual, int32_t temporada, int32_t liga, int32_t minima, int32_t maxima, uvria_OfertaDeEmprego_16 *oferta)
{
    const uvria_ArvoreLigas *a = &este->arvores[temporada];
    if (!a->contagens[liga]) return;
    int32_t time, nota;
    bool serve;
    do {
        time = a->times[liga][uvria_XSYS_Random(a->contagens[liga])];
        serve = uvria_CSeason_JobOfferIsValidTeam(este, atual, temporada, time);
        nota = uvria_CDataBase_GetTeamRating(time);
    } while (!serve || nota < minima || nota > maxima);
    oferta->semana = T->semente;
    oferta->time = time;
    oferta->temporada = temporada;
    oferta->liga = a->ligas[liga];
}

/* _ZN7CSeason10HealPlayerEP11TPlayerInfoP18TSeasonPlayerState @003322a4 */
void uvria_CSeason_HealPlayer(uvria_Ficha_16 *jogador, uvria_EstadoDoJogador_16 *estado)
{
    jogador->condicao = UVRIA_ENERGIA_CHEIA_16;
    estado->lesao = 0;
    estado->energia = UVRIA_ENERGIA_CHEIA_16;
    if (T && T->modo_tecnico)
        for (int i = 0; i < 32; i++)
            if (uvria_CSeason_ms_tPlayers[i].id == jogador->id) {
                uvria_CSeason_ms_tPlayers[i].condicao = UVRIA_ENERGIA_CHEIA_16;
                uvria_EstadoDoJogador_16 *guardado = uvria_CTeamManagement_GetSeasonPlayerStateByID(&T->gestao, jogador->id);
                if (guardado) {
                    guardado->lesao = 0;
                    guardado->energia = UVRIA_ENERGIA_CHEIA_16;
                }
                break;
            }
    uvria_letra assunto[256], texto[512];
    uvria_EmailDoJogador_16 email;
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), uvria_FTSstring(0x988), jogador->nomes[1]);
    uvria_xsnprintf(texto, UVRIA_CABEM(texto), uvria_FTSstring(0x797), jogador->nomes[1]);
    uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), u"%s", texto);
    email.jogador = *jogador;
    uvria_CSeason_NewEmail(2, 0x11, 0, assunto, &email);
}

/* _ZN7CSeason22SwitchClubAfterSackingEv @0033c454 : demitido, o técnico vai para o clube da oferta. Guarda: sem nome, o texto sai sem ele. Morto: temporada que não existe, porque a original já leu dela */
void uvria_CSeason_SwitchClubAfterSacking(void)
{
    uvria_letra texto[256];
    uvria_xsprintf_c(texto, "%i", T->time_do_usuario);
    uvria_FootballAnalytics_LogEvent_valor(0x4a, false, texto, uvria_aEvents[0x4a]);
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    int32_t temporadas = T->temporadas, antigo = T->time_do_usuario;
    uvria_CCompAgents_SetAgentSacked(T->modo_tecnico ? T->agentes : NULL);
    uvria_CSeason_GenerateJobOffer();
    uvria_CSeason_ChangeJob(uvria_oferta.semana, uvria_oferta.temporada, uvria_oferta.time, uvria_oferta.data, temporadas);
    uvria_CSeason_NewEmail(10, 0xf, 1, uvria_FTSstring(0x7e3), &antigo);
    uvria_xsnprintf(texto, UVRIA_CABEM(texto), uvria_FTSstring(0x90d), T->nome_tecnico[0] ? T->nome_tecnico : NULL);
    uvria_CSeason_NewEmail(0, 0xf, 0, uvria_FTSstring(0x90e), texto);
    uvria_FE_SetFlowStep(8);
    uvria_FE_FlowForward();
}

/* _ZN7CSeason12InjurePlayerEP11TPlayerInfoP18TSeasonPlayerState @00332144 : quem já está machucado não piora */
void uvria_CSeason_InjurePlayer(uvria_Ficha_16 *jogador, uvria_EstadoDoJogador_16 *estado)
{
    /* chance acumulada em 100, semanas de lesão e nome dela */
    static const struct { uint8_t ate, minimo, maximo; uint16_t texto; } uvria_lesoes[11] = {
        {1, 1, 2, 0x78b}, {13, 1, 2, 0x784}, {25, 1, 2, 0x789}, {37, 1, 3, 0x781}, {49, 2, 4, 0x786}, {58, 2, 4, 0x783},
        {67, 2, 4, 0x788}, {76, 3, 5, 0x782}, {85, 4, 8, 0x785}, {91, 8, 10, 0x78a}, {100, 15, 20, 0x787}};
    int32_t sorte = uvria_XSYS_Random(100), qual = 0;
    while (qual < 10 && sorte >= uvria_lesoes[qual].ate) qual++;
    if (estado->lesao) return;
    int32_t minimo = uvria_lesoes[qual].minimo, maximo = uvria_lesoes[qual].maximo;
    estado->lesao = uvria_XSYS_Random(maximo - minimo) + minimo;
    jogador->condicao = UVRIA_ENERGIA_LESAO_16;
    estado->energia = UVRIA_ENERGIA_LESAO_16;
    uvria_letra texto[256], assunto[256];
    const uvria_letra *formato = uvria_FTSstring(0x780);
    uvria_xsnprintf(texto, UVRIA_CABEM(texto), formato, jogador->nomes[1], uvria_FTSstring(uvria_lesoes[qual].texto), minimo, maximo);
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), uvria_FTSstring(0x78c), jogador->nomes[1]);
    uvria_EmailDoJogador_16 email;
    email.jogador = *jogador;
    uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), u"%s", texto);
    uvria_CSeason_NewEmail(2, 0x11, 0, assunto, &email);
}

/* _ZN7CSeason17StartStadiumBuildE15EStadiumSectioni @0033696c */
void uvria_CSeason_StartStadiumBuild(int32_t setor, int32_t semanas)
{
    struct { int32_t setor; uvria_letra texto[512]; } email;
    uvria_letra assunto[256];
    T->obras[setor] = semanas;
    const uvria_letra *formato = uvria_FTSstring(0xab0);
    uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, uvria_copia_nome_do_setor(setor), semanas);
    email.setor = setor;
    const uvria_letra *titulo = uvria_FTSstring(0xaaf);
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), u"%s - %s", titulo, uvria_copia_nome_do_setor(setor));
    uvria_CSeason_NewEmail(0x12, 0x10, 0, assunto, &email);
}

/* _ZN7CSeason27StadiumConstructionCompleteEv @0033661c : o texto fala do setor como ele é, e o assunto, como aparece com o estádio girado */
void uvria_CSeason_StadiumConstructionComplete(void)
{
    for (int i = 0; i < 8; i++) {
        if (T->obras[i]) continue;
        T->obras[i] = -1;
        uvria_letra assunto[256], texto[512];
        const uvria_letra *formato = uvria_FTSstring(0xabc);
        uvria_xsnprintf(texto, UVRIA_CABEM(texto), formato, uvria_nome_do_setor(i));
        formato = uvria_FTSstring(0xabf);
        uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), formato, uvria_copia_nome_do_setor(i));
        uvria_CSeason_NewEmail(0, 0x10, 0, assunto, texto);
    }
    uvria_CClubHistory_SetClubInfo(T->historico_clubes, T->time_do_usuario, &T->estadio);
}

/* _ZN7CSeason23CalculateClubOfTheMonthEv @00332f60 : o líder da liga, com os três melhores jogadores */
void uvria_CSeason_CalculateClubOfTheMonth(void)
{
    const uvria_EstatDoTime_16 *e = uvria_CTournament_GetStats(T->torneios[UVRIA_LIGA_16]);
    int32_t lider = -1, pontos = -1;
    for (int i = 0; i < uvria_CTournament_GetNumStartingTeams(T->torneios[UVRIA_LIGA_16]); i++)
        if (e[i].pontos > pontos) {
            pontos = e[i].pontos;
            lider = e[i].time;
        }
    struct { int32_t time; uvria_Ficha_16 melhores[3]; uvria_letra texto[256]; } email;
    uvria_CDateInfo hoje = uvria_CSeasonSchedule_GetCurrentDate(&T->calendario);
    const uvria_letra *formato = uvria_FTSstring(0x82b), *mes = uvria_FESU_GetMonthString(hoje.mes);
    uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, mes, uvria_CDataBase_GetTeamName(lider, 2, true, -1));
    email.time = lider;
    uvria_CTeamManagement gestao;
    uvria_CTeamManagement_cria(&gestao);
    uvria_CTeamManagement_SetDefaults(&gestao, lider, 0, NULL, NULL, NULL);
    for (int i = 0; i < 3; i++) uvria_CTeamManagement_GetBestPlayer(&gestao, &email.melhores[i], -1, i);
    uvria_CSeason_NewEmail(3, 1, 0, uvria_FTSstring(0x82a), &email);
    uvria_CTeamManagement_destroi(&gestao);
}

/* _ZN7CSeason12ProcessLoansEv @0032bd6c : fim dos empréstimos: cada um volta ao dono */
void uvria_CSeason_ProcessLoans(void)
{
    uvria_CTeamManagement *gestao = &T->gestao;
    uvria_CTeamLineup *elenco = uvria_CTeamManagement_GetLineup(gestao);
    int32_t total = uvria_CTeamLineup_GetNumPlayers(elenco);
    for (int i = 0; i < total; i++) {
        int32_t id = uvria_CTeamLineup_GetID(elenco, i);
        const uvria_EstadoDoJogador_16 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao, uvria_CTeamLineup_GetID(elenco, i));
        uvria_Ficha_16 jogador;
        if (!estado->emprestado || !uvria_CDataBase_GetPlayerInfo(&jogador, id, -2, true, NULL, -1)) continue;
        uvria_DadosNoTime_16 dados = *uvria_CDataBase_GetTeamSpecificData(T->time_do_usuario, id, NULL, 0);
        uvria_CDataBase_AddPlayer(&jogador, estado->dono, T->time_do_usuario, dados, true, true, false, -1, false);
        uvria_letra nome[256], texto[256];
        const uvria_letra *formato = uvria_FTSstring(0xa81), *quem = uvria_FESU_GetPlayerName(nome, &jogador, 256.0f);
        uvria_xsnprintf(texto, UVRIA_CABEM(texto), formato, quem, uvria_CDataBase_GetTeamName(estado->dono, 2, true, -1));
        uvria_CSeason_NewEmail(0, 0x10, 0, uvria_FTSstring(0xa82), texto);
        i--;
        total--;
    }
}

/* _ZN7CSeason25CalculatePlayerOfTheMonthEv @00333104 : no último mês é o jogador do ano; nos outros, às vezes o segundo melhor */
void uvria_CSeason_CalculatePlayerOfTheMonth(uvria_Temporada_16 *este)
{
    uvria_CDateInfo hoje = uvria_CSeasonSchedule_GetCurrentDate(&T->calendario);
    bool do_ano = hoje.mes == uvria_MCU_GetEndOfTheYearEmailMonth(T->temporada);
    uvria_EstatDoJogador_16 jogadores[32];
    memcpy(jogadores, uvria_CTournament_GetTeamStats(este->torneios[UVRIA_LIGA_16], T->time_do_usuario)->jogadores, sizeof jogadores);
    const uvria_letra *assunto;
    int32_t escolhido = 0;
    if (do_ano) {
        uvria_MCU_InsertionSortSeasonRating(jogadores, 32, uvria_MCU_GetSeasonPlayerRating);
        assunto = uvria_FTSstring(0x837);
    } else {
        uvria_MCU_InsertionSortTTournamentPlayerStat(jogadores, 32, uvria_MCU_GetMonthlyPlayerRating);
        assunto = uvria_FTSstring(0x832);
        escolhido = uvria_XSYS_Random(3) > 1;
    }
    uvria_Ficha_16 jogador;
    if (!uvria_CDataBase_GetPlayerInfo(&jogador, jogadores[escolhido].id, -2, true, NULL, -1)) return;
    uvria_EmailDoJogador_16 email;
    email.jogador = jogador;
    uvria_letra nome[256];
    const uvria_letra *formato = uvria_FTSstring(do_ano ? 0x836 : 0x833), *quem = uvria_FESU_GetPlayerName(nome, &jogador, 300.0f);
    if (do_ano) uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, quem);
    else uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, quem, uvria_FESU_GetMonthString(hoje.mes));
    uvria_CSeason_NewEmail(2, 0x10, 0, assunto, &email);
}

/* _ZN7CSeason25SetupNextSeasonQualLeagueEv @003301b4 : guarda: time fora das ligas. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextSeasonQualLeague(uvria_Temporada_16 *este)
{
    uvria_CTournament **t = &este->torneios[UVRIA_ELIMINATORIAS_16];
    int32_t id = uvria_torneio_do_ano(este, UVRIA_ELIMINATORIAS_16);
    if (id == -1) *t = NULL;
    else if (*t) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, true, id, (este->competicoes_atuais & 0x2000) != 0, true);
}

/* _ZN7CSeason16LoadFileInfoOnlyE9ESaveSlot @0032ae00 : lê só a temporada, sem o que ela aponta; o andamento da carga fica como estava */
bool uvria_CSeason_LoadFileInfoOnly(int32_t vaga)
{
    if (T->slot == vaga) return true;
    uvria_CXGSFile *f = NULL;
    for (int temporario = 0; temporario < 2 && !f; temporario++) {
        const char *nome = uvria_monta_nome_do_save(vaga, temporario);
        uvria_SYSCORE_SetGameDirectory(2);
        f = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
        if (f && !f->vt->aberto(f)) {
            f->vt->destroi_e_apaga(f);
            f = NULL;
        }
    }
    if (!f) return false;
    uvria_CSeason_FreePointers();
    uvria_TCargaTemporada carga = T->carga;
    f->vt->Read(f, T, sizeof *T);
    T->carga = carga;
    uvria_CSeason_NullAllPointers();
    f->vt->destroi_e_apaga(f);
    return true;
}

/* _ZN7CSeason21SetupNextSeasonDomCupEv @0032f2fc : guarda: time fora das ligas. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextSeasonDomCup(uvria_Temporada_16 *este)
{
    uvria_CTournament **t = &este->torneios[UVRIA_COPA_16];
    if (!*t) return;
    int32_t id = uvria_torneio_do_ano(este, UVRIA_COPA_16);
    bool joga = (este->competicoes_atuais & 2) != 0;
    if (!joga && id == -1) {
        *t = NULL;
        return;
    }
    if (uvria_CTournament_DidTeamEnter(*t, T->time_do_usuario)) {
        uvria_CTournament_Reset(*t);
        return;
    }
    uvria_apaga(uvria_CTournament_destroi(*t));
    *t = uvria_novo_torneio(este, false, id, joga, true);
}

/* _ZN7CSeason30UpdateLeagueTreeWithUserLeagueE9ESeasonID @0032245c : os times da liga do usuário vêm do torneio em andamento. Guarda: time fora das ligas. Morto: árvore vazia, em que a original lê antes da tabela */
void uvria_CSeason_UpdateLeagueTreeWithUserLeague(uvria_Temporada_16 *este, int32_t temporada)
{
    uvria_ArvoreLigas *a = &este->arvores[temporada];
    for (int i = 0; i < a->quantas; i++) {
        if (uvria_divisao_do_usuario() < 0 || a->ligas[i] != uvria_torneio_do_ano(este, UVRIA_LIGA_16)) continue;
        uvria_RodadaBasica_16 rodada;
        uvria_TTournamentRoundInfoBasic_cria_vazia(&rodada);
        uvria_CTournament_GetCurRoundInfo(este->torneios[UVRIA_LIGA_16], &rodada);
        for (int j = 0, total = a->contagens[i]; j < total; j++) a->times[i][j] = rodada.times[j];
        uvria_TTournamentRoundInfoBasic_destroi(&rodada);
    }
    uvria_CSeason_ValidateLeagueTree(este, temporada);
}

/* _ZN7CSeason20ConvertToNetworkInfoEi @0033c1b0 : o time do usuário no formato da partida em rede */
void uvria_CSeason_ConvertToNetworkInfo(int32_t lado)
{
    uvria_TimeEmRede_16 *r = &uvria_XNET_cTeams[lado];
    int32_t time = T->time_do_usuario;
    const uvria_Elenco_16 *e = uvria_CDataBase_GetTeamLink(time, NULL, 0);
    const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(time);
    r->time = time;
    r->total = e->total;
    r->nota = t->nota;
    uvria_CTeamManagement copia;
    uvria_Ficha_16 f;
    for (int i = 0; i < r->total; i++) {
        if (!uvria_CDataBase_GetPlayerInfo(&f, e->ids[i], time, true, NULL, -1)) continue;
        r->jogadores[i].id = f.id;
        for (int n = 0; n < 2; n++) uvria_xstrlcpy(r->jogadores[i].nomes[n], f.nomes[n], UVRIA_CABEM(f.nomes[n]));
        const uvria_Evolucao_16 *d = uvria_CPlayerDevelopment_GetPlayerDeltas(e->ids[i]);
        r->dados[i] = e->dados[i];
        if (d) memcpy(&r->evolucao[i].forca, &d->forca, UVRIA_ATRIBUTOS_16);
        else memset(&r->evolucao[i].forca, 0, UVRIA_ATRIBUTOS_16);
        r->evolucao[i].desconhecido_0 = e->ids[i];
    }
    uvria_CTeamManagement_cria_copia(&copia, &T->gestao);
    r->gestao = copia;
    uvria_CTeamManagement_destroi(&copia);
}

static bool uvria_tem_liga(const int32_t *ligas, int32_t total, int32_t liga)
{
    for (int i = 0; i < total; i++)
        if (ligas[i] == liga) return true;
    return false;
}
/* o primeiro time destas ligas que não está em lugar nenhum da árvore; NULL se não sobra nenhum */
static const uvria_Time_16 *uvria_time_de_fora(const uvria_ArvoreLigas *a, const int32_t *ligas)
{
    for (int i = 0; i < uvria_CDataBase_GetTeamCount(); i++) {
        const uvria_Time_16 *t = uvria_CDataBase_GetTeam(i);
        if (uvria_tem_liga(ligas, a->quantas, t->liga) && uvria_divisao_na_arvore(a, t->id) < 0) return t;
    }
    return NULL;
}

/* _ZN7CSeason29FindReplacementLeagueTreeTeamE9ESeasonIDi @00330d08 : começa pela última divisão. Guarda: mais de três ligas. Morto: a cópia de quatro em quatro ligas */
void uvria_CSeason_FindReplacementLeagueTreeTeam(uvria_Temporada_16 *este, int32_t temporada, int32_t time)
{
    const uvria_ArvoreLigas *a = &este->arvores[temporada];
    if (a->quantas > 3) return;
    for (int i = a->quantas - 1; i >= 0; i--)
        for (int j = 0; j < a->contagens[i]; j++) {
            if (a->times[i][j] != time) continue;
            int32_t ligas[3] = {-1, -1, -1};
            for (int k = 0; k < a->quantas; k++) ligas[k] = uvria_MCU_GetCustomLeagueID(a->ligas[k]);
            const uvria_Time_16 *t = uvria_time_de_fora(a, ligas);
            if (!t) continue;
            a->times[i][j] = t->id;
            return;
        }
}

/* _ZN7CSeason18ValidateLeagueTreeE9ESeasonID @003303bc : todo time tem de aparecer uma vez só na árvore */
void uvria_CSeason_ValidateLeagueTree(uvria_Temporada_16 *este, int32_t temporada)
{
    const uvria_ArvoreLigas *a = &este->arvores[temporada];
    for (int i = 0; i < a->quantas; i++)
        for (int j = 0; j < a->contagens[i]; j++) {
            int32_t time = a->times[i][j], vezes = 0;
            for (int k = 0; k < a->quantas; k++)
                for (int m = 0; m < a->contagens[k]; m++) vezes += a->times[k][m] == time;
            if (vezes == 1) continue;
            uvria_letra texto[256];
            uvria_xsnprintf(texto, UVRIA_CABEM(texto), u"Season ID = %i", T->temporada);
            uvria_FootballAnalytics_LogEvent_valor(0x67, false, texto, uvria_aEvents[0x67]);
            uvria_CSeason_FindReplacementLeagueTreeTeam(este, temporada, time);
        }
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

/* _ZN7CSeason18GetNextUserFixtureER21TSeasonMatchScoreInfoPiP16ETournamentIndex @0033a1bc : o próximo jogo do usuário; o amistoso vem da lista de amistosos */
bool uvria_CSeason_GetNextUserFixture(uvria_PlacarDoTurno_16 *partida, int32_t *turno_da_partida, int32_t *torneio)
{
    for (int turno = uvria_CSeasonSchedule_GetCurrentTurn(&T->calendario); turno != UVRIA_TURNOS - 1; turno++) {
        int32_t indice = -1, casa = -2, fora = -2;
        uint32_t jogos = uvria_CSeasonSchedule_GetTurnInfo(&T->calendario, turno)->jogos;
        if (!uvria_MCU_MatchTypeHasGames(jogos) || !(T->competicoes_atuais & jogos)) continue;
        jogos = uvria_CSeasonSchedule_GetTurnInfo(&T->calendario, turno)->jogos;
        if (jogos & 0x1000) {
            int amistoso = -1;
            for (int i = 0; i <= turno; i++) amistoso += (uvria_CSeasonSchedule_GetTurnInfo(&T->calendario, i)->jogos & 0x1000) != 0;
            bool em_casa = T->amistoso_em_casa[amistoso];
            casa = em_casa ? T->time_do_usuario : T->amistosos[amistoso];
            fora = em_casa ? T->amistosos[amistoso] : T->time_do_usuario;
        } else {
            if (!uvria_CSeason_GetTurnTeamFixture(T->time_do_usuario, turno, &indice, &casa, &fora)) continue;
            const uvria_TTurnInfo *info = uvria_CSeasonSchedule_GetTurnInfo(&T->calendario, turno);
            jogos = info->jogos;
            if (info->desconhecido_4 == 2) {
                int32_t troca = casa;
                casa = fora;
                fora = troca;
            }
        }
        partida->casa = casa;
        partida->fora = fora;
        if (turno_da_partida) *turno_da_partida = turno;
        if (torneio) *torneio = uvria_MCU_GetTournamentIndex(jogos);
        return true;
    }
    return false;
}

/* _ZN7CSeason32GetSpecificTournamentRoundStringE16ETournamentIndexiib @0032b7b8 : "Quartas de final 1ª mão" */
const uvria_letra *uvria_CSeason_GetSpecificTournamentRoundString(int32_t torneio, int32_t turno, int32_t rodada, bool curto)
{
    const uvria_letra *fase = uvria_CTournament_GetRoundStringFromRound(uvria_torneio_do_indice(T, torneio), rodada, curto);
    const uvria_TTurnInfo *info = uvria_CSeasonSchedule_GetTurnInfo(&T->calendario, turno);
    int32_t mao = info->desconhecido_4;
    if (mao == 1 || mao == 2)
        uvria_xsnprintf(uvria_sSeasonRoundString, UVRIA_CABEM(uvria_sSeasonRoundString), u"%s %s", fase, uvria_FTSstring(mao == 2 ? 0xd2 : 0xd1));
    else
        uvria_xsnprintf(uvria_sSeasonRoundString, UVRIA_CABEM(uvria_sSeasonRoundString), u"%s", fase);
    return uvria_sSeasonRoundString;
}

/* _ZN7CSeason17SetupNextFriendlyEv @003229f8 : completa o torneio amistoso com times sorteados, sem seleções nem clássicos. Guarda: mais de 48 times. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextFriendly(uvria_Temporada_16 *este)
{
    uvria_CTournament **t = &este->torneios[UVRIA_AMISTOSO_16];
    int32_t id = uvria_torneio_do_ano(este, UVRIA_AMISTOSO_16);
    if (id == -1) return;
    if (*t) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, false, id, true, true);
    int32_t total = uvria_CTournament_GetNumStartingTeams(*t);
    uint16_t times[48];
    if (total > (int32_t)UVRIA_CABEM(times)) total = UVRIA_CABEM(times);
    bool em_casa = este->amistoso_em_casa[T->amistoso_atual];
    times[!em_casa] = T->time_do_usuario;
    times[em_casa] = este->amistosos[T->amistoso_atual];
    for (int i = 2; i < total; i++) {
        int32_t time;
        bool serve;
        do {
            time = uvria_CDataBase_GetTeam(uvria_XSYS_Random(uvria_CDataBase_GetTeamCount()))->id;
            serve = time != T->time_do_usuario;
            for (int j = 0; j < i; j++) serve &= times[j] != time;
        } while (!serve || uvria_CDataBase_IsTeamInternational(time) || uvria_CDataBase_IsTeamClassic(time));
        times[i] = time;
    }
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, true, NULL, 0, false);
}

/* _ZN7CSeason15SetFriendlyInfoEv @00322750 : sorteia os adversários dos amistosos e avisa por e-mail; as seleções também sorteiam o mando. Morto: o país 8 não está no sorteio */
void uvria_CSeason_SetFriendlyInfo(uvria_Temporada_16 *este)
{
    static const int32_t uvria_paises[6] = {0, 5, 4, 1, 2, 3};
    este->amistoso_atual = 0;
    este->total_amistosos = uvria_MC_tSeasonInfo[este->temporada].amistosos;
    for (int i = 0; i < este->total_amistosos; i++) {
        este->amistosos[i] = -2;
        este->amistoso_em_casa[i] = false;
    }
    do este->arvore_amistosos = uvria_paises[uvria_XSYS_Random(6)];
    while (este->arvore_amistosos == T->temporada);
    bool selecao = T->temporada >= 9 && T->temporada <= 18;
    for (int i = 0; i < este->total_amistosos; i++) {
        este->amistosos[i] = uvria_CSeason_FindFriendlyOpponent(este, i);
        este->amistoso_em_casa[i] = selecao && uvria_XSYS_Random(2) == 0;
    }
    if (selecao) return;
    struct { uvria_letra pais[256], jogo[256]; uint8_t total; int32_t times[15]; } email;
    const uvria_letra *pais = este->arvore_amistosos == 8 ? uvria_FTSstring(0x2f4) : uvria_FESU_GetSeasonCountryString(este->arvore_amistosos);
    uvria_xsnprintf(email.pais, UVRIA_CABEM(email.pais), uvria_FTSstring(0x7f5), pais);
    const uvria_letra *frase = uvria_FTSstring(0x9f9);
    const uvria_letra *time = uvria_CDataBase_GetTeamName(este->amistosos[1], 2, true, -1);
    uvria_xsnprintf(email.jogo, UVRIA_CABEM(email.jogo), frase, time, uvria_FTSstring(0x9f8));
    email.total = uvria_MC_tSeasonInfo[T->temporada].amistosos;
    for (int i = 0; i < email.total; i++) email.times[i] = este->amistosos[i];
    uvria_CSeason_NewEmail(1, 15, 0, uvria_FTSstring(0x7f4), &email);
}

/* o e-mail dos objetivos: os novos e os que acabaram de vencer */
typedef struct {
    bool da_temporada;
    uvria_QuadroDeObjetivos_16 novos, antigos, novos_do_mes, antigos_do_mes;
} uvria_EmailDeObjetivos_16;
static void uvria_poe_objetivo(uvria_QuadroDeObjetivos_16 *quadro, int32_t lugar, int32_t tipo, int32_t alvo)
{
    uvria_TObjetivoCarreira novo = {tipo, alvo, 0};
    quadro->itens[lugar] = novo;
}

/* _ZN7CSeason19SetSeasonObjectivesEv @00344164 : sorteia três objetivos válidos; seleção sem torneio no ano fica sem nenhum */
void uvria_CSeason_SetSeasonObjectives(void)
{
    if (uvria_CSeason_Sack()) return;
    uvria_EmailDeObjetivos_16 email;
    email.da_temporada = true;
    email.antigos = T->objetivos;
    memset(&T->objetivos, 0, sizeof T->objetivos);
    if (uvria_CSeason_GetIsInternational()) {
        int32_t ano = uvria_CSeason_GetCycleYearIndex(), temporada = uvria_CSeason_GetSeasonID();
        if (ano == 2 && temporada == 11) return;
        if (ano % 2 == 1 && !(uvria_CSeason_GetCurCompMask() & 4)) return;
    }
    T->objetivos.quantos = 3;
    for (int i = 0; i < T->objetivos.quantos; i++) {
        int32_t tipo;
        do tipo = uvria_XSYS_Random(14);
        while (!uvria_CSeason_IsSeasonObjectiveValid(tipo, i));
        uvria_poe_objetivo(&T->objetivos, i, tipo, uvria_CSeason_GetDataForSeasonObjective(tipo));
    }
    int32_t ano = uvria_CSeason_GetStartYear();
    ano += uvria_CSeason_GetSeasonCount();
    uvria_letra assunto[256];
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), u"%s - %i/%i", uvria_FTSstring(0x6dc), ano, ano + 1);
    email.novos = T->objetivos;
    uvria_CSeason_NewEmail(16, 16, 0, assunto, &email);
}

/* _ZN7CSeason20SetMonthlyObjectivesEbbb @003465bc : objetivos do mês; no primeiro mês e nos meses sem jogo oficial são fixos */
void uvria_CSeason_SetMonthlyObjectives(bool avancar, bool avisar, bool inicial)
{
    if (uvria_CSeason_Sack()) return;
    uvria_EmailDeObjetivos_16 email;
    email.da_temporada = false;
    if (avancar) uvria_CSeason_CheckMonthlyObjectivesComplete(true, avisar, false);
    uvria_QuadroDeObjetivos_16 *mes = &T->objetivos_mensais;
    if (mes->quantos) email.antigos_do_mes = *mes;
    else memset(&email.antigos_do_mes, 0, sizeof email.antigos_do_mes);
    memset(&T->resumo_mensal, 0, sizeof T->resumo_mensal);
    uvria_CSeason_ResetMontlyCleanSheets();
    if (uvria_CSeason_GetIsInternational()) return;
    int32_t jogos;
    bool oficial = false;
    bool tem_jogo = uvria_CSeason_GetCurMonthHasGame(&jogos, &oficial);
    mes = &T->objetivos_mensais;
    memset(mes, 0, sizeof *mes);
    if (!tem_jogo && !uvria_CSeason_GetSeasonCount()) return;
    mes->quantos = 3;
    if (!tem_jogo || inicial) {
        uvria_poe_objetivo(mes, 0, 6, 2);
        uvria_poe_objetivo(mes, 1, 12, -1);
        uvria_poe_objetivo(mes, 2, 3, 3);
    } else if (!oficial) {
        uvria_poe_objetivo(mes, 0, 0, 1);
        uvria_poe_objetivo(mes, 1, 1, 2);
        uvria_poe_objetivo(mes, 2, 14, 1);
    } else {
        for (int i = 0; i < T->objetivos_mensais.quantos; i++) {
            int32_t tipo;
            do tipo = uvria_XSYS_Random(18);
            while (!uvria_CSeason_IsMonthlyObjectiveValid(tipo, i));
            uvria_poe_objetivo(&T->objetivos_mensais, i, tipo, uvria_CSeason_GetDataForMonthlyObjective(tipo, i));
        }
    }
    uvria_CDateInfo data = uvria_CSeason_GetCurrentDate();
    uvria_letra assunto[256];
    const uvria_letra *titulo = uvria_FTSstring(0x9af);
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), u"%s - %s", titulo, uvria_FESU_GetMonthString(data.mes));
    email.novos_do_mes = T->objetivos_mensais;
    uvria_CSeason_NewEmail(16, 16, 0, assunto, &email);
}

/* _ZN7CSeason18ChairmanSellPlayerEP11TPlayerInfoP18TTransferOfferInfoibb @00333c04 : a venda que o presidente fecha sozinho; por empréstimo ou multa não há dinheiro na hora */
bool uvria_CSeason_ChairmanSellPlayer(uvria_Temporada_16 *este, uvria_Ficha_16 *jogador, const uvria_OfertaPeloJogador_16 *oferta, int32_t origem, bool pelo_presidente, bool sem_dinheiro)
{
    (void)este;
    if (uvria_CTransfers_CanRemovePlayer(T->time_do_usuario, jogador) != 2) return false;
    uvria_DadosNoTime_16 dados = *uvria_CDataBase_GetTeamSpecificData(T->time_do_usuario, jogador->id, NULL, 0);
    if (uvria_CDataBase_AddPlayer(jogador, oferta->time, origem, dados, true, true, false, -1, true) != 5) return false;
    uvria_CFEEmailReader_DeletePlayerOfferEmails(jogador->id, -1);
    uvria_letra texto[256], nome[256], assunto[256];
    uvria_xsprintf_c(texto, "%i", jogador->id);
    uvria_FootballAnalytics_LogEvent_valor(0x4c, false, texto, uvria_aEvents[0x4c]);
    uvria_FESU_GetPlayerName(nome, jogador, 300.0f);
    struct { int32_t time, jogador, preco, desconhecido_c; uint8_t desconhecido_10; bool vendido, pelo_presidente, sem_dinheiro; } email;
    email.time = oferta->time;
    email.jogador = jogador->id;
    email.preco = oferta->preco;
    email.vendido = true;
    email.pelo_presidente = pelo_presidente;
    email.sem_dinheiro = sem_dinheiro;
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), uvria_FTSstring(sem_dinheiro ? 0x98f : 0x80a), nome);
    uvria_CSeason_NewEmail(12, 16, 1, assunto, &email);
    if (!sem_dinheiro && oferta->preco) {
        uvria_CCompFinance_AddMoney(T->financas, 5, oferta->preco, true);
        uvria_CFEEffects_InitParticleFountain(T->financas->saldo_na_tela[0], T->financas->saldo_na_tela[1], 5, oferta->preco);
        uvria_CSeason_Save(false, NULL);
    }
    uvria_CSeason_NewTransfer(oferta->jogador, T->time_do_usuario, oferta->time, oferta->preco, true);
    return true;
}

/* _ZN7CSeason33CalculateDomSuperCupQualificationERbRi @0032d318 : a supercopa junta o campeão da liga e o da copa; se é o mesmo, entra o vice ou um sorteado. Guarda: mais de 48 times */
void uvria_CSeason_CalculateDomSuperCupQualification(uvria_Temporada_16 *este, bool *joga, int32_t *adversario)
{
    *joga = false;
    *adversario = -2;
    uvria_CTournament *liga = este->torneios[UVRIA_LIGA_16], *copa;
    if (!liga) return;
    int32_t vice = -2;
    bool campeao = false;
    if (uvria_divisao_do_usuario() == 0) {
        uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(liga);
        campeao = uvria_CTournament_GetTeamLeaguePos(liga, este->time_do_usuario) == 0;
        if (campeao) *joga = true;
        else *adversario = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, 0)->time;
        vice = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, 1)->time;
    }
    copa = este->torneios[UVRIA_COPA_16];
    if (!copa) {
        *joga = false;
        *adversario = -2;
        return;
    }
    if (!uvria_CTournament_DidTeamWin(copa, este->time_do_usuario)) {
        *adversario = uvria_CTournament_GetWinner(copa);
        return;
    }
    *joga = true;
    const uvria_ArvoreLigas *a = &este->arvores[T->temporada];
    int32_t times[48], total = a->contagens[0];
    if (total > (int32_t)UVRIA_CABEM(times)) total = UVRIA_CABEM(times);
    for (int i = 0; i < total; i++) times[i] = a->times[0][i];
    uvria_MCU_InsertionSortTeamRating(times, total, uvria_CDataBase_GetTeamRating);
    for (int i = 0; i < total; i++) a->times[0][i] = times[i];
    if (vice == -2 && *adversario == -2) {
        a = &este->arvores[T->temporada];
        *adversario = a->times[0][uvria_XSYS_Random(a->contagens[0])];
    }
    if (campeao) *adversario = vice;
}

/* recomeça o torneio que já existe, sem os times, ou cria o do ano */
static void uvria_prepara_torneio(uvria_Temporada_16 *este, int32_t qual, bool completo)
{
    uvria_CTournament **t = uvria_vaga_do_torneio(este, qual);
    int32_t id = uvria_torneio_do_ano(este, qual);
    if (id == -1) *t = NULL;
    else if (*t) {
        uvria_CTournament_Reset(*t);
        uvria_CTournament_ClearStartingTeams(*t);
    } else *t = uvria_novo_torneio(este, false, id, false, completo);
}

/* _ZN7CSeason23SetupNextSeasonPlayoffsEv @0032fe2c : só o primeiro playoff esquece os times. Guarda: time fora das ligas. Morto: time fora das ligas, em que a original lê antes da tabela; e o segundo playoff, que nenhuma temporada tem */
void uvria_CSeason_SetupNextSeasonPlayoffs(uvria_Temporada_16 *este)
{
    if (!(este->competicoes_atuais & 0x100)) uvria_prepara_torneio(este, UVRIA_PLAYOFF_16, true);
    if (este->competicoes_atuais & 0x200) return;
    uvria_CTournament **t = uvria_vaga_do_torneio(este, UVRIA_PLAYOFF_B_16);
    int32_t id = uvria_torneio_do_ano(este, UVRIA_PLAYOFF_B_16);
    if (id == -1) *t = NULL;
    else if (*t) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, false, id, false, true);
}

/* _ZN7CSeason26SetupNextSeasonMLSPlayoffsEv @0032fb0c : guarda: time fora das ligas. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextSeasonMLSPlayoffs(uvria_Temporada_16 *este)
{
    if (este->competicoes_atuais & 0x400) este->torneios[UVRIA_MLS_16] = NULL;
    else uvria_prepara_torneio(este, UVRIA_MLS_16, true);
    if (este->competicoes_atuais & 0x800) este->torneios[UVRIA_MLS_B_16] = NULL;
    else uvria_prepara_torneio(este, UVRIA_MLS_B_16, true);
}

/* _ZN7CSeason23SetupNextSeasonContCupsEv @0032ec34 : defeito da original: a segunda copa olha se a primeira existe. Guarda: time fora das ligas. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextSeasonContCups(uvria_Temporada_16 *este)
{
    for (int qual = UVRIA_CONTINENTAL_16; qual <= UVRIA_CONTINENTAL_B_16; qual++) {
        uvria_CTournament **t = &este->torneios[qual];
        int32_t id = uvria_torneio_do_ano(este, qual);
        bool jogou = (este->competicoes_atuais & 1 << qual) != 0;
        if (id != -1 && jogou) *t = NULL;
        else if (este->torneios[UVRIA_CONTINENTAL_16]) {
            uvria_CTournament_Reset(*t);
            uvria_CTournament_ClearStartingTeams(*t);
        } else *t = id == -1 ? NULL : uvria_novo_torneio(este, false, id, false, false);
    }
}

static void uvria_muda_de_liga(uvria_Temporada_16 *este, int32_t nova)
{
    uvria_CTournament **t = &este->torneios[UVRIA_LIGA_16];
    uvria_apaga(uvria_CTournament_destroi(*t));
    *t = uvria_CTournament_cria_vazio(uvria_novo(sizeof(uvria_CTournament), 0, 0));
    int32_t divisao = uvria_divisao_do_usuario();
    uvria_CTournament_ChangeDomLeague(*t, true, nova, T->time_do_usuario, true, true, divisao < 0 ? 0 : T->arvores[T->temporada].contagens[divisao]);
}

/* _ZN7CSeason24SetupNextSeasonDomLeagueE13ETournamentIDS0_ @0032ef54 : troca a liga se o time subiu ou caiu. Guarda: time fora das ligas e mais de 48 times. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupNextSeasonDomLeague(uvria_Temporada_16 *este, int32_t atual, int32_t nova)
{
    uvria_CTournament **t = &este->torneios[UVRIA_LIGA_16];
    if (!*t) return;
    bool jogou = este->competicoes_atuais & 1;
    if (!jogou && nova == -1) {
        uvria_apaga(uvria_CTournament_destroi(*t));
        *t = NULL;
        return;
    }
    if (atual == nova) uvria_CTournament_Reset(*t);
    else uvria_muda_de_liga(este, nova);
    if (!jogou) return;
    uint16_t times[48];
    int32_t total = uvria_CTournament_GetNumStartingTeams(*t), divisao = total > 0 ? uvria_divisao_do_usuario() : 0;
    if (total > (int32_t)UVRIA_CABEM(times)) total = UVRIA_CABEM(times);
    if (divisao < 0) total = 0;
    for (int i = 0; i < total; i++) times[i] = este->arvores[T->temporada].times[divisao][i];
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, true, NULL, 0, false);
}

/* _ZN7CSeason13SuspendPlayerEP11TPlayerInfoP18TSeasonPlayerStatebi @003323f4 : cada idioma põe os dados da frase em outra ordem */
void uvria_CSeason_SuspendPlayer(const uvria_Ficha_16 *jogador, uvria_EstadoDoJogador_16 *estado, bool vermelho, int32_t adversario)
{
    int32_t qual = T->suspensoes.torneio;
    int32_t id = uvria_CTournament_GetID(uvria_torneio_do_indice(T, qual));
    if (qual == UVRIA_AMISTOSO_16) return;
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma, frase;
    uint8_t jogos = vermelho ? T->jogos_por_vermelho : T->jogos_por_amarelos;
    if (vermelho) frase = jogos == 1 ? 0x791 : 0x790;
    else {
        frase = jogos == 1 ? 0x78f : 0x78e;
        estado->amarelos[qual] = 0;
    }
    estado->suspenso[qual] = jogos;
    const uvria_letra *formato = uvria_FTSstring(frase), *torneio = uvria_FESU_GetTournamentName_id(id, false), *nome = jogador->nomes[1];
    struct { uvria_letra texto[512]; } email;
    uvria_letra assunto[256];
    if (vermelho) {
        const uvria_letra *contra = uvria_CDataBase_GetTeamName(adversario, 2, true, -1);
        if (idioma == 4) uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, torneio, jogos, contra);
        else if (idioma == 8) uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, torneio, contra, jogos);
        else uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, jogos, torneio, contra);
    } else {
        int32_t faltam = uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(&T->suspensoes);
        if (idioma == 4) uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, torneio, jogos, faltam);
        else if (idioma == 8) uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, torneio, faltam, jogos);
        else uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), formato, nome, jogos, torneio, faltam);
    }
    int32_t remetente = uvria_MCU_GetEmailSender(T->suspensoes.torneio);
    uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), u"%s", uvria_FTSstring(0x78d));
    uvria_CSeason_NewEmail(0, remetente, 0, assunto, &email);
}

/* _ZN7CSeason19SetupPromPlayoffCupEv @0032929c : os times logo abaixo das vagas diretas disputam o acesso. Guarda: mais de 48 times. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupPromPlayoffCup(uvria_Temporada_16 *este)
{
    uvria_CTournament *liga = este->torneios[UVRIA_LIGA_16];
    if (!T || !T->modo_tecnico || !liga) return;
    uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(liga);
    const uvria_RegrasDaLiga_16 *regras = uvria_CTournament_GetRules(este->torneios[UVRIA_LIGA_16]);
    uint16_t times[48];
    int32_t total = regras->repescagem, primeiro = regras->vagas;
    if (!total) return;
    if (total > (int32_t)UVRIA_CABEM(times)) total = UVRIA_CABEM(times);
    memset(times, 0xff, sizeof times);
    bool joga = false;
    for (int i = 0; i < total; i++) {
        times[i] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, primeiro + i)->time;
        joga |= times[i] == este->time_do_usuario;
    }
    if (joga) {
        este->competicoes_totais |= 0x100;
        este->competicoes_atuais |= 0x100;
    }
    uvria_CTournament **t = uvria_vaga_do_torneio(este, UVRIA_PLAYOFF_16);
    if (*t) uvria_CTournament_Reset(*t);
    else *t = uvria_novo_torneio(este, false, uvria_torneio_do_ano(T, UVRIA_PLAYOFF_16), false, true);
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, joga, NULL, 0, false);
}

/* _ZN7CSeason29AddUserScoreAndSetResultFlagsEP20TTournamentRoundInfo @00327584 : põe os placares na rodada e decide quem passa, na soma dos dois jogos ou nos pênaltis */
void uvria_CSeason_AddUserScoreAndSetResultFlags(uvria_Temporada_16 *este, uvria_Rodada_16 *rodada)
{
    const uvria_PlacarDoUsuario_16 *placar = uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
    const uvria_TTurnInfo *turno = uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario);
    int32_t mao = turno->desconhecido_4;
    bool decide = uvria_MCU_GetIsCupMatch(turno->jogos);
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario)->jogos);
    if (uvria_CTournament_GetID(torneio) == 9) decide &= T->amistoso_atual != 1;
    const uvria_Rodada_16 *anterior = NULL;
    if (mao == 2) anterior = uvria_CTournament_GetPrevRoundInfo(uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario)->jogos));
    uvria_RodadaBasica_16 *r = &rodada->basica;
    for (int i = 0; i < r->total; i += 2) {
        uint8_t *gols = &r->gols[i], *resultado = &r->resultado[i];
        bool do_usuario = r->times[i] == este->time_do_usuario || r->times[i + 1] == este->time_do_usuario;
        for (int lado = 0; lado < 2; lado++) {
            resultado[lado] = 0;
            gols[lado] = do_usuario ? placar->gols[lado] : uvria_MC_tCurrentRoundUserScores.gols[i + lado];
        }
        int32_t vantagem = 0;
        bool empatou = decide && mao != 1;
        if (empatou && mao == 2) {
            const uint8_t *ida = &anterior->basica.gols[i];
            empatou = gols[0] + ida[1] == gols[1] + ida[0];
            vantagem = ida[1] - gols[1];                /* gols fora de casa */
        } else if (empatou) empatou = gols[0] == gols[1];
        if (empatou) {
            if (vantagem) resultado[vantagem < 0] = 1;
            else if (do_usuario)
                for (int lado = 0; lado < 2; lado++) resultado[lado] = placar->penaltis[lado];
            else resultado[uvria_XSYS_Random(2)] = 2;
        }
        if (!do_usuario || uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo)) continue;
        for (int lado = 0; lado < 2; lado++)
            for (int k = 0; k < r->gols[i + lado]; k++) memcpy(&rodada->goleadores[i + lado][k], placar->autores[lado][k], 4);
    }
}

/* os classificados da liga dos Estados Unidos; quem está de fora só ganha o torneio recomeçado */
static void uvria_monta_playoff_da_mls(uvria_Temporada_16 *este, const uint16_t *times, int32_t total)
{
    bool joga = false;
    for (int i = 0; i < total; i++) joga |= times[i] == este->time_do_usuario;
    uvria_CTournament **t = &este->torneios[UVRIA_MLS_16];
    if (joga) {
        este->competicoes_totais |= 0x400;
        este->competicoes_atuais |= 0x400;
    }
    if (!*t) *t = uvria_novo_torneio(este, false, uvria_torneio_do_ano(este, UVRIA_MLS_16), joga, true);
    else if (!joga) uvria_CTournament_Reset(*t);
    const uvria_EstatDoTime_16 *estatisticas = uvria_CTournament_GetStats(T->torneios[UVRIA_LIGA_16]);
    uint8_t quantas = uvria_CTournament_GetNumStartingTeams(T->torneios[UVRIA_LIGA_16]);
    uvria_CTournament_SetStartingTeams(*t, times, total, este->time_do_usuario, joga, estatisticas, quantas, false);
}

/* _ZN7CSeason21SetupMLSPlayoffsPart1Ev @00329a9c : quatro de cada conferência. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupMLSPlayoffsPart1(uvria_Temporada_16 *este)
{
    static const int32_t uvria_lugares[8] = {2, 5, 3, 4, 12, 15, 13, 14};
    int32_t total = uvria_CTournament_GetNumStartingTeams(este->torneios[UVRIA_MLS_16]);
    uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(este->torneios[UVRIA_LIGA_16]);
    uint16_t times[48];
    for (int i = 0; i < 8; i++) times[i] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, uvria_lugares[i])->time;
    uvria_monta_playoff_da_mls(este, times, total);
}

/* _ZN7CSeason26SetupMLSPlayoffsPart1_2014Ev @00329670 : em 2014 eram dois de cada conferência. Morto: time fora das ligas, em que a original lê antes da tabela */
void uvria_CSeason_SetupMLSPlayoffsPart1_2014(uvria_Temporada_16 *este)
{
    int32_t total = uvria_CTournament_GetNumStartingTeams(este->torneios[UVRIA_MLS_16]);
    uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(este->torneios[UVRIA_LIGA_16]);
    uint16_t times[48];
    for (int grupo = 0; grupo < 2; grupo++) {
        int32_t antes = uvria_CLeagueTable_GetNumTeamsPerGroup(tabela, 0) * grupo;
        for (int i = 0; i < 2; i++) times[grupo * 2 + i] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, antes + 3 + i)->time;
    }
    uvria_monta_playoff_da_mls(este, times, total);
}
