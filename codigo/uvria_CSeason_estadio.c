/* Temporada: estadio. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

UVRIA_JOGO(_ZN18TSeasonStadiumInfo12SetEnvConfigERK10TEnvConfig) extern void uvria_TSeasonStadiumInfo_SetEnvConfig(uvria_EstadioTemporada *este, const uvria_EstadioTemporada *configuracao);

/* _ZN7CSeason14GetStadiumInfoEv @00322728 */
uvria_EstadioTemporada * uvria_CSeason_GetStadiumInfo(void)
{
    return &uvria_temporada->estadio;
}

/* _ZN7CSeason15SetPitchPatternEi @00333bdc */
void uvria_CSeason_SetPitchPattern(int32_t desenho)
{
    uvria_temporada->estadio.desenho_gramado = desenho;
}

/* _ZN7CSeason19SetStadiumEnvConfigERK10TEnvConfig @00333bb0 */
void uvria_CSeason_SetStadiumEnvConfig(const uvria_EstadioTemporada *configuracao)
{
    uvria_TSeasonStadiumInfo_SetEnvConfig(&uvria_temporada->estadio, configuracao);
}
