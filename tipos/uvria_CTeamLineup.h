/* Tipos de CTeamLineup (FTS15): os escalados, em ordem. */
#ifndef UVRIA_CTEAMLINEUP_H
#define UVRIA_CTEAMLINEUP_H
#include "uvria_fts15_tipos.h"

typedef struct {
    int16_t jogadores[32];      /* id de cada um, -1 = vazio */
    int16_t total;              /* 0x40 */
    int32_t desconhecido_44;
    int32_t ajuste;             /* 0x48 */
} uvria_CTeamLineup;
UVRIA_LAYOUT_FIXO(uvria_CTeamLineup, total, 0x40);
UVRIA_LAYOUT_FIXO(uvria_CTeamLineup, ajuste, 0x48);
#endif
