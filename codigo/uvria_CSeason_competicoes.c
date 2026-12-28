/* Temporada: competicoes. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;


/* _ZN7CSeason14GetCurCompMaskEv @0032b62c */
uint32_t uvria_CSeason_GetCurCompMask(void)
{
    return uvria_temporada->competicoes_atuais;
}

/* _ZN7CSeason34SetSingleTournamentLeagueTreeIndexEi @0033bc70 */
void uvria_CSeason_SetSingleTournamentLeagueTreeIndex(int32_t indice)
{
    uvria_temporada->arvore_avulsa = (int16_t)indice;
}

/* _ZN7CSeason18GetInitialCompMaskEv @00334208 */
uint32_t uvria_CSeason_GetInitialCompMask(void)
{
    return uvria_temporada->competicoes_iniciais;
}

/* _ZN7CSeason18GetOverallCompMaskEv @00334230 */
uint32_t uvria_CSeason_GetOverallCompMask(void)
{
    return uvria_temporada->competicoes_totais;
}

/* _ZN7CSeason21GetTransferWindowInfoEv @00335a70 */
uvria_JanelaTemporada * uvria_CSeason_GetTransferWindowInfo(void)
{
    return &uvria_temporada->janela;
}
