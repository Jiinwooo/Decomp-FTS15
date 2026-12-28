/* Temporada: resumo. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;


/* _ZN7CSeason20GetSeasonSummaryInfoEv @00331cb4 */
uvria_ResumoTemporada * uvria_CSeason_GetSeasonSummaryInfo(void)
{
    return &uvria_temporada->resumo;
}

/* _ZN7CSeason21GetMonthlyCleanSheetsEv @0033c42c */
int32_t uvria_CSeason_GetMonthlyCleanSheets(void)
{
    return uvria_temporada->jogos_sem_sofrer_gol;
}

/* _ZN7CSeason22GetNumSeasonObjectivesEv @003450c0 */
int32_t uvria_CSeason_GetNumSeasonObjectives(void)
{
    return uvria_temporada->quantos_objetivos;
}

/* _ZN7CSeason23GetNumMonthlyObjectivesEv @003450e8 */
int32_t uvria_CSeason_GetNumMonthlyObjectives(void)
{
    return uvria_temporada->quantos_objetivos_mensais;
}

/* _ZN7CSeason22ResetMontlyCleanSheetsEv @0033c400 */
void uvria_CSeason_ResetMontlyCleanSheets(void)
{
    uvria_temporada->jogos_sem_sofrer_gol = 0;
}


/* _ZN7CSeason21IncMonthlyCleanSheetsEv @0033c3d0 */
void uvria_CSeason_IncMonthlyCleanSheets(void)
{
    uvria_temporada->jogos_sem_sofrer_gol++;
}
