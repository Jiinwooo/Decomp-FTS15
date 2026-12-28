#ifndef UVRIA_CNISACTIONWAIT_H
#define UVRIA_CNISACTIONWAIT_H
#include "uvria_CNISAction.h"

typedef struct {
    uvria_CNISAction acao;
    int16_t espera;
} uvria_CNISActionWait;
UVRIA_LAYOUT32(uvria_CNISActionWait, espera, 0x14);
#endif
