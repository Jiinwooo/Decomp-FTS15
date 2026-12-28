/* Temporada: turnos. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

UVRIA_JOGO(_ZN15CSeasonSchedule12GetStartTurnEv) extern int32_t uvria_CSeasonSchedule_GetStartTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule10GetEndTurnEv) extern int32_t uvria_CSeasonSchedule_GetEndTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN15CSeasonSchedule7GetDateEi) extern uvria_CDateInfo uvria_CSeasonSchedule_GetDate(const uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule11GetTurnInfoEi) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetTurnInfo(uvria_CSeasonSchedule *este, int32_t turno);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern uvria_TTurnInfo * uvria_CSeasonSchedule_GetCurrentTurnInfo(uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void * uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);

/* _ZN7CSeason12GetStartTurnEv @003343ec */
int32_t uvria_CSeason_GetStartTurn(void)
{
    return uvria_CSeasonSchedule_GetStartTurn(&uvria_temporada->calendario);
}

/* _ZN7CSeason10GetEndTurnEv @00334410 */
int32_t uvria_CSeason_GetEndTurn(void)
{
    return uvria_CSeasonSchedule_GetEndTurn(&uvria_temporada->calendario);
}

/* _ZN7CSeason17GetCycleYearIndexEv @00324d4c */
int32_t uvria_CSeason_GetCycleYearIndex(void)
{
    return (uvria_temporada->temporadas + uvria_temporada->ano_inicial) & 3;
}

/* _ZN7CSeason7GetDateEi @0032b308 */
uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno)
{
    return uvria_CSeasonSchedule_GetDate(&uvria_temporada->calendario, turno);
}

/* _ZN7CSeason14GetCurrentWeekEv @00334434 */
int32_t uvria_CSeason_GetCurrentWeek(void)
{
    return uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario) / 2;
}

/* _ZN7CSeason24GetActiveTournamentIndexEv @00337074 */
int32_t uvria_CSeason_GetActiveTournamentIndex(void)
{
    return uvria_MCU_GetTournamentIndex(uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos);
}

/* _ZN7CSeason19GetActiveTournamentEv @00325b70 */
void * uvria_CSeason_GetActiveTournament(void)
{
    return uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario)->jogos);
}

/* _ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo @003204b4 */
void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *destino)
{
    *destino = *uvria_CSeasonSchedule_GetCurrentTurnInfo(&uvria_temporada->calendario);
}

/* _ZN7CSeason20GetNumWeeksRemainingEv @0033a970 */
int32_t uvria_CSeason_GetNumWeeksRemaining(void)
{
    return 52 - uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario) / 2;
}

/* _ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi @0032b11c */
void uvria_CSeason_GetTurnMatchInfo(uvria_TTurnInfo *destino, int32_t turno)
{
    *destino = *uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno);
}

/* _ZN7CSeason21GetSpecificTournamentEi @0032b780 */
void * uvria_CSeason_GetSpecificTournament_turno(int32_t turno)
{
    return uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetTurnInfo(&uvria_temporada->calendario, turno)->jogos);
}
