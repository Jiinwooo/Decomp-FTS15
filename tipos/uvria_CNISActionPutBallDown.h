#ifndef UVRIA_CNISACTIONPUTBALLDOWN_H
#define UVRIA_CNISACTIONPUTBALLDOWN_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
} uvria_CNISActionPutBallDown;
UVRIA_LAYOUT32(uvria_CNISActionPutBallDown, posicao, 0x14);
#endif
