/* Temporada: estado. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;


/* _ZN7CSeason13IsInitialisedEv @0031f7c8
*/
bool uvria_CSeason_IsInitialised(void)
{
    return uvria_temporada != NULL;
}

/* _ZN7CSeason9SetActiveEb @0031fc10
*/
void uvria_CSeason_SetActive(bool ativa)
{
    if (uvria_temporada) uvria_temporada->ativa = ativa;
}

/* _ZN7CSeason16GetAsyncLoadInfoEv @00324d20
*/
uvria_TCargaTemporada * uvria_CSeason_GetAsyncLoadInfo(void)
{
    return uvria_temporada ? &uvria_temporada->carga : NULL;
}


/* _ZN7CSeason14GetManagerNameEv @0032266c */
uvria_letra * uvria_CSeason_GetManagerName(void)
{
    return uvria_temporada->nome_tecnico[0] ? uvria_temporada->nome_tecnico : NULL;
}

/* _ZN7CSeason16GetIsFirstSeasonEv @0032a8a4 */
bool uvria_CSeason_GetIsFirstSeason(void)
{
    return uvria_temporada->temporadas == 0;
}

/* _ZN7CSeason22HavePlayedAnyHomeGamesEv @00336e4c */
bool uvria_CSeason_HavePlayedAnyHomeGames(void)
{
    return uvria_temporada->jogos_em_casa > 0;
}

/* _ZN7CSeason16GetIsManagerModeEv @00324d7c
*/
bool uvria_CSeason_GetIsManagerMode(void)
{
    return uvria_temporada && uvria_temporada->modo_tecnico != 0;
}

/* _ZN7CSeason9GetActiveEv @0031fbd8
*/
bool uvria_CSeason_GetActive(void)
{
    return uvria_temporada && uvria_temporada->ativa;
}
