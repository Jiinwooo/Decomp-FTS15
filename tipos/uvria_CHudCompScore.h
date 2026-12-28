/* Cores dos times e dos textos do placar. */
#ifndef UVRIA_CHUDCOMPSCORE_H
#define UVRIA_CHUDCOMPSCORE_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    uint32_t fundos[2];
    uint32_t textos[2];
    float alfa;
} uvria_CHudCompScore;
UVRIA_LAYOUT32(uvria_CHudCompScore, fundos, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompScore, textos, 0x1c);
UVRIA_LAYOUT32(uvria_CHudCompScore, alfa, 0x24);
#endif
