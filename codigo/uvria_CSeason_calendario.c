/* Acesso ao estado da carreira: calendario. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);

/* _ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex @00336e84 */
void uvria_CSeason_SetDisplayTournIndex(int32_t valor)
{
    uvria_temporada->torneio_exibido = valor;
}

/* _ZN7CSeason25GetDisplayTournamentIndexEv @00336ea8 */
int32_t uvria_CSeason_GetDisplayTournamentIndex(void)
{
    return uvria_temporada->torneio_exibido;
}

/* _ZN7CSeason11GetScheduleEv @003365c8 */
uvria_CSeasonSchedule * uvria_CSeason_GetSchedule(void)
{
    return &uvria_temporada->calendario;
}

/* _ZN7CSeason19GetCurFriendlyIndexEv @0032797c */
int32_t uvria_CSeason_GetCurFriendlyIndex(void)
{
    return uvria_temporada->amistoso_atual;
}

/* _ZN7CSeason7GetTurnEv @0032bcb4 */
int uvria_CSeason_GetTurn(void)
{
    return uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
}

/* _ZN7CSeason14GetCurrentTurnEv @00327d80 */
int uvria_CSeason_GetCurrentTurn(void)
{
    return uvria_CSeasonSchedule_GetCurrentTurn(&uvria_temporada->calendario);
}

UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);

/* _ZN7CSeason14GetCurrentDateEv @00327da4 */
uvria_CDateInfo uvria_CSeason_GetCurrentDate(void)
{
    return uvria_CSeasonSchedule_GetCurrentDate(&uvria_temporada->calendario);
}
