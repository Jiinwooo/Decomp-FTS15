#ifndef UVRIA_CNISACTIONWALKWITHBALL_H
#define UVRIA_CNISACTIONWALKWITHBALL_H
#include "uvria_CNISAction.h"

typedef struct {
    uvria_CNISAction acao;
    int16_t duracao;
} uvria_CNISActionWalkWithBall;
UVRIA_LAYOUT32(uvria_CNISActionWalkWithBall, duracao, 0x14);
#endif
