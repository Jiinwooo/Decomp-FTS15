#ifndef UVRIA_CNISCAMACTIONSETPOSBASIC_H
#define UVRIA_CNISCAMACTIONSETPOSBASIC_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t desconhecido_14[4];
    uint16_t distancia, rotacao;
    uint8_t aplicada, desconhecido_1d;
    uint16_t altura;
    uint8_t desconhecido_20[4];
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionSetPosBasic;
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic, distancia, 0x18);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic, aplicada, 0x1c);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic, altura, 0x1e);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic, alvo, 0x24);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPosBasic, direcao, 0x30);
#endif
