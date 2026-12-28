#ifndef UVRIA_CNISACTIONIDLE_H
#define UVRIA_CNISACTIONIDLE_H
#include "uvria_CNISAction.h"

typedef struct {
    uvria_CNISAction acao;
    int16_t inicio_animacao;
    uint16_t animacao;
} uvria_CNISActionIdle;
UVRIA_LAYOUT32(uvria_CNISActionIdle, inicio_animacao, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionIdle, animacao, 0x16);
#endif
