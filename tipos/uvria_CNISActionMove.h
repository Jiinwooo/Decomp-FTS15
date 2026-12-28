#ifndef UVRIA_CNISACTIONMOVE_H
#define UVRIA_CNISACTIONMOVE_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao, direcao_final;
} uvria_CNISActionMove;
UVRIA_LAYOUT32(uvria_CNISActionMove, alvo, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionMove, direcao, 0x20);
UVRIA_LAYOUT32(uvria_CNISActionMove, direcao_final, 0x24);
#endif
