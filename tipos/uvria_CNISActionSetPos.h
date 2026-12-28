#ifndef UVRIA_CNISACTIONSETPOS_H
#define UVRIA_CNISACTIONSETPOS_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable coordenadas;
    uvria_CNISDirection direcao;
    uvria_TPoint3D posicao;
    int16_t rotacao;
} uvria_CNISActionSetPos;
UVRIA_LAYOUT32(uvria_CNISActionSetPos, coordenadas, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionSetPos, direcao, 0x20);
UVRIA_LAYOUT32(uvria_CNISActionSetPos, posicao, 0x24);
UVRIA_LAYOUT32(uvria_CNISActionSetPos, rotacao, 0x30);
#endif
