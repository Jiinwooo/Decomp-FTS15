#ifndef UVRIA_CNISACTIONPICKUPBALL_H
#define UVRIA_CNISACTIONPICKUPBALL_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
} uvria_CNISActionPickUpBall;
UVRIA_LAYOUT32(uvria_CNISActionPickUpBall, posicao, 0x14);
#endif
