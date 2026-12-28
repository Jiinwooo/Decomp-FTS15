#ifndef UVRIA_CBALLPROJ_H
#define UVRIA_CBALLPROJ_H
#include "uvria_CBall.h"
typedef struct { uvria_TPoint3D posicao, velocidade; int restante[4]; } uvria_AmostraBola;
typedef struct {
    uvria_CBall bola;
    uint8_t desconhecido_cc[24];
    int total, desconhecido_e8, primeiro;
    uvria_AmostraBola amostras[320];
} uvria_CBallProj;
UVRIA_LAYOUT32(uvria_CBallProj, total, 0xe4);
UVRIA_LAYOUT32(uvria_CBallProj, primeiro, 0xec);
UVRIA_LAYOUT32(uvria_CBallProj, amostras, 0xf0);
UVRIA_TAMANHO32(uvria_AmostraBola, 0x28);
#endif
