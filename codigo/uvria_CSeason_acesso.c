/* Acesso ao estado da carreira: acesso. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

/* _ZN7CSeason23ResetTransferWindowInfoEv @003303b8 */
void uvria_CSeason_ResetTransferWindowInfo(void)
{
    /* Na original, esta entrada apenas retorna. */
}

/* _ZN7CSeason14GetSeasonCountEv @00330394 */
int32_t uvria_CSeason_GetSeasonCount(void)
{
    return uvria_temporada->temporadas;
}

/* _ZN7CSeason12GetStartYearEv @00330f34 */
int32_t uvria_CSeason_GetStartYear(void)
{
    return uvria_temporada->ano_inicial;
}

/* _ZN7CSeason16SetSimmingSeasonEb @003393cc */
void uvria_CSeason_SetSimmingSeason(bool valor)
{
    uvria_temporada->simulando = valor;
}

/* _ZN7CSeason14GetGameVersionEv @00339738 */
int32_t uvria_CSeason_GetGameVersion(void)
{
    return uvria_temporada->versao;
}

/* _ZN7CSeason11GetSeasonIDEv @003223d0 */
int32_t uvria_CSeason_GetSeasonID(void)
{
    return uvria_temporada->temporada;
}

/* _ZN7CSeason12SetStartYearEi @00322e1c */
void uvria_CSeason_SetStartYear(int32_t valor)
{
    uvria_temporada->ano_inicial = (uint16_t)valor;
}

/* _ZN7CSeason11GetSaveSlotEv @0032b008 */
int32_t uvria_CSeason_GetSaveSlot(void)
{
    return uvria_temporada->slot;
}

/* _ZN7CSeason23SetFoundFirstActiveTurnEb @0033c164 */
void uvria_CSeason_SetFoundFirstActiveTurn(bool valor)
{
    uvria_temporada->achou_primeiro_turno = valor;
}

/* _ZN7CSeason7GetSeedEv @0032d138 */
int32_t uvria_CSeason_GetSeed(void)
{
    return uvria_temporada->semente;
}

/* _ZN7CSeason16GetSimmingSeasonEv @00325398 */
int32_t uvria_CSeason_GetSimmingSeason(void)
{
    return uvria_temporada->simulando;
}

/* _ZN7CSeason7SetSlotE9ESaveSlot @0031fc38 */
void uvria_CSeason_SetSlot(int32_t valor)
{
    uvria_temporada->slot = valor;
}
