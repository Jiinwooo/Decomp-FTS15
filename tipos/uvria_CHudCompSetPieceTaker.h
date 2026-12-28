/* Seleção do cobrador de bola parada. */
#ifndef UVRIA_CHUDCOMPSETPIECETAKER_H
#define UVRIA_CHUDCOMPSETPIECETAKER_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    int32_t x;
    int32_t y;
} uvria_CHudCompSetPieceTaker;
UVRIA_LAYOUT32(uvria_CHudCompSetPieceTaker, x, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompSetPieceTaker, y, 0x18);
#endif
