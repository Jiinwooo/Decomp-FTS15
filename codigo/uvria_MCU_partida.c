/* A partida de um torneio da carreira (MCU_*): monta o jogo (horário, tempo, estádio) e cuida do que vem depois do apito final. */
#include "uvria_CTournament_11.h"
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_Partida_12.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_11 uvria_MC_tTournamentGeneratedInfo[UVRIA_TORNEIOS_11];
UVRIA_JOGO(MC_tCurrentRoundUserScores) extern uvria_Rodada_11 uvria_MC_tCurrentRoundUserScores;
UVRIA_JOGO(MC_bChangeJobs) extern bool uvria_MC_bChangeJobs;
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(FE_bPlayedGame) extern bool uvria_FE_bPlayedGame;
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
typedef struct { uvria_Rodada_11 *rodada; uvria_Classificacao_11 *tabela; bool liga; int32_t rodadas; } uvria_PlacaresDaRodada;
UVRIA_TAMANHO32(uvria_PlacaresDaRodada, 0x10);
UVRIA_JOGO(STAT_tScores) extern uvria_PlacaresDaRodada uvria_gols_stat;

typedef struct {                        /* TSeasonMatchScoreInfo */
    bool jogada;
    int16_t times[2];                   /* 2 */
    uint8_t gols[2], resultado[2];      /* 6, 8: resultado 2 = passou nos pênaltis */
    struct { uint16_t jogador; uint8_t minuto; bool contra; } autores[2][UVRIA_GOLS_POR_TIME_11];
} uvria_PlacarDaPartida;
UVRIA_TAMANHO_FIXO(uvria_PlacarDaPartida, 0xfa);
typedef struct { int32_t torneio; bool eliminado, campeao; } uvria_DepoisDaPartida;     /* TSeasonMatchOtherInfo */
typedef struct {                        /* CSeasonPerTurnInfo */
    bool achou_proxima;
    uvria_PlacarDaPartida placar;
    uvria_DepoisDaPartida outros;       /* 0xfc */
    bool simulou_ultima;
    int32_t creditos_objetivos, xp_objetivos;
    bool desconhecido_110;
} uvria_TurnoDoUsuario;
UVRIA_LAYOUT_FIXO(uvria_TurnoDoUsuario, creditos_objetivos, 0x108);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_TurnoDoUsuario uvria_MC_tPerTurnInfo;
typedef struct { int32_t minuto; bool contra; } uvria_MinutoDoGol;     /* TGoalTime */

UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern bool uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason12GetStartTurnEv) extern int32_t uvria_CSeason_GetStartTurn(void);
UVRIA_JOGO(_ZN7CSeason10GetEndTurnEv) extern int32_t uvria_CSeason_GetEndTurn(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo) extern void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *info);
UVRIA_JOGO(_ZN7CSeason19GetCurFriendlyIndexEv) extern int32_t uvria_CSeason_GetCurFriendlyIndex(void);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern uvria_Torneio_11 *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN7CSeason23GetDomCupIDFromSeasonIDE9ESeasonID) extern int32_t uvria_CSeason_GetDomCupIDFromSeasonID(int32_t temporada);
UVRIA_JOGO(_ZN7CSeason23ProcessPostMatchTeamManEv) extern void uvria_CSeason_ProcessPostMatchTeamMan(void);
UVRIA_JOGO(_ZN7CSeason8PlayTurnER21TSeasonMatchOtherInfob) extern void uvria_CSeason_PlayTurn(uvria_DepoisDaPartida *outros, bool simular);
UVRIA_JOGO(_ZN7CSeason24SetTournamentFinishRoundE18EScheduleMatchType) extern void uvria_CSeason_SetTournamentFinishRound(int32_t jogos);
UVRIA_JOGO(_ZN7CSeason23GetTournamentWinCreditsERbS0_) extern int32_t uvria_CSeason_GetTournamentWinCredits(bool *liga, bool *campeao);
UVRIA_JOGO(_ZN7CSeason18GetCurGateReceiptsEv) extern int32_t uvria_CSeason_GetCurGateReceipts(void);
UVRIA_JOGO(_ZN7CSeason18SetCurGateReceiptsEi) extern void uvria_CSeason_SetCurGateReceipts(int32_t valor);
UVRIA_JOGO(_ZN7CSeason19CalculateAttendanceEv) extern int32_t uvria_CSeason_CalculateAttendance(void);
UVRIA_JOGO(_ZN7CSeason21CalculateGateReceiptsEi) extern int32_t uvria_CSeason_CalculateGateReceipts(int32_t publico);
UVRIA_JOGO(_ZN7CSeason8AddMoneyE11EIncomeTypeibbb) extern void uvria_CSeason_AddMoney(int32_t tipo, int32_t valor, bool salvar, bool efeito, bool so_dinheiro);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern void *uvria_CSeason_GetStadiumInfo(void);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(const void *estadio, uvria_AmbienteDaPartida *config, bool pronto);
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_AmbienteDaPartida *config);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(const uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_Classificacao_11 *uvria_CTournament_GetLeagueTable(const uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_Torneio_11 *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_Rodada_11 *uvria_CTournament_GetPrevRoundInfo(const uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(const uvria_Torneio_11 *este, uvria_RodadaBasica_11 *sai);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ev) extern uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_11 *este);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_11 *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv) extern bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(const uvria_TurnoDoUsuario *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv) extern uvria_PlacarDaPartida *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_TurnoDoUsuario *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24SetCurUserMatchScoreInfoE21TSeasonMatchScoreInfo) extern void uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(uvria_TurnoDoUsuario *este, uvria_PlacarDaPartida placar);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24SetCurUserMatchOtherInfoE21TSeasonMatchOtherInfo) extern void uvria_CSeasonPerTurnInfo_SetCurUserMatchOtherInfo(uvria_TurnoDoUsuario *este, uvria_DepoisDaPartida outros);
UVRIA_JOGO(_ZN17CManagerModeStats17IncTournamentWinsE13ETournamentIDi) extern void uvria_CManagerModeStats_IncTournamentWins(uvria_NumerosDoTreinador *este, int32_t torneio, int32_t time);
UVRIA_JOGO(_Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime) extern void uvria_STAT_GetGoalTimes(int32_t lado, uvria_Ficha_12 *jogador, int32_t *quantidade, uvria_MinutoDoGol *gols);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern const uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_Z23FE_EndOfMatchFlowCommonb) extern void uvria_FE_EndOfMatchFlowCommon(bool ignorar);
UVRIA_JOGO(_Z18FE_LogFlurryEventsv) extern void uvria_FE_LogFlurryEvents(void);
UVRIA_JOGO(_Z23FE_SetNextForwardScreenib) extern void uvria_FE_SetNextForwardScreen(int32_t tela, bool animar);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int32_t uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t valor, int32_t a, int32_t b, int32_t inicio, int32_t fim);
UVRIA_JOGO(_Z22MCU_IsTournamentDomCup13ETournamentID) extern bool uvria_MCU_IsTournamentDomCup(int32_t torneio);
UVRIA_JOGO(_Z32MCU_IsTournamentInternationalCup13ETournamentID) extern bool uvria_MCU_IsTournamentInternationalCup(int32_t torneio);
UVRIA_JOGO(_Z14MCU_GetWeatherv) extern int32_t uvria_MCU_GetWeather(void);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int32_t jogador, int32_t lado);
UVRIA_JOGO(_ZN10CGameSetup21SetFixedPlayerControlEib) extern void uvria_CGameSetup_SetFixedPlayerControl(int32_t lado, bool fixo);
UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
UVRIA_JOGO(_ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb) extern void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(uvria_CProfileGameSettings *este, bool sorteia_bola);
UVRIA_JOGO(_ZN11CMatchSetup32SetAdjustDifficultyForTeamRatingEb) extern void uvria_CMatchSetup_SetAdjustDifficultyForTeamRating(bool liga);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int32_t casa, int32_t fora, uvria_CTeamManagement *tecnico_casa, uvria_CTeamManagement *tecnico_fora, bool ajusta, bool a, int32_t b);
UVRIA_JOGO(_ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchInitMatchCallBack(void (*aviso)(void));
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*aviso)(void));
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int32_t lado, const uvria_TControlSettings *controle);
UVRIA_JOGO(_ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri) extern void uvria_CMatchSetup_SetMatchEnvironment(const uvria_TMatchDateTime *data, const uvria_AmbienteDaPartida *ambiente, int32_t clima, int32_t publico);
UVRIA_JOGO(_ZN11CMatchSetup7SetBallE5EBall) extern void uvria_CMatchSetup_SetBall(int32_t bola);
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int32_t modo, int32_t a, bool b, int32_t tipo_jogo, int32_t c, int32_t d, bool e);
UVRIA_JOGO(_ZN11CMatchSetup17RandomiseSettingsEv) extern void uvria_CMatchSetup_RandomiseSettings(void);

extern void qsort(void *lista, size_t quantos, size_t tamanho, int (*compara)(const void *, const void *));
enum { UVRIA_JOGO_UNICO_ID = 9, UVRIA_BIT_LIGA = 1, UVRIA_BIT_COPA_PRINCIPAL = 2 };
static bool jogo_de_copa(uint32_t jogos) { return jogos != 1 && jogos != 4 && jogos != 8 && jogos != 0x2000; }
static int32_t torneio_de_agora(void) { return uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament()); }

/* _Z18MCU_MatchStateInitv @003577b8 : o quadro de placares ao vivo mostra o torneio de agora
*/
void uvria_MCU_MatchStateInit(void)
{
    uvria_gols_stat.rodada = &uvria_MC_tCurrentRoundUserScores;
    uvria_gols_stat.tabela = uvria_CTournament_GetLeagueTable(uvria_CSeason_GetActiveTournament());
    uvria_gols_stat.rodadas = uvria_CTournament_GetNumRounds(uvria_CSeason_GetActiveTournament());
    int32_t id = torneio_de_agora();
    uvria_gols_stat.liga = id == 0 || id == 4 || (id >= 0xa && id <= 0x18 && !(id & 1)) || (id >= 0x1c && id <= 0x24) || (id >= 0x27 && id <= 0x2d && (id & 1));
}

/* a chance de o jogo ser à noite, de 0 a 100, pela liga (ESeasonID) e pelo tipo de jogo */
static int32_t chance_na_liga(int32_t temporada, bool turno_impar)
{
    static const struct { uint8_t par, impar; } chances[9] = { {10, 100}, {65, 100}, {60, 100}, {95, 100}, {10, 100}, {35, 100}, {10, 100}, {45, 100}, {65, 50} };
    if ((uint32_t)temporada > 8) return 50;
    return turno_impar ? chances[temporada].impar : chances[temporada].par;
}
static int32_t chance_na_copa(int32_t temporada, bool final, bool semifinal)
{
    switch (temporada) {
    case 0: return final || semifinal ? 0 : 30;
    case 1: case 3: case 4: case 5: return 100;
    case 2: return final ? 100 : 90;
    case 6: case 8: return 0;
    case 7: return final ? 0 : 95;
    }
    return 50;
}
/* _Z16MCU_GetTimeOfDayv @00358b38 : data e hora do jogo. A semente é a data, para dar sempre o mesmo horário
*/
uvria_TMatchDateTime uvria_MCU_GetTimeOfDay(void)
{
    uvria_TMatchDateTime sai;
    uvria_RodadaBasica_11 rodada;
    uvria_TTurnInfo turno;
    int32_t semente = uvria_XSYS_RandomGetSeed(), chance;
    uvria_CDateInfo data = uvria_CSeason_GetCurrentDate();
    uvria_XSYS_RandomSetSeed(data.dia + data.mes + data.ano);
    sai.desconhecido_14 = 0;
    sai.ano = data.ano;
    sai.mes = data.mes;
    sai.dia = data.dia;
    bool impar = uvria_CSeason_GetCurrentTurn() & 1, final = false, semifinal = false;
    uvria_CSeason_GetCurrentTurnMatchInfo(&turno);
    uvria_TTournamentRoundInfoBasic_cria_vazia(&rodada);
    uvria_CTournament_GetCurRoundInfo(uvria_CSeason_GetActiveTournament(), &rodada);
    if (jogo_de_copa(turno.jogos)) {
        final = rodada.total == 2 && torneio_de_agora() != UVRIA_JOGO_UNICO_ID;
        semifinal = rodada.total == 4;
    }
    if (turno.jogos == UVRIA_BIT_COPA_PRINCIPAL) chance = chance_na_copa(uvria_CSeason_GetSeasonID(), final, semifinal);
    else if (turno.jogos == UVRIA_BIT_LIGA) chance = chance_na_liga(uvria_CSeason_GetSeasonID(), impar);
    else chance = impar ? 100 : 0;
    if (uvria_XSYS_Random(100) < chance) { sai.hora = 19; sai.minuto = 45; }
    else {
        int32_t n = uvria_XSYS_Random(3);
        sai.hora = n == 0 ? 12 : n == 1 ? 15 : 17;
        sai.minuto = n == 0 ? 45 : 0;
    }
    uvria_XSYS_RandomSetSeed(semente);
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
    return sai;
}

static bool vai_a_penaltis(void)
{
    uvria_TTurnInfo turno;
    uvria_CSeason_GetCurrentTurnMatchInfo(&turno);
    if (torneio_de_agora() == UVRIA_JOGO_UNICO_ID) return uvria_CSeason_GetCurFriendlyIndex() == 1;
    return jogo_de_copa(turno.jogos) && (turno.desconhecido_4 == 0 || turno.desconhecido_4 == 2);
}
/* _Z31MCU_ShouldCurMatchGoToPenaltiesv @003588d4 : jogo único (0) ou de volta (2) de copa
*/
bool uvria_MCU_ShouldCurMatchGoToPenalties(void) { return vai_a_penaltis(); }

/* _Z15QSortTeamRatingPKvS0_ @0035a5b8 : a original não compara nada, então a lista fica como está no torneio */
int32_t uvria_QSortTeamRating(const void *a, const void *b) { (void)a; (void)b; return 0; }

/* de quem é o estádio da final. -1 = não tem estádio fixo */
static int32_t estadio_da_copa(int32_t torneio, bool nacional)
{
    static const struct { uint8_t torneio, time; } nacionais[] = { {1, 0xd4}, {0xb, 0xd1}, {0xd, 200}, {0xf, 199}, {0x11, 0xc9}, {0x13, 0xca}, {0x15, 0xd5}, {0x17, 0xe3}, {0x19, 0xde} };
    static const struct { uint8_t torneio, time; } outros[] = { {5, 0xd4}, {0x1b, 0xde}, {0x25, 0xd1}, {0x26, 0xd1}, {0x28, 0xe6}, {0x37, 0xe6}, {0x2a, 0xe7}, {0x38, 0xe7}, {0x2c, 0xde}, {0x39, 0xde},
        {0x2e, 0xe4}, {0x3a, 0xe4}, {0x2f, 0xd2}, {0x30, 0xd2} };
    if (nacional) { for (uint32_t i = 0; i < sizeof nacionais / sizeof *nacionais; i++) if (nacionais[i].torneio == torneio) return nacionais[i].time; }
    else for (uint32_t i = 0; i < sizeof outros / sizeof *outros; i++) if (outros[i].torneio == torneio) return outros[i].time;
    return -1;
}

int32_t uvria_MCU_GetNeutralStadiumTeamID(int32_t torneio, int32_t casa, int32_t fora)
{
    int32_t times[UVRIA_CANDIDATOS_11];         /* guarda: na original cabiam 48 */
    uvria_TTurnInfo turno;
    uvria_CSeason_GetCurrentTurnMatchInfo(&turno);      /* sobra da original */
    int32_t fixo = estadio_da_copa(torneio, uvria_MCU_IsTournamentDomCup(torneio));
    if (fixo >= 0) return fixo;
    if (torneio == 7) return uvria_MCU_GetNeutralStadiumTeamID(uvria_CSeason_GetDomCupIDFromSeasonID(uvria_CSeason_GetSeasonID()), casa, fora);
    if (torneio == 3 || torneio == 8) torneio = 2;
    else if (torneio == 0x31) torneio = 6;
    const uvria_TorneioGerado_11 *gerado = uvria_MC_tTournamentGeneratedInfo + torneio;
    int32_t total = gerado->total > UVRIA_CANDIDATOS_11 ? UVRIA_CANDIDATOS_11 : gerado->total;
    for (int32_t i = 0; i < total; i++) times[i] = gerado->times[i];
    qsort(times, (size_t)total, sizeof *times, uvria_QSortTeamRating);
    for (int32_t i = 0; i < total; i++) if (times[i] != casa && times[i] != fora) return times[i];
    return casa;                                /* guarda: a original seguia para fora da lista */
}

/* passa os gols de um time para o placar; os contra vão para a lista do outro */
static void anota_gols(uvria_PlacarDaPartida *placar, int32_t lado, int32_t total[2])
{
    for (int32_t i = 0; ; i++) {
        int32_t time = lado ? uvria_tGame.vez ^ 1 : uvria_tGame.vez, quantos = 0;
        uvria_MinutoDoGol gols[64];
        if (i >= uvria_tGame.times[time].total_jogadores) return;
        memset(gols, 0, sizeof gols);
        uvria_Ficha_12 *ficha = uvria_tGame.times[time].elenco + i;
        uvria_STAT_GetGoalTimes(time, ficha, &quantos, gols);
        for (int32_t k = 0; k < quantos; k++) {
            int32_t dono = gols[k].contra ? 1 - lado : lado, n = total[dono];
            if (n >= UVRIA_GOLS_POR_TIME_11) return;        /* guarda: a original só olhava o limite de quem joga */
            placar->autores[dono][n].jogador = (uint16_t)ficha->id;
            placar->autores[dono][n].minuto = (uint8_t)gols[k].minuto;
            /* Defeito original: o gol contra do visitante marca o lugar errado na lista da casa */
            if (gols[k].contra) placar->autores[dono][lado ? total[1] : n].contra = true;
            total[dono]++;
            if (total[lado] == UVRIA_GOLS_POR_TIME_11) return;
        }
        if (lado && total[1] == UVRIA_GOLS_POR_TIME_11) return;
    }
}
static void guarda_placar(void)
{
    uvria_PlacarDaPartida placar;
    int32_t casa = uvria_tGame.vez, fora = casa ^ 1, total[2] = { 0, 0 };
    memset(&placar, 0, sizeof placar);
    placar.jogada = true;
    placar.times[0] = (int16_t)uvria_tGame.times[casa].id;
    placar.times[1] = (int16_t)uvria_tGame.times[fora].id;
    placar.gols[0] = uvria_tGame.placar[casa];
    placar.gols[1] = uvria_tGame.placar[fora];
    for (int32_t i = 0; i < UVRIA_GOLS_POR_TIME_11; i++) placar.autores[0][i].jogador = placar.autores[1][i].jogador = 0xffff;
    if (uvria_tGame.gols_disputa[casa] > uvria_tGame.gols_disputa[fora]) placar.resultado[0] = 2;
    else if (uvria_tGame.gols_disputa[casa] < uvria_tGame.gols_disputa[fora]) placar.resultado[1] = 2;
    if (!uvria_CSeason_GetSimmingSeason()) {
        anota_gols(&placar, 0, total);
        anota_gols(&placar, 1, total);
    }
    uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo, placar);
}
static void mostra_placar_simulado(void)
{
    const uvria_PlacarDaPartida *placar = uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo);
    for (int32_t i = 0; i < 2; i++) uvria_tGame.placar[i] = placar->gols[i];
    uvria_tGame.gols_disputa[0] = (placar->resultado[0] & 2) != 0;
    uvria_tGame.gols_disputa[1] = !(placar->resultado[0] & 2) && (placar->resultado[1] & 2);
}

enum { UVRIA_RECEITA_BILHETERIA = 2, UVRIA_TELA_NUMEROS_DA_PARTIDA = 0x10 };
/* _Z28MCU_TournamentEndOfMatchFlowv @00358178 : guarda o placar, roda o turno, paga a bilheteria e escolhe a próxima tela

 *   ret(uvria_CSeason_GetSimmingSeason)=0,0,0,1 uvria_STAT_GetGoalTimes.quantidade=0,0,1,2,5 uvria_STAT_GetGoalTimes.gols.contra=0,0,1 uvria_STAT_GetGoalTimes.gols.minuto=0..120
 *   ret(uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo)=! uvria_MC_bChangeJobs=0,0,1 uvria_MC_bSearchJobs=0,0,1 ret(uvria_CSeason_GetTournamentWinCredits)=0,5
 *   uvria_CSeason_PlayTurn.outros.eliminado=0,1 uvria_CSeason_PlayTurn.outros.campeao=0,1 */
void uvria_MCU_TournamentEndOfMatchFlow(void)
{
    uvria_FE_bPlayedGame = true;
    bool simulou = uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo), liga, campeao;
    uvria_FE_EndOfMatchFlowCommon(simulou);
    if (simulou) mostra_placar_simulado();
    else guarda_placar();
    if (!uvria_MC_bChangeJobs && !uvria_MC_bSearchJobs) uvria_CSeason_ProcessPostMatchTeamMan();
    uvria_TTurnInfo turno;
    uvria_CSeason_GetCurrentTurnMatchInfo(&turno);
    uvria_DepoisDaPartida outros = { torneio_de_agora(), false, false };
    uvria_CSeason_PlayTurn(&outros, true);
    if (outros.eliminado) uvria_CSeason_SetTournamentFinishRound((int32_t)turno.jogos);
    if (uvria_CSeason_GetIsManagerMode() && outros.campeao)
        uvria_CManagerModeStats_IncTournamentWins(&uvria_MP_cMyProfile.estatisticas.treinador, outros.torneio, uvria_CSeason_GetUserTeamID());
    uvria_CSeasonPerTurnInfo_SetCurUserMatchOtherInfo(&uvria_MC_tPerTurnInfo, outros);
    if (!uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo) && !uvria_CSeason_GetSimmingSeason()) uvria_FE_LogFlurryEvents();
    if (uvria_CSeason_GetTournamentWinCredits(&liga, &campeao)) uvria_CCredits_ms_bDuringMatchCredits = true;
    int32_t bilheteria = uvria_CSeason_GetCurGateReceipts();
    if (uvria_CSeason_GetIsManagerMode()) uvria_CSeason_AddMoney(UVRIA_RECEITA_BILHETERIA, bilheteria, false, true, false);
    uvria_CSeason_Save(false, NULL);
    if (uvria_CSeason_GetSimmingSeason() || uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo)) return;
    if (!uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(&uvria_MC_tPerTurnInfo)) {
        uvria_CFESMatchStats_ms_eMode = 2;
        uvria_FE_SetNextForwardScreen(UVRIA_TELA_NUMEROS_DA_PARTIDA, true);
        return;
    }
    uvria_FE_SetFlowStep(uvria_CSeason_GetIsManagerMode() ? 6 : 5);
    uvria_FE_FlowForward();
}

typedef struct { int32_t modo, subtipo, gols_ida[2]; bool prorroga; } uvria_JogoDoTorneio;
static int32_t fase_da_copa(uint8_t times)
{
    if (times == 2 && torneio_de_agora() != UVRIA_JOGO_UNICO_ID) return 3;
    return times == 4 ? 4 : times == 8 ? 5 : 0;
}
/* jogo único (fase 0), ida (1), volta (2) ou outro. Na volta vão junto os gols da ida */
static void jogo_da_copa(uvria_JogoDoTorneio *jogo, int32_t fase, int32_t casa, uint8_t times)
{
    jogo->modo = fase >= 0 && fase <= 2 ? 4 + fase : 3;
    jogo->prorroga = fase == 0 || fase == 2;
    if (fase == 2) {
        const uvria_Rodada_11 *ida = uvria_CTournament_GetPrevRoundInfo(uvria_CSeason_GetActiveTournament());
        for (int32_t i = 0; i < ida->total; i++) {
            if (ida->times[i] != casa) continue;
            jogo->gols_ida[0] = ida->gols[i & ~1];
            jogo->gols_ida[1] = ida->gols[i | 1];
        }
    }
    jogo->subtipo = fase_da_copa(times);
}
/* na liga, é jogo grande se os dois estão no primeiro quarto da tabela */
static void jogo_da_liga(uvria_JogoDoTorneio *jogo, const uvria_RodadaBasica_11 *rodada, int32_t casa, int32_t fora)
{
    int32_t quarto = rodada->grupos ? rodada->total / rodada->grupos / 4 : 0;       /* guarda: a original dividia por zero */
    int32_t lugar_casa = uvria_CTournament_GetTeamLeaguePos(uvria_CSeason_GetActiveTournament(), casa);
    int32_t lugar_fora = uvria_CTournament_GetTeamLeaguePos(uvria_CSeason_GetActiveTournament(), fora);
    jogo->subtipo = lugar_casa < quarto && lugar_fora < quarto;
    jogo->modo = 3;
}
static bool campo_neutro(const uvria_Torneio_11 *torneio, uint8_t times)
{
    if (uvria_MCU_IsTournamentInternationalCup(uvria_CTournament_GetID(torneio))) return true;
    if (times == 2) return torneio_de_agora() != UVRIA_JOGO_UNICO_ID;
    return times == 4 && uvria_CSeason_GetActiveTournamentIndex() == 3;
}
/* devolve o público */
static int32_t escolhe_estadio(uvria_AmbienteDaPartida *ambiente, bool neutro, int32_t casa, int32_t fora)
{
    int32_t publico, renda = 0;
    if (neutro) {
        memcpy(ambiente, uvria_CDataBase_GetTeamByID(uvria_MCU_GetNeutralStadiumTeamID(torneio_de_agora(), casa, fora))->desenho, sizeof *ambiente);
        publico = uvria_CGfxEnv_GetStadiumCapacity(ambiente);
        uvria_CSeason_SetCurGateReceipts((int32_t)((float)publico * 30.0f * 0.5f));
    } else if (uvria_CSeason_GetUserTeamID() == casa) {
        publico = uvria_CSeason_CalculateAttendance();
        if (uvria_CSeason_GetIsManagerMode() && !uvria_CSeason_GetIsInternational()) renda = uvria_CSeason_CalculateGateReceipts(publico);
        uvria_CSeason_SetCurGateReceipts(renda);
        uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_CSeason_GetStadiumInfo(), ambiente, false);
    } else {
        uvria_CSeason_SetCurGateReceipts(0);
        memcpy(ambiente, uvria_CDataBase_GetTeamByID(casa)->desenho, sizeof *ambiente);
        publico = uvria_CGfxEnv_GetStadiumCapacity(ambiente);
    }
    return publico;
}
static void escolhe_times(int32_t casa, int32_t fora)
{
    uvria_CTeamManagement *tecnicos[2] = { NULL, NULL };
    int32_t lado = 0, reforco = 0;
    if (uvria_CSeason_GetUserTeamID() == casa) tecnicos[0] = uvria_CSeason_GetTeamManagement();
    else if (uvria_CSeason_GetUserTeamID() == fora) { lado = 1; tecnicos[1] = uvria_CSeason_GetTeamManagement(); }
    uvria_CGameSetup_SetPlayerSide(0, lado);
    for (int32_t i = 1; i < 4; i++) uvria_CGameSetup_SetPlayerSide(i, UVRIA_LADO_NINGUEM);
    if (uvria_MC_bChangeJobs || uvria_MC_bSearchJobs) return;
    int32_t turno = uvria_CSeason_GetCurrentTurn(), inicio = uvria_CSeason_GetStartTurn(), fim = uvria_CSeason_GetEndTurn();
    if (turno - inicio > 4) reforco = uvria_XMATH_InterpolateClamp(turno, inicio + 4, fim, 5, 30);
    uvria_CMatchSetup_SetMatchTeams(casa, fora, tecnicos[0], tecnicos[1], false, true, reforco);
}

/* _Z24MCU_SetupTournamentMatchiib @003579d4 : deixa pronto o próximo jogo do torneio ativo

 *   uvria_CSeason_GetCurrentTurnMatchInfo.info.jogos=1,2,2,4,8,0x2000,0x20,0x10 uvria_CSeason_GetCurrentTurnMatchInfo.info.desconhecido_4=0..3 ret(uvria_CTournament_GetID)=9,1,2,3 ret(uvria_CSeason_GetCurFriendlyIndex)=0,1
 *   uvria_CTournament_GetCurRoundInfo.sai.total=2,2,4,8,16 uvria_CTournament_GetCurRoundInfo.sai.grupos=1,2 ret(uvria_CTournament_GetTeamLeaguePos)=0,0,1,5 ret(uvria_CTournament_GetPrevRoundInfo)=! ret(uvria_CTournament_GetPrevRoundInfo.total)=0,2,4
 *   ret(uvria_CTournament_GetPrevRoundInfo.times)=1..3 ret(uvria_CTournament_GetPrevRoundInfo.gols)=[4] ret(uvria_CSeason_GetActiveTournamentIndex)=0,3,10 ret(uvria_CSeason_GetCurrentDate.mes)=0..12 uvria_tGame.times.id=1..3
 *   ret(uvria_MCU_IsTournamentInternationalCup)=0,0,0,1 ret(uvria_CGfxEnv_GetStadiumCapacity)=0..99999 */
void uvria_MCU_SetupTournamentMatch(int32_t casa, int32_t fora, bool simula)
{
    uvria_RodadaBasica_11 rodada;
    uvria_TTurnInfo turno;
    uvria_JogoDoTorneio jogo = { 2, 0, { 0, 0 }, false };
    uvria_AmbienteDaPartida ambiente;
    uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.opcoes, false);
    uvria_TTournamentRoundInfoBasic_cria_vazia(&rodada);
    uvria_CTournament_GetCurRoundInfo(uvria_CSeason_GetActiveTournament(), &rodada);
    uvria_CSeason_GetCurrentTurnMatchInfo(&turno);
    uvria_CMatchSetup_SetAdjustDifficultyForTeamRating(uvria_CSeason_GetActiveTournamentIndex() != 10);
    escolhe_times(casa, fora);
    uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_MCU_MatchStateInit);
    uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_MCU_TournamentEndOfMatchFlow);
    uvria_CMatchSetup_ms_tInfo.conquistas = &uvria_MP_cMyProfile.conquistas;
    uvria_MP_cMyProfile.conquistas.conquistas.desconhecido_4 = 1;
    if (!simula) {
        uvria_CGameSetup_SetFixedPlayerControl(0, false);
        uvria_CGameSetup_SetFixedPlayerControlID(0, -1);
        const uvria_CProfileGameSettings *op = &uvria_MP_cMyProfile.opcoes;
        uvria_TControlSettings controle = { 0, { op->desconhecido_70, op->desconhecido_71, op->desconhecido_72, op->desconhecido_73 }, op->desconhecido_74, { 0, 0, 0 }, -1 };
        uvria_CMatchSetup_SetMatchControlsSinglePlayer(uvria_CSeason_GetUserTeamID() != uvria_tGame.times[0].id, &controle);
    }
    bool penaltis = vai_a_penaltis();
    const uvria_Torneio_11 *torneio = uvria_CSeason_GetActiveTournament();
    if (uvria_CTournament_GetID(torneio) == UVRIA_JOGO_UNICO_ID) {
        jogo.prorroga = uvria_CSeason_GetCurFriendlyIndex() == 1;
        jogo.subtipo = jogo.prorroga ? 3 : 0;
    } else if (jogo_de_copa(turno.jogos)) jogo_da_copa(&jogo, turno.desconhecido_4, casa, rodada.total);
    else jogo_da_liga(&jogo, &rodada, casa, fora);
    bool neutro = campo_neutro(torneio, rodada.total);
    int32_t clima = uvria_CSeason_GetIsManagerMode() ? uvria_MCU_GetWeather() : UVRIA_CLIMA_SORTEIA;
    uvria_TMatchDateTime quando = uvria_MCU_GetTimeOfDay();
    int32_t publico = escolhe_estadio(&ambiente, neutro, casa, fora);
    uvria_CMatchSetup_SetMatchEnvironment(&quando, &ambiente, clima, publico);
    uvria_CDateInfo hoje = uvria_CSeason_GetCurrentDate();
    bool inverno = hoje.mes == 0 || hoje.mes == 1 || hoje.mes == 10 || hoje.mes == 11;
    uvria_CMatchSetup_SetBall(uvria_CSeason_GetIsManagerMode() && inverno ? 1 : -1);        /* no frio, a bola colorida (nome provável) */
    uvria_CMatchSetup_ms_tInfo.desconhecido_1090 = -1;
    uvria_CMatchSetup_SetMatchProperties(jogo.modo, jogo.prorroga, penaltis, jogo.subtipo, jogo.gols_ida[0], jogo.gols_ida[1], neutro);
    uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.opcoes, false);
    uvria_CMatchSetup_RandomiseSettings();
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
}
