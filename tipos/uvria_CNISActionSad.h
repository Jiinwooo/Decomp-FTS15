#ifndef UVRIA_CNISACTIONSAD_H
#define UVRIA_CNISACTIONSAD_H
#include "uvria_CNISAction.h"

typedef struct {
    uvria_CNISAction acao;
    int16_t espera;
    uint16_t animacao;
    uint8_t modo;
} uvria_CNISActionSad;
UVRIA_LAYOUT32(uvria_CNISActionSad, modo, 0x18);
UVRIA_LAYOUT32(uvria_CNISActionSad, animacao, 0x16);
#endif
