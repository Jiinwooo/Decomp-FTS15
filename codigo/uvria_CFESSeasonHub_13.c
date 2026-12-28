/* Central da temporada: os quadros de resumo, a saída da carreira e a simulação de jogos. */
#include "uvria_CStat_13.h"
#include "uvria_CFEStatsBox.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CFESSeasonStadium_13.h"

enum { TEXTO = 256, LINHA = 512, TITULARES = 11 };
enum { UVRIA_STAT_ESCALACAO = 6, UVRIA_STAT_TRANSFERENCIAS = 7, UVRIA_STAT_TECNICO = 8, UVRIA_STAT_TREINO = 10 };
typedef struct { int32_t time, saldo, pontos; } uvria_LinhaTabela_13;
typedef struct {                        /* a classificação da liga ou do grupo */
    uvria_letra titulo[256];
    int32_t time_usuario, total;
    uvria_LinhaTabela_13 linhas[48];
    int32_t modo;                       /* 0x448 */
    uint8_t desconhecido_44c[0x7c04 - 0x44c];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_liga_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_liga_13, modo, 0x448);
UVRIA_TAMANHO_FIXO(uvria_CStat_liga_13, 0x7c10);
typedef struct {                        /* os onze em campo, com os avisos de cada um */
    uvria_TPlayerInfo jogadores[TITULARES];
    bool suspenso[TITULARES], lesionado[TITULARES], fim_de_contrato[TITULARES], aviso_51d[TITULARES];      /* 0x4fc */
    int32_t formacao, estilo;           /* 0x528 */
    uint8_t desconhecido_530[0x7c04 - 0x530];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_escalacao_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_escalacao_13, formacao, 0x528);
UVRIA_TAMANHO_FIXO(uvria_CStat_escalacao_13, 0x7c10);
typedef struct uvria_CTournament uvria_CTournament;
/* O pedaço de CStat que descreve o próximo jogo e fica guardado para a volta ao menu. */
typedef struct { uint8_t dados[0x620]; } uvria_ProximoJogo_13;
typedef struct { uint16_t desconhecido_0, casa, fora; uint8_t desconhecido_6[0xfc - 6]; } uvria_Confronto_hub_13;       /* TSeasonMatchScoreInfo */
typedef struct { uvria_CFEStatsBox *itens[7]; } uvria_Caixas_hub_13;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEPanelMenu_13 *menu;        /* 0xec */
    uint8_t desconhecido_f0[0x100 - 0xf0];
    uvria_Caixas_hub_13 *caixas;
    int32_t desconhecido_104;
} uvria_CFESSeasonHub_13;
UVRIA_LAYOUT32(uvria_CFESSeasonHub_13, caixas, 0x100);
enum { CAIXA_JOGO = 0, CAIXA_TIME = 1, CAIXA_TRANSFERENCIAS = 3, CAIXA_CLUBE = 4, CAIXA_EMAILS = 5, CAIXA_TECNICO = 6 };

typedef struct {                        /* a ficha do técnico, ao lado do próximo jogo */
    uvria_letra nome[64];
    uint32_t cor, cor_texto;            /* 0x80 */
    uvria_letra colocacao[64], forma[32], popularidade[32], objetivos_temporada[64], objetivos_mes[64];
    int32_t time;                       /* 0x288 */
    uint8_t desconhecido_28c[0x7c04 - 0x28c];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_tecnico_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_tecnico_13, time, 0x288);
UVRIA_TAMANHO_FIXO(uvria_CStat_tecnico_13, 0x7c10);
enum { TRANSFERENCIAS = 6, JOGOS_RECENTES = 6, MAXIMO_EMAILS = 31 };
typedef struct { uint8_t desconhecido_0[12]; int32_t jogador; uint8_t desconhecido_10[8]; } uvria_Transferencia_13;
typedef struct {                        /* as últimas transferências do clube */
    int32_t total;
    uvria_Transferencia_13 itens[TRANSFERENCIAS];
    uvria_letra nomes[TRANSFERENCIAS][256];
    uint8_t desconhecido_c94[0x7c04 - 0xc94];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_transferencias_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_transferencias_13, nomes, 0x94);
UVRIA_TAMANHO_FIXO(uvria_CStat_transferencias_13, 0x7c10);
typedef struct { bool jogado; uint8_t desconhecido_1; uint16_t casa, fora; uint8_t gols_casa, gols_fora; uint8_t desconhecido_8[0xfc - 8]; } uvria_Resultado_hub_13;   /* TSeasonMatchScoreInfo */
typedef struct { uint8_t desconhecido_0[8]; int32_t estado; } uvria_Objetivo_hub_13;      /* 1 = cumprido */
typedef struct { uint8_t desconhecido_0[0x4c]; } uvria_CriteriosBusca_hub_13;

UVRIA_JOGO(_ZN7CSeason27GetSpecificTournamentExistsE16ETournamentIndex) extern bool uvria_CSeason_GetSpecificTournamentExists(int32_t torneio);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern void uvria_FESU_GetTeamPositionText(uint16_t,uvria_letra *);
UVRIA_JOGO(_ZN11CTournament17GetCurRoundStringEb) extern const uvria_letra *uvria_CTournament_GetCurRoundString(void *,bool);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_Z8xstrlcatPwPKwj) extern int uvria_xstrlcat(uvria_letra *destino,const uvria_letra *origem,uint32_t cabe);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern unsigned uvria_XMATH_RGBDiff(unsigned a,unsigned b);
UVRIA_JOGO(_ZN7CSeason23GetNumMonthlyObjectivesEv) extern int32_t uvria_CSeason_GetNumMonthlyObjectives(void);
UVRIA_JOGO(_ZN7CSeason22GetNumSeasonObjectivesEv) extern int32_t uvria_CSeason_GetNumSeasonObjectives(void);
UVRIA_JOGO(_ZN7CSeason17GetUserPopularityEv) extern float uvria_CSeason_GetUserPopularity(void);
UVRIA_JOGO(_ZN7CSeason19GetUnreadEmailCountEv) extern int32_t uvria_CSeason_GetUnreadEmailCount(void);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CSeason18GetTransferHistoryEv) extern void * uvria_CSeason_GetTransferHistory(void);
UVRIA_JOGO(_ZN16CTransferHistory16GetTransferCountEv) extern int32_t uvria_CTransferHistory_GetTransferCount(void *historico);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela,int32_t *semanas);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(void *torneio);
UVRIA_JOGO(_ZN7CSeason38GetSpecificTournamentNextTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi) extern bool uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(int32_t torneio, uvria_TTurnInfo *partida, int32_t *encontrado);
UVRIA_JOGO(_Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_Estatistica_jogador_3 *jogadores,int32_t total,int32_t (*valor)(uvria_Estatistica_jogador_3 *));
UVRIA_JOGO(_Z24MCU_GetPlayerAppearancesP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerAppearances(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z18MCU_GetPlayerGoalsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerGoals(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z20MCU_GetPlayerAssistsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerAssists(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN7CSeason13GetEmailCountEv) extern int32_t uvria_CSeason_GetEmailCount(void);
UVRIA_JOGO(_ZN16CFESSeasonEmails15ms_bForwardOnlyE) extern bool uvria_CFESSeasonEmails_ms_bForwardOnly;
UVRIA_JOGO(_ZN7CSeason19SetShownFirstEmailsEb) extern void uvria_CSeason_SetShownFirstEmails(bool valor);
UVRIA_JOGO(_Z9FE_SwitchibPvS_) extern void uvria_FE_Switch(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(FE_bRewardedVideoAwardTicket) extern bool uvria_FE_bRewardedVideoAwardTicket;
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
UVRIA_JOGO(_ZN20CLeaderboardDownload15ProcessDownloadEv) extern void uvria_CLeaderboardDownload_ProcessDownload(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN12CCompCoaches20GetNumCurrentCoachesEv) extern int32_t uvria_CCompCoaches_GetNumCurrentCoaches(void *treinadores);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN7CSeason25GetSeasonProjectedBalanceEv) extern int32_t uvria_CSeason_GetSeasonProjectedBalance(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z16FE_ScreenInStacki) extern bool uvria_FE_ScreenInStack(int32_t tela);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z20FE_DeleteScreenStackiPi) extern void uvria_FE_DeleteScreenStack(int32_t total,int32_t *telas);
UVRIA_JOGO(FE_bInitMainMenuStats) extern bool uvria_FE_bInitMainMenuStats;
UVRIA_JOGO(_Z13FE_SetupStackPii) extern void uvria_FE_SetupStack(const int32_t *telas, int32_t quantas);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN13CFESSeasonHub18GetObjectivesStatsEP11CFEStatsBox) extern void uvria_CFESSeasonHub_GetObjectivesStats(uvria_CFEStatsBox *caixa);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t tipo);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(void *torneio);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament18IsTeamInTournamentEi) extern bool uvria_CTournament_IsTeamInTournament(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(uvria_CTournament *torneio,int32_t time);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CLeagueTable *liga,int32_t grupo);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_TLeagueTableEntry *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *liga,int32_t indice);
UVRIA_JOGO(_ZN17TLeagueTableEntry17GetGoalDifferenceEv) extern int uvria_TLeagueTableEntry_GetGoalDifference(const uvria_TLeagueTableEntry *linha);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int uvria_TLeagueTableEntry_GetNumPoints(const uvria_TLeagueTableEntry *linha);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(uvria_CTournament *torneio);
UVRIA_JOGO(_ZN7CSeason14GetCurCompMaskEv) extern uint32_t uvria_CSeason_GetCurCompMask(void);
UVRIA_JOGO(_Z17MCU_GetIsCupMatch18EScheduleMatchType) extern bool uvria_MCU_GetIsCupMatch(int32_t partida);
UVRIA_JOGO(_Z28FESU_GetCommaSeperatedStringii) extern const uvria_letra *uvria_FESU_GetCommaSeperatedString(int32_t valor,int32_t grupo);
UVRIA_JOGO(_ZN7CSeason18GetStadiumCapacityEb) extern int32_t uvria_CSeason_GetStadiumCapacity(bool futuro);
UVRIA_JOGO(_ZN7CSeason22HavePlayedAnyHomeGamesEv) extern bool uvria_CSeason_HavePlayedAnyHomeGames(void);
UVRIA_JOGO(_ZN7CSeason24StadiumAverageAttendanceEv) extern int32_t uvria_CSeason_StadiumAverageAttendance(void);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int32_t id);
UVRIA_JOGO(_ZN7CSeason8ms_cTeamE) extern uvria_CTeam uvria_CSeason_ms_cTeam;
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason7GetDateEi) extern uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino,const uvria_CDateInfo *data,bool regional);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, const void *ficha);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, void *fichas, int32_t direcao);
UVRIA_JOGO(_ZN13CFESSeasonHub14GetNextFixtureER5CStat) extern bool uvria_CFESSeasonHub_GetNextFixture(uvria_CStat_jogo_13 *ficha);
UVRIA_JOGO(_ZN13CFESSeasonHub14m_bManagerModeE) extern bool uvria_CFESSeasonHub_m_bManagerMode;
UVRIA_JOGO(_ZN13CFESSeasonHub17SimSeasonCallbackEiPv) extern bool uvria_CFESSeasonHub_SimSeasonCallback(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN12CFESMainMenu25GetManagerModeLeagueTableER5CStati) extern bool uvria_CFESMainMenu_GetManagerModeLeagueTable(uvria_CStat_liga_13 *ficha, int32_t linhas);
UVRIA_JOGO(MC_tManagerModeFixtureInfo) extern uvria_ProximoJogo_13 uvria_MC_tManagerModeFixtureInfo;
UVRIA_JOGO(MC_tWorldTrophyFixtureInfo) extern uvria_ProximoJogo_13 uvria_MC_tWorldTrophyFixtureInfo;
UVRIA_JOGO(MC_bManagerModeFixtureSet) extern bool uvria_MC_bManagerModeFixtureSet;
UVRIA_JOGO(MC_bWorldTrophyModeFixtureSet) extern bool uvria_MC_bWorldTrophyModeFixtureSet;
UVRIA_JOGO(_ZN13CFESSeasonHub15ContinueProcessEiPv) extern bool uvria_CFESSeasonHub_ContinueProcess(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN13CFESSeasonHub15ms_bResetMyClubE) extern bool uvria_CFESSeasonHub_ms_bResetMyClub;
UVRIA_JOGO(_ZN13CFESSeasonHub9InitStatsEv) extern void uvria_CFESSeasonHub_InitStats(uvria_CFESSeasonHub_13 *este);
UVRIA_JOGO(_ZN10CTransfers21DefaultSearchCriteriaEv) extern uvria_CriteriosBusca_hub_13 uvria_CTransfers_DefaultSearchCriteria(void);
UVRIA_JOGO(_ZN8CContext18CheckNewConfigFileEv) extern void uvria_CContext_CheckNewConfigFile(void);
UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(_ZN7CSeason21GetUserMatchScoreInfoEi) extern const uvria_Resultado_hub_13 *uvria_CSeason_GetUserMatchScoreInfo(int32_t turno);
UVRIA_JOGO(_ZN7CSeason19GetMonthlyObjectiveEi) extern const uvria_Objetivo_hub_13 *uvria_CSeason_GetMonthlyObjective(int32_t indice);
UVRIA_JOGO(_ZN7CSeason18GetSeasonObjectiveEi) extern const uvria_Objetivo_hub_13 *uvria_CSeason_GetSeasonObjective(int32_t indice);
UVRIA_JOGO(_ZN7CSeason12GetEmailInfoEi) extern const uvria_Email_13 *uvria_CSeason_GetEmailInfo(int32_t indice);
UVRIA_JOGO(_ZN7CSeason19GetOverallUserStatsEP19TTournamentTeamStat) extern void uvria_CSeason_GetOverallUserStats(uvria_Estatisticas_equipe_3 *estatisticas);
UVRIA_JOGO(_ZN16CTransferHistory15GetTransferInfoEv) extern const uvria_Transferencia_13 *uvria_CTransferHistory_GetTransferInfo(void *historico);
UVRIA_JOGO(_ZN5CStatC1Ev) extern void uvria_CStat_cria(uvria_CStat_13 *este);
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern const uvria_EstadioTemporada_13 *uvria_CSeason_GetStadiumInfo(void);
UVRIA_JOGO(_ZN11CTournament22GetCurRoundTeamFixtureEiR21TSeasonMatchScoreInfo) extern bool uvria_CTournament_GetCurRoundTeamFixture(uvria_CTournament *este, int32_t time, uvria_Confronto_hub_13 *jogo);

/* Um quadro de duas linhas: o nome e o valor. */
static void soma_dupla(uvria_CFEStatsBox *caixa, uvria_CStat_13 *ficha, const uvria_letra *valor)
{
    uvria_xsnprintf(ficha->linhas[1], LINHA, u"%s", valor);
    ficha->total = 2;
    uvria_CFEStatsBox_AddStat(caixa, ficha);
}

static void escreve_nome(uvria_CStat_13 *ficha, int32_t nome) { uvria_xsnprintf(ficha->linhas[0], LINHA, u"%s", uvria_FTSstring(nome)); }

/* _ZN13CFESSeasonHub13GetCoachStatsEP11CFEStatsBoxb @0025102c
*/
void uvria_CFESSeasonHub_GetCoachStats(uvria_CFEStatsBox *caixa, bool anuncia)
{
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    void *treinadores = uvria_CSeason_GetCoaches();
    if (uvria_CCompCoaches_GetNumAvailableCoaches(treinadores) != 0 && anuncia) {
        uvria_CStat_13 anuncio;
        uvria_CStat_cria_tipo(&anuncio, UVRIA_STAT_TREINO);
        uvria_CFEStatsBox_AddStat(caixa, &anuncio);
        return;
    }
    uvria_CCompCoaches_GetNumCurrentCoaches(treinadores);
    escreve_nome(&ficha, 0x8bd);
    soma_dupla(caixa, &ficha, uvria_FTSstring(0x8df));
}

static void soma_dinheiro(uvria_CFEStatsBox *caixa, uvria_CStat_13 *ficha, int32_t valor)
{
    soma_dupla(caixa, ficha, uvria_FESU_GetMoneyString(valor, -1, -1, -1, true));
}

/* _ZN13CFESSeasonHub15GetFinanceStatsEP11CFEStatsBoxb @00250f50 */
void uvria_CFESSeasonHub_GetFinanceStats(uvria_CFEStatsBox *caixa, bool com_previsao)
{
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    escreve_nome(&ficha, 0x245);
    soma_dinheiro(caixa, &ficha, uvria_CSeason_GetBalance());
    if (!com_previsao) return;
    escreve_nome(&ficha, 0x8b1);
    soma_dinheiro(caixa, &ficha, uvria_CSeason_GetSeasonProjectedBalance());
}

/* _ZN13CFESSeasonHub24SimMatchesSelectCallbackEiPv @0024dc58
*/
bool uvria_CFESSeasonHub_SimMatchesSelectCallback(int32_t escolha, void *dados)
{
    (void)dados;
    intptr_t jogos = 0;                 /* -1 = a temporada inteira */
    if (escolha == 0) jogos = 2;
    else if (escolha >= 1 && escolha <= 6) jogos = escolha * 5;
    else if (escolha == 7) jogos = -1;
    uvria_letra opcoes[3][TEXTO];
    uvria_xsnprintf(opcoes[0], TEXTO, u"Win every game");
    uvria_xsnprintf(opcoes[1], TEXTO, u"Mixture");
    uvria_xsnprintf(opcoes[2], TEXTO, u"Lose every game");
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonHub_SimSeasonCallback, (void *)jogos, 2, u"Sim Season?", NULL, 0, opcoes[0], 3, TEXTO, false);
    return false;
}

static void guarda_proximo_jogo(uvria_ProximoJogo_13 *guarda, bool *pronto)
{
    uvria_CStat_jogo_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_JOGO);
    uvria_CFESSeasonHub_GetNextFixture(&ficha);
    memcpy(guarda, &ficha, sizeof *guarda);
    *pronto = true;
}

/* _ZN13CFESSeasonHub7BackoutEv @0024f268
*/
void uvria_CFESSeasonHub_Backout(void)
{
    uvria_CSeason_SetActive(false);
    uvria_CXGSTextureCache_EmptyCache();
    bool gerente = uvria_CSeason_GetIsManagerMode();
    if (!gerente && uvria_FE_eMode != 4) {
        if (uvria_FE_ScreenInStack(50)) {
            uvria_FE_BackToScreen(true, false, true);
            return;
        }
        uvria_FE_DeleteScreenStack(0, NULL);
        uvria_FE_bInitMainMenuStats = false;
        int32_t telas[2] = { 1, 18 };
        uvria_FE_SetupStack(telas, 2);
        uvria_FE_bInitMainMenuStats = true;
        return;
    }
    if (gerente) guarda_proximo_jogo(&uvria_MC_tManagerModeFixtureInfo, &uvria_MC_bManagerModeFixtureSet);
    else guarda_proximo_jogo(&uvria_MC_tWorldTrophyFixtureInfo, &uvria_MC_bWorldTrophyModeFixtureSet);
    if (uvria_FE_ScreenInStack(1)) uvria_FE_BackToScreen(true, false, true);
    else {
        uvria_FE_DeleteScreenStack(0, NULL);
        uvria_FE_ForwardToScreen(1, true, NULL, NULL);
    }
}

static uvria_CFEStatsBox *nova_caixa(uvria_CFEStatsBox **guarda, uvria_CFEStatsBox *caixa, uvria_TRect area, int32_t tipo)
{
    uvria_CFEStatsBox_cria(caixa, area, true);
    *guarda = caixa;
    uvria_CFEStatsBox_Setup(caixa, tipo, 0, NULL, 0);
    return *guarda;
}

/* _ZN13CFESSeasonHub14InitMyClubStatEv @00250544
*/
void uvria_CFESSeasonHub_InitMyClubStat(uvria_CFESSeasonHub_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 1);
    uvria_CStat_13 sem_uso, ficha;
    uvria_CStat_cria_tipo(&sem_uso, UVRIA_STAT_TEXTOS);
    if (!uvria_CFESSeasonHub_m_bManagerMode) return;
    uvria_CFEStatsBox *caixa = uvria_novo(sizeof *caixa, 0, 0);
    caixa = nova_caixa(&este->caixas->itens[CAIXA_CLUBE], caixa, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), 1);
    uvria_CFESSeasonHub_GetObjectivesStats(caixa);
    if (!uvria_CSeason_GetIsInternational()) {
        caixa = este->caixas->itens[CAIXA_CLUBE];
        uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
        escreve_nome(&ficha, 0x245);
        soma_dinheiro(caixa, &ficha, uvria_CSeason_GetBalance());
        uvria_CFESSeasonHub_GetCoachStats(este->caixas->itens[CAIXA_CLUBE], false);
    }
    caixa = este->caixas->itens[CAIXA_CLUBE];
    uvria_CSeason_GetAgents();
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    escreve_nome(&ficha, 0x8dd);
    soma_dupla(caixa, &ficha, uvria_FTSstring(0x8de));
    uvria_CFEPanel_AddComponent(painel, &este->caixas->itens[CAIXA_CLUBE]->peca, 0.0f, 0.0f, 7, false, false);
}

/* O próximo confronto da copa em disputa. Diz se há o que mostrar. */
static bool ficha_da_copa(uvria_CStat_jogo_13 *ficha, int32_t indice)
{
    if (!uvria_CSeason_GetSpecificTournament(indice)) return false;
    uvria_Confronto_hub_13 jogo;
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(indice);
    if (!uvria_CTournament_GetCurRoundTeamFixture(torneio, uvria_CSeason_GetUserTeamID(), &jogo)) return false;
    uvria_CStat_cria_tipo(ficha, UVRIA_STAT_JOGO);
    uvria_xsnprintf(ficha->titulo, TEXTO, u"%s", uvria_FTSstring(0x8e2));
    uvria_xsnprintf(ficha->torneio, LINHA, u"%s", uvria_FESU_GetTournamentName_indice(indice, false));
    ficha->casa = jogo.casa;
    ficha->fora = jogo.fora;
    return true;
}

static void ficha_da_liga(uvria_CStat_liga_13 *ficha, int32_t mascara)
{
    uvria_CTournament *torneio = uvria_CSeason_GetSpecificTournament(uvria_MCU_GetTournamentIndex(mascara));
    uvria_CLeagueTable *liga = uvria_CTournament_GetLeagueTable(torneio);
    uvria_CTournament_GetTeamLeaguePos(torneio, uvria_CSeason_GetUserTeamID());
    int32_t grupo = 0;
    if (uvria_CTournament_IsTeamInTournament(torneio, uvria_CSeason_GetUserTeamID())) grupo = uvria_CTournament_GetTeamGroup(torneio, uvria_CSeason_GetUserTeamID());
    uvria_CStat_cria_tipo(ficha, UVRIA_STAT_LIGA);
    ficha->time_usuario = uvria_CSeason_GetUserTeamID();
    int32_t total = uvria_CLeagueTable_GetNumTeamsPerGroup(liga, grupo);
    ficha->total = total;
    for (int32_t i = 0; i < total; ++i) {
        const uvria_TLeagueTableEntry *linha = uvria_CLeagueTable_GetLeagueTableEntryByIndex(liga, grupo * uvria_CLeagueTable_GetNumTeamsPerGroup(liga, grupo) + i);
        uint16_t time;
        memcpy(&time, linha, sizeof time);
        ficha->linhas[i].time = time;
        ficha->linhas[i].saldo = uvria_TLeagueTableEntry_GetGoalDifference(linha);
        ficha->linhas[i].pontos = uvria_TLeagueTableEntry_GetNumPoints(linha);
    }
    uvria_xsprintf_c(ficha->titulo, "%s", uvria_FTSstring(uvria_CTournament_GetNumStartingGroups(torneio) > 1 ? grupo + 0xda : 0x8e3));
    ficha->modo = 9;
}

/* _ZN13CFESSeasonHub18GetStatisticsStatsEP11CFEStatsBoxi @00251180
*/
void uvria_CFESSeasonHub_GetStatisticsStats(uvria_CFEStatsBox *caixa, int32_t linhas)
{
    uvria_CStat_liga_13 liga;
    uvria_CStat_jogo_13 jogo;
    if (uvria_CSeason_GetIsManagerMode()) {
        uvria_CStat_cria_tipo(&liga, UVRIA_STAT_LIGA);
        if (uvria_CFESMainMenu_GetManagerModeLeagueTable(&liga, linhas)) uvria_CFEStatsBox_AddStat(caixa, &liga);
        return;
    }
    int32_t mascara = uvria_CSeason_GetCurCompMask();
    int32_t indice = uvria_MCU_GetTournamentIndex(mascara);
    if (uvria_MCU_GetIsCupMatch(mascara)) {
        if (ficha_da_copa(&jogo, indice)) uvria_CFEStatsBox_AddStat(caixa, &jogo);
        return;
    }
    ficha_da_liga(&liga, mascara);
    uvria_CFEStatsBox_AddStat(caixa, &liga);
}

/* As duas linhas de lugares e público médio, a partir da linha dada; devolve a próxima. */
static int32_t linhas_de_publico(uvria_CStat_13 *ficha, int32_t linha, int32_t nome)
{
    const uvria_letra *rotulo = uvria_FTSstring(nome);
    uvria_xsnprintf(ficha->linhas[linha], LINHA, u"%s: %s", rotulo, uvria_FESU_GetCommaSeperatedString(uvria_CSeason_GetStadiumCapacity(false), 3));
    bool ja_jogou = uvria_CSeason_HavePlayedAnyHomeGames();
    rotulo = uvria_FTSstring(0x8a0);
    const uvria_letra *media = ja_jogou ? uvria_FESU_GetCommaSeperatedString(uvria_CSeason_StadiumAverageAttendance(), 3) : uvria_FTSstring(0x717);
    uvria_xsnprintf(ficha->linhas[linha + 1], LINHA, u"%s: %s", rotulo, media);
    return linha + 2;
}

/* _ZN13CFESSeasonHub15GetStadiumStatsEP11CFEStatsBox @00250c30
*/
void uvria_CFESSeasonHub_GetStadiumStats(uvria_CFEStatsBox *caixa)
{
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    escreve_nome(&ficha, 0x6c5);
    const uvria_EstadioTemporada_13 *estadio = uvria_CSeason_GetStadiumInfo();
    uvria_xsprintf_c(ficha.linhas[1], "%s", estadio->config.nome);
    bool em_obra = false;
    for (int32_t i = 0; i < UVRIA_SETORES; ++i) em_obra |= estadio->semanas[i] > 0;
    if (em_obra) {
        uvria_xsnprintf(ficha.linhas[2], LINHA, u"%s", uvria_FTSstring(0xaa0));
        ficha.total = linhas_de_publico(&ficha, 3, 0x89f);
    } else ficha.total = linhas_de_publico(&ficha, 2, 0x6b6);
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* _ZN13CFESSeasonHub15InitTeamManStatEv @002502a4
*/
void uvria_CFESSeasonHub_InitTeamManStat(uvria_CFESSeasonHub_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFESSeasonHub_m_bManagerMode ? uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 1) : uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEStatsBox **caixa = &este->caixas->itens[CAIXA_TIME];
    uvria_CFEStatsBox *nova = uvria_novo(sizeof *nova, 0, 0);
    nova_caixa(caixa, nova, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), 1);
    uvria_CStat_escalacao_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_ESCALACAO);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(uvria_CSeason_GetTeamManagement());
    int8_t formacao = (int8_t)uvria_CTeamManagement_GetTactics(uvria_CSeason_GetTeamManagement())->formacao;
    int8_t estilo = (int8_t)uvria_CTeamManagement_GetTactics(uvria_CSeason_GetTeamManagement())->estilo;
    for (int32_t i = 0; i < TITULARES; ++i) {
        ficha.jogadores[i] = *uvria_CTeam_GetPlayerInfoByID(&uvria_CSeason_ms_cTeam, uvria_CTeamLineup_GetID(escalacao, i));
        uvria_CTeamManagement *gestao = uvria_CSeason_GetTeamManagement();
        const uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao, uvria_CTeamLineup_GetID(escalacao, i));
        ficha.lesionado[i] = estado && estado->lesao;
        ficha.suspenso[i] = uvria_CSeason_GetActiveTournamentIndex() != -1 && estado && estado->suspenso[uvria_CSeason_GetActiveTournamentIndex()];
        ficha.aviso_51d[i] = ficha.fim_de_contrato[i] = false;
        if (uvria_CSeason_GetIsManagerMode() && estado && estado->contrato.emprestado) ficha.aviso_51d[i] = true;
        else if (uvria_CSeason_GetIsManagerMode() && estado && estado->contrato.temporadas <= 1) ficha.fim_de_contrato[i] = true;
    }
    ficha.formacao = formacao;
    ficha.estilo = estilo;
    uvria_CFEStatsBox_AddStat(*caixa, &ficha);
    uvria_CFEPanel_AddComponent(painel, &(*caixa)->peca, 1.0f, 1.0f, 0, false, false);
}

/* Colocação na liga ou a fase da copa, conforme o que o clube disputa. */
static void colocacao_do_time(int32_t time, uvria_letra colocacao[32], uvria_letra torneio[56])
{
    int32_t indice;
    if (uvria_CSeason_GetSpecificTournamentExists(0)) {
        indice = 0;
        uvria_FESU_GetTeamPositionText((uint16_t)(uvria_CTournament_GetTeamLeaguePos(uvria_CSeason_GetSpecificTournament(0), time) + 1), colocacao);
    } else {
        if (uvria_CSeason_GetSpecificTournamentExists(13)) indice = 13;
        else if (uvria_CSeason_GetSpecificTournamentExists(1)) indice = 1;
        else {
            uvria_xsnprintf(colocacao, 32, u"");
            uvria_xsnprintf(torneio, 56, u"");
            return;
        }
        uvria_xsnprintf(colocacao, 32, u"%s", uvria_CTournament_GetCurRoundString(uvria_CSeason_GetSpecificTournament(indice), false));
    }
    uvria_xsnprintf(torneio, 56, u"%s", uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(indice)), false));
}

/* Vitória, empate ou derrota dos últimos jogos, o mais novo à direita, com traços no que falta. */
static void forma_recente(uvria_letra forma[32])
{
    int32_t jogos = 0;
    for (int32_t turno = uvria_CSeason_GetCurrentTurn(); jogos < JOGOS_RECENTES && turno > 0; --turno) {
        const uvria_Resultado_hub_13 *jogo = uvria_CSeason_GetUserMatchScoreInfo(turno - 1);
        if (!jogo->jogado) continue;
        bool em_casa = jogo->casa == uvria_CSeason_GetUserTeamID();
        uint8_t nossos = em_casa ? jogo->gols_casa : jogo->gols_fora, deles = em_casa ? jogo->gols_fora : jogo->gols_casa;
        uvria_letra antes[16];
        uvria_xsnprintf(antes, 16, u"%s", forma);
        uvria_xsnprintf(forma, 32, u"%s%s", uvria_FTSstring(nossos > deles ? 0x52a : nossos < deles ? 0x52b : 0x540), antes);
        ++jogos;
    }
    for (; jogos < JOGOS_RECENTES; ++jogos) uvria_xstrlcat(forma, u"-", 32);
}

static int32_t cumpridos(int32_t total, const uvria_Objetivo_hub_13 *(*objetivo)(int32_t))
{
    int32_t feitos = 0;
    for (int32_t i = 0; i < total; ++i) feitos += objetivo(i)->estado == 1;
    return feitos;
}

/* _ZN13CFESSeasonHub14GetManagerInfoER5CStat @0024f850
*/
bool uvria_CFESSeasonHub_GetManagerInfo(const void *tela, uvria_CStat_tecnico_13 *ficha)
{
    (void)tela;                         /* a original nem usa a tela */
    if (!uvria_CSeason_GetIsManagerMode()) return false;
    int32_t time = uvria_CSeason_GetUserTeamID();
    uvria_letra colocacao[32], torneio[56], forma[32] = {0};
    colocacao_do_time(time, colocacao, torneio);
    uvria_xsprintf_c(ficha->nome, "%s", uvria_CDataBase_GetTeamName(time, 2, true, -1));
    uvria_xsnprintf(ficha->colocacao, 64, u"%s - %s", colocacao, torneio);
    ficha->time = time;
    uvria_FESU_Capitalize(ficha->nome, ficha->nome, 64);
    const uvria_CTeam *clube = uvria_CDataBase_GetTeamByID(time);
    ficha->cor = clube->uniformes[0].cores[0];
    ficha->cor_texto = clube->uniformes[0].cores[1];
    if (uvria_XMATH_RGBDiff(clube->uniformes[0].cores[0], clube->uniformes[0].cores[1]) / 2 < 165) memcpy(&ficha->cor_texto, clube->uniformes[0].desconhecido_8, sizeof ficha->cor_texto);      /* parecidas demais: usa a terceira */
    forma_recente(forma);
    int32_t do_mes = uvria_CSeason_GetNumMonthlyObjectives(), da_temporada = uvria_CSeason_GetNumSeasonObjectives();
    int32_t mes = cumpridos(do_mes, uvria_CSeason_GetMonthlyObjective), temporada = cumpridos(da_temporada, uvria_CSeason_GetSeasonObjective);
    uvria_xsnprintf(ficha->objetivos_mes, 64, u"%s: %i/%i", uvria_FTSstring(0x9af), mes, do_mes);
    uvria_xsnprintf(ficha->objetivos_temporada, 64, u"%s: %i/%i", uvria_FTSstring(0x6dc), temporada, da_temporada);
    uvria_xsnprintf(ficha->forma, 32, u"%s: %s", uvria_FTSstring(0x272), forma);
    float popularidade = uvria_CSeason_GetUserPopularity();
    uvria_xsnprintf(ficha->popularidade, 32, u"%s: %.2f %%%%", uvria_FTSstring(0x95c), (double)(popularidade * 100.0f));
    return true;
}

/* _ZN13CFESSeasonHub17InitPlayMatchStatEv @00250000
*/
void uvria_CFESSeasonHub_InitPlayMatchStat(uvria_CFESSeasonHub_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CStat_jogo_13 jogo;
    uvria_CStat_tecnico_13 tecnico;
    uvria_CStat_cria_tipo(&jogo, UVRIA_STAT_JOGO);
    uvria_CStat_cria_tipo(&tecnico, UVRIA_STAT_TECNICO);
    bool tem_jogo = uvria_CFESSeasonHub_GetNextFixture(&jogo);
    bool divide = uvria_CFESSeasonHub_GetManagerInfo(este, &tecnico);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel);
    uvria_CFEStatsBox *caixa;
    if (divide) {                       /* o jogo à direita e o técnico à esquerda */
        area.largura *= 0.5f;
        nova_caixa(&este->caixas->itens[CAIXA_TECNICO], uvria_novo(sizeof(uvria_CFEStatsBox), 0, 0), area, 0);
        area.x += uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel) * 0.5f;
        caixa = nova_caixa(&este->caixas->itens[CAIXA_JOGO], uvria_novo(sizeof(uvria_CFEStatsBox), 0, 0), area, 0);
        uvria_CFEStatsBox_AddStat(este->caixas->itens[CAIXA_TECNICO], &tecnico);
        uvria_CFEPanel_AddComponent(painel, &este->caixas->itens[CAIXA_TECNICO]->peca, 0.0f, 0.0f, 7, false, false);
    } else caixa = nova_caixa(&este->caixas->itens[CAIXA_JOGO], uvria_novo(sizeof(uvria_CFEStatsBox), 0, 0), area, 0);
    if (tem_jogo) {
        uvria_xsnprintf(jogo.titulo, TEXTO, u"%s", uvria_FTSstring(0x8e2));
        jogo.data = uvria_CSeason_GetDate(jogo.desconhecido_608);
        uvria_CFEStatsBox_AddStat(caixa, &jogo);
    } else {
        uvria_CStat_13 ficha;
        uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
        uvria_CDateInfo hoje = uvria_CSeason_GetCurrentDate();
        uvria_FESU_GetDateString(ficha.linhas[0], &hoje, true);
        ficha.total = 1;
        uvria_CFEStatsBox_AddStat(caixa, &ficha);
    }
    uvria_CFEPanel_AddComponent(painel, &caixa->peca, 0.0f, 0.0f, 7, false, false);
}

static uvria_CFEStatsBox *caixa_em(uvria_CFEStatsBox **guarda, uvria_CFEPanel *painel, uvria_CFEStatsBox *caixa)
{
    uvria_CFEStatsBox_cria(caixa, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), true);
    *guarda = caixa;
    return caixa;
}

/* _ZN13CFESSeasonHub13InitEmailStatEv @0024fd50
*/
void uvria_CFESSeasonHub_InitEmailStat(uvria_CFESSeasonHub_13 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 1);
    uvria_CStat_13 sem_uso;
    uvria_CStat_cria_tipo(&sem_uso, UVRIA_STAT_TEXTOS);
    if (!uvria_CFESSeasonHub_m_bManagerMode) return;
    int32_t novos = uvria_CSeason_GetUnreadEmailCount();
    uvria_CFEStatsBox **caixa = &este->caixas->itens[CAIXA_EMAILS];
    caixa_em(caixa, painel, uvria_novo(sizeof(uvria_CFEStatsBox), 0, 0));
    int32_t mostrados = novos == 0 ? 1 : novos < MAXIMO_EMAILS ? novos : MAXIMO_EMAILS;
    int32_t total = novos == 0 ? 1 : novos;
    uvria_CStat_13 *fichas = uvria_novo_vetor((uint32_t)total * sizeof *fichas, 0, 0);
    for (int32_t i = 0; i < total; ++i) uvria_CStat_cria(&fichas[i]);
    if (novos == 0) {
        uvria_xstrlcpy(fichas[0].linhas[0], uvria_FTSstring(0x938), LINHA);
        fichas[0].total = 1;
    } else for (int32_t i = 0; i < mostrados; ++i) {
        const uvria_Email_13 *email = uvria_CSeason_GetEmailInfo(i);
        uvria_xstrlcpy(fichas[i].linhas[0], email->remetente, LINHA);
        uvria_CDateInfo quando = email->data;
        uvria_FESU_GetDateString(fichas[i].linhas[1], &quando, true);
        if (email->assunto) uvria_xstrlcpy(fichas[i].linhas[2], email->assunto, LINHA);
        fichas[i].total = email->assunto ? 3 : 2;
    }
    uvria_CFEStatsBox_Setup(*caixa, 2, mostrados, fichas, -1);
    uvria_CFEPanel_AddComponent(painel, &(*caixa)->peca, 0.0f, 0.0f, 0, false, false);
    if (fichas) uvria_apaga_vetor(fichas);
}

static void ultimas_transferencias(uvria_CFEStatsBox *caixa)
{
    void *historico = uvria_CSeason_GetTransferHistory();
    int32_t todas = uvria_CTransferHistory_GetTransferCount(historico);
    int32_t total = todas < TRANSFERENCIAS ? todas : TRANSFERENCIAS;
    if (total <= 0) return;
    uvria_CStat_transferencias_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TRANSFERENCIAS);
    if (!historico) return;
    memcpy(ficha.itens, uvria_CTransferHistory_GetTransferInfo(historico) + (todas - total), (uint32_t)total * sizeof ficha.itens[0]);
    ficha.total = total;
    for (int32_t i = 0; i < total; ++i) {
        uvria_TPlayerInfo jogador;
        ficha.nomes[i][0] = 0;          /* a original mostraria o resto da pilha se a ficha não fosse achada */
        if (uvria_CDataBase_GetPlayerInfo(&jogador, ficha.itens[i].jogador, -2, true, NULL, -1)) uvria_FESU_GetPlayerName(ficha.nomes[i], &jogador, 256.0f);
    }
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* _ZN13CFESSeasonHub17InitTransfersStatEv @00250804
*/
void uvria_CFESSeasonHub_InitTransfersStat(uvria_CFESSeasonHub_13 *este)
{
    if (!uvria_CFESSeasonHub_m_bManagerMode || uvria_CSeason_GetIsInternational()) return;
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 0);
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    int32_t aberta = 0, semanas = 0;
    bool na_janela = uvria_CSeason_GetInTransferWindow(&aberta, &semanas);
    uvria_CFEStatsBox **caixa = &este->caixas->itens[CAIXA_TRANSFERENCIAS];
    uvria_CFEStatsBox *nova = uvria_novo(sizeof *nova, 0, 0);
    nova_caixa(caixa, nova, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), 1);
    uvria_CStat_cria(&ficha);
    escreve_nome(&ficha, 0x838);
    ficha.total = 2;
    uvria_xsnprintf(ficha.linhas[1], LINHA, uvria_FTSstring(na_janela ? 0x7d0 : 0x7dc), semanas);
    uvria_CFEStatsBox_AddStat(*caixa, &ficha);
    uvria_CFEPanel_AddComponent(painel, &(*caixa)->peca, 0.0f, -40.0f, 4, false, false);
    if (na_janela) ultimas_transferencias(*caixa);
}

static bool poe_jogador(uvria_CStat_13 *ficha, int32_t linha, int32_t jogador, int32_t quantos)
{
    uvria_TPlayerInfo dados;
    uvria_letra nome[TEXTO];
    if (!uvria_CDataBase_GetPlayerInfo(&dados, jogador, -2, true, NULL, -1)) return false;
    uvria_xsnprintf(ficha->linhas[linha], LINHA, u"%s - %i", uvria_FESU_GetPlayerName(nome, &dados, 256.0f), quantos);
    return true;
}

/* Os três primeiros em gols ou assistências. */
static void soma_destaques(uvria_CFEStatsBox *caixa, int32_t titulo, const uvria_Estatistica_jogador_3 *jogadores, bool gols)
{
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    memset(&ficha, 0, offsetof(uvria_CStat_13, altura));
    uvria_xsprintf_c(ficha.linhas[0], "%s", uvria_FTSstring(titulo));
    int32_t total = 1;
    for (int32_t i = 0; i < 3; ++i) {
        int32_t quantos = gols ? jogadores[i].gols : jogadores[i].assistencias;
        if (quantos && poe_jogador(&ficha, i + 1, jogadores[i].jogador, quantos)) ++total;
    }
    ficha.total = total;
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* Sem gols nem assistências para mostrar: o próximo jogo da liga. */
static void soma_proximo_da_liga(uvria_CFEStatsBox *caixa)
{
    uvria_CTournament *liga = uvria_CSeason_GetSpecificTournament(0);
    if (!liga || !uvria_CTournament_IsTeamInTournament(liga, uvria_CSeason_GetUserTeamID()) || uvria_CTournament_IsOver(liga)) return;
    uvria_CStat_jogo_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_JOGO);
    uvria_xsnprintf(ficha.titulo, TEXTO, u"%s", uvria_FTSstring(0x1e6));
    uvria_xsnprintf(ficha.torneio, LINHA, u"%s", uvria_FESU_GetTournamentName_indice(0, false));
    uvria_Confronto_hub_13 jogo;
    if (!uvria_CTournament_GetCurRoundTeamFixture(liga, uvria_CSeason_GetUserTeamID(), &jogo)) return;
    ficha.casa = jogo.casa;
    ficha.fora = jogo.fora;
    uvria_TTurnInfo rodada;
    int32_t turno;
    uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(0, &rodada, &turno);
    ficha.data = uvria_CSeason_GetDate(turno);
    uvria_CFEStatsBox_AddStat(caixa, &ficha);
}

/* _ZN13CFESSeasonHub19GetStatisticsStats2EP11CFEStatsBox @002513d0
*/
void uvria_CFESSeasonHub_GetStatisticsStats2(uvria_CFEStatsBox *caixa)
{
    uvria_Estatisticas_equipe_3 time;
    uvria_CSeason_GetOverallUserStats(&time);
    uvria_Estatistica_jogador_3 *j = time.jogadores;
    uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerAppearances);
    if (j[0].desconhecido_2[3] != 0) {
        uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerGoals);
        bool tem_gols = j[0].gols != 0;
        if (tem_gols) soma_destaques(caixa, 0x6df, j, true);
        uvria_MCU_InsertionSortTTournamentPlayerStat(j, 32, uvria_MCU_GetPlayerAssists);
        if (j[0].assistencias) soma_destaques(caixa, 0x81a, j, false);
        if (tem_gols || j[0].assistencias) return;
    }
    soma_proximo_da_liga(caixa);
}

static void avisa(int32_t titulo, int32_t texto)
{
    const uvria_letra *t = uvria_FTSstring(titulo);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, t, uvria_FTSstring(texto), 0, NULL, 0, 128, false);
}

static void abre_escalacao(void)
{
    uvria_CFESLineup_modo = 0;
    uvria_CFESLineup_modo_tecnico = 0;
    uvria_FE_ForwardToScreen(4, true, &uvria_CSeason_ms_cTeam, NULL);
}

/* Opção escolhida no menu; verdadeiro quando ainda falta ver os botões de baixo. */
static bool escolhe(int32_t opcao)
{
    if (!uvria_CFESSeasonHub_m_bManagerMode) {
        int32_t torneio = uvria_MCU_GetTournamentIndex(uvria_CSeason_GetCurCompMask());
        if (opcao == 0) uvria_CFESSeasonHub_ContinueProcess(0, NULL);
        else if (opcao == 1) abre_escalacao();
        else if (opcao == 2) {
            uvria_CSeason_SetDisplayTournIndex(torneio);
            uvria_CTournament_HasStarted(uvria_CSeason_GetSpecificTournament(torneio));
            uvria_FE_ForwardToScreen(48, true, NULL, NULL);
        } else return true;
        return false;
    }
    switch (opcao) {
    case 0: uvria_CFESSeasonHub_ContinueProcess(0, NULL); return false;
    case 1: abre_escalacao(); return false;
    case 2: uvria_FE_ForwardToScreen(51, true, NULL, NULL); return false;
    case 3:
        uvria_CTransfers_DefaultSearchCriteria();
        uvria_FE_ForwardToScreen(57, true, &uvria_CSeason_ms_cTeam, NULL);
        return false;
    case 4: uvria_FE_ForwardToScreen(53, true, &uvria_CSeason_ms_cTeam, NULL); return false;
    case 5:
        if (uvria_CSeason_GetEmailCount() == 0) {
            avisa(0x77f, 0x8c3);
            return false;
        }
        uvria_CFESSeasonEmails_ms_bForwardOnly = false;
        uvria_CSeason_SetShownFirstEmails(true);
        uvria_FE_Switch(47, true, &uvria_CSeason_ms_cTeam, NULL);
        return true;
    default: return true;
    }
}

static void mostra_video(uvria_CFESSeasonHub_13 *este)
{
    if (!uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 3)) {
        avisa(0x93b, 0x701);
        return;
    }
    if (uvria_SNDFE_Music_pSource) {
        uvria_SNDFE_Music_Pause();
        este->desconhecido_104 = 0;
    }
    uvria_SNDFE_PlaySFX(40, 1.0f);
    uvria_FE_bRewardedVideoTriggered = true;
    uvria_FE_bRewardedVideoAwardTicket = false;
    uvria_CContext_DisplayVideoAd(false, 3);
}

/* ContinueProcess não usa os parâmetros; a original deixa neles o que estiver nos registradores. */
/* _ZN13CFESSeasonHub7ProcessEv @0024ee60
*/
void uvria_CFESSeasonHub_Process(uvria_CFESSeasonHub_13 *este)
{
    uvria_CContext_CheckNewConfigFile();
    uvria_CLeaderboardDownload_ProcessDownload();
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESSeasonHub_ms_bResetMyClub) {
        uvria_CFESSeasonHub_InitStats(este);
        uvria_CFESSeasonHub_ms_bResetMyClub = false;
    }
    int32_t caixas = uvria_CFESSeasonHub_m_bManagerMode ? 7 : 4;
    for (int32_t i = 0; i < caixas; ++i) {
        uvria_CFEStatsBox *caixa = este->caixas->itens[i];
        if (caixa) caixa->peca.vt->Process(&caixa->peca);
    }
    if (este->menu->peca.vt->Process(&este->menu->peca) && !escolhe(este->menu->selecao)) return;
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case 0: uvria_CFESSeasonHub_ContinueProcess(0, NULL); break;
    case 1: uvria_CFESSeasonHub_Backout(); break;
    case 6:
        if (uvria_CFESSeasonHub_m_bManagerMode) avisa(0x794, 0x8e5);
        else avisa(0x16f, 0x8e6);
        break;
    case 21: mostra_video(este); break;
    }
}
