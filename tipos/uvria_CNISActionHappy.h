#ifndef UVRIA_CNISACTIONHAPPY_H
#define UVRIA_CNISACTIONHAPPY_H
#include "uvria_CNISAction.h"
typedef struct {
    uvria_CNISAction acao;
    int16_t espera;
    uint8_t modo, desconhecido_17;
    uint16_t animacao;
} uvria_CNISActionHappy;
UVRIA_LAYOUT32(uvria_CNISActionHappy, modo, 0x16);
UVRIA_LAYOUT32(uvria_CNISActionHappy, animacao, 0x18);
#endif
