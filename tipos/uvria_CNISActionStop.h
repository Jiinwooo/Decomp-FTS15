#ifndef UVRIA_CNISACTIONSTOP_H
#define UVRIA_CNISACTIONSTOP_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISDirection direcao;
    int16_t rotacao;
    uint8_t suaviza;
} uvria_CNISActionStop;
UVRIA_LAYOUT32(uvria_CNISActionStop, direcao, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionStop, rotacao, 0x18);
UVRIA_LAYOUT32(uvria_CNISActionStop, suaviza, 0x1a);
#endif
