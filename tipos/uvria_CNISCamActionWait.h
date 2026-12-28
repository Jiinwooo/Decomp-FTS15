#ifndef UVRIA_CNISCAMACTIONWAIT_H
#define UVRIA_CNISCAMACTIONWAIT_H
#include "uvria_CNISCamAction.h"

typedef struct {
    uvria_CNISCamAction acao;
    int16_t duracao;
} uvria_CNISCamActionWait;
UVRIA_LAYOUT32(uvria_CNISCamActionWait, duracao, 0x14);
#endif
