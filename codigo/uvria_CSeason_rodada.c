/* Carreira: rodada. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN7CSeason19CalculateAttendanceEv) extern int32_t uvria_CSeason_CalculateAttendance(void);
UVRIA_JOGO(_ZN12CCompFinance16ProcessWeekBasicEv) extern void uvria_CCompFinance_ProcessWeekBasic(uvria_CCompFinance *financas);
UVRIA_JOGO(_ZN11CCompEmails11DeleteEmailEib) extern void uvria_CCompEmails_DeleteEmail(uvria_CCompEmails *emails, int32_t indice, bool avisar);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_ZN12CCompFinance13SubtractMoneyE12EExpenseTypei) extern void uvria_CCompFinance_SubtractMoney(uvria_CCompFinance *financas, int32_t tipo, int32_t quantia);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN11CTournament17GetCurTeamFixtureEiRiS0_) extern bool uvria_CTournament_GetCurTeamFixture(void *torneio, int32_t time, int32_t *casa, int32_t *fora);
UVRIA_JOGO(_ZN12CCompFinance10GetBalanceEv) extern int32_t uvria_CCompFinance_GetBalance(const uvria_CCompFinance *financas);
UVRIA_JOGO(_ZN12CCompFinance13RenderFinanceEffbf) extern void uvria_CCompFinance_RenderFinance(uvria_CCompFinance *financas, float x, float y, bool visivel, float escala);

/* _ZN7CSeason24StadiumAverageAttendanceEv @00334ac0 */
int32_t uvria_CSeason_StadiumAverageAttendance(void)
{
    return uvria_temporada->jogos_em_casa > 0 ? uvria_temporada->publico_acumulado / uvria_temporada->jogos_em_casa : uvria_CSeason_CalculateAttendance();
}

/* _ZN7CSeason16ProcessWeekBasicEv @003338e8
*/
void uvria_CSeason_ProcessWeekBasic(void)
{
    if (uvria_temporada->financas) uvria_CCompFinance_ProcessWeekBasic(uvria_temporada->financas);
}

/* _ZN7CSeason11DeleteEmailEib @00334368 */
void uvria_CSeason_DeleteEmail(int32_t indice, bool avisar)
{
    uvria_CCompEmails_DeleteEmail(uvria_temporada->emails, indice, avisar);
}

/* _ZN7CSeason18GetIsInternationalEv @00322418
*/
bool uvria_CSeason_GetIsInternational(void)
{
    uint32_t id = (uint32_t)uvria_temporada->temporada;
    return id < 20 && ((0x7fe00u >> id) & 1u);
}

/* _ZN7CSeason12IncHomeGamesEv @00333b64 */
void uvria_CSeason_IncHomeGames(void)
{
    uvria_temporada->jogos_em_casa++;
    uvria_temporada->publico_acumulado += uvria_CSeason_CalculateAttendance();
}

/* _ZN7CSeason24SetActiveTournamentIndexEv @003341bc */
void uvria_CSeason_SetActiveTournamentIndex(void)
{
    uvria_TTurnInfo *turno = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
    uvria_temporada->suspensoes.torneio = uvria_MCU_GetTournamentIndex(turno->jogos);
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason13SubtractMoneyE12EExpenseTypei @003346e0 */
void uvria_CSeason_SubtractMoney(int32_t tipo, int32_t quantia)
{
    if (quantia == 0) return;
    uvria_CCompFinance_SubtractMoney(uvria_temporada->financas, tipo, quantia);
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason22ResetMonthlyObjectivesEv @00345110 */
void uvria_CSeason_ResetMonthlyObjectives(void)
{
    memset(uvria_temporada->objetivos_mensais, 0, sizeof uvria_temporada->objetivos_mensais);
    uvria_temporada->quantos_objetivos_mensais = 0;
    memset(uvria_temporada->complemento_contagem_mensal, 0, sizeof uvria_temporada->complemento_contagem_mensal);
}

/* _ZN7CSeason20AdjustUserPopularityEf @0033393c */
void uvria_CSeason_AdjustUserPopularity(float variacao)
{
    uvria_temporada->popularidade = uvria_XMATH_ClampFloat(uvria_temporada->popularidade + variacao, 0.0f, 1.0f);
}

/* _ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_ @00325ba4 */
bool uvria_CSeason_GetCurTurnTeamFixture(int32_t time, int32_t *casa, int32_t *fora)
{
    uvria_TTurnInfo *turno = uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
    void *torneio = uvria_CSeason_GetSpecificTournament_partida(turno->jogos);
    return uvria_CTournament_GetCurTeamFixture(torneio, time, casa, fora);
}

/* _ZN7CSeason10GetBalanceEv @003204ec
*/
int32_t uvria_CSeason_GetBalance(void)
{
    if (!uvria_temporada || !uvria_temporada->modo_tecnico) return 0;
    uint32_t id = (uint32_t)uvria_temporada->temporada;
    if (id < 20 && ((0x7fe00u >> id) & 1u)) return 0;
    return uvria_CCompFinance_GetBalance(uvria_temporada->financas);
}

/* _ZN7CSeason13RenderFinanceEffbf @0033a0b8
*/
void uvria_CSeason_RenderFinance(float x, float y, bool visivel, float escala)
{
    if (uvria_temporada->carga.etapa != 1 && uvria_temporada->financas) uvria_CCompFinance_RenderFinance(uvria_temporada->financas, x, y, visivel, escala);
}

/* _ZN7CSeason16GetHasQualifiersEv @0033013c
*/
bool uvria_CSeason_GetHasQualifiers(void)
{
    uint32_t id = (uint32_t)uvria_temporada->temporada;
    if (id >= 20 || !((0x7fe00u >> id) & 1u)) return false;
    uint32_t ano = uvria_temporada->ano_inicial + uvria_temporada->temporadas;
    return (ano & (id == 11 ? 3u : 1u)) == 0;
}
