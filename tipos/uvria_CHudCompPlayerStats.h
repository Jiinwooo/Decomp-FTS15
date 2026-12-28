/* Estatísticas do jogador exibidas durante as cenas da partida. */
#ifndef UVRIA_CHUDCOMPPLAYERSTATS_H
#define UVRIA_CHUDCOMPPLAYERSTATS_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    uint32_t cores[2];
} uvria_CHudCompPlayerStats;
UVRIA_LAYOUT32(uvria_CHudCompPlayerStats, cores, 0x14);
#endif
