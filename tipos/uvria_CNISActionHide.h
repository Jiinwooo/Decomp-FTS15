#ifndef UVRIA_CNISACTIONHIDE_H
#define UVRIA_CNISACTIONHIDE_H
#include "uvria_CNISAction.h"
#include "uvria_pontos.h"
typedef struct {
    uvria_CNISAction acao;
    uvria_TPoint destino;
} uvria_CNISActionHide;
UVRIA_LAYOUT32(uvria_CNISActionHide, destino, 0x14);
#endif
