#ifndef UVRIA_CNISACTIONFOLLOW_H
#define UVRIA_CNISACTIONFOLLOW_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable alvo;
    uvria_TPoint destino;
    int16_t urgencia;
} uvria_CNISActionFollow;
UVRIA_LAYOUT32(uvria_CNISActionFollow, alvo, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionFollow, destino, 0x20);
UVRIA_LAYOUT32(uvria_CNISActionFollow, urgencia, 0x28);
#endif
