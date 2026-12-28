/* Tela inicial e retomada do download pelo Android. */
#ifndef UVRIA_CFESTITLE_H
#define UVRIA_CFESTITLE_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    float tempo;
    uint8_t desconhecido_f0[16];
    int32_t progresso;
    int32_t quadros;
    bool iniciado;
    uint8_t tentativas;
    uint32_t ultimo_tick;
} uvria_CFESTitle;
UVRIA_LAYOUT32(uvria_CFESTitle, tempo, 0xec);
UVRIA_LAYOUT32(uvria_CFESTitle, progresso, 0x100);
UVRIA_LAYOUT32(uvria_CFESTitle, quadros, 0x104);
UVRIA_LAYOUT32(uvria_CFESTitle, iniciado, 0x108);
UVRIA_LAYOUT32(uvria_CFESTitle, tentativas, 0x109);
UVRIA_LAYOUT32(uvria_CFESTitle, ultimo_tick, 0x10c);
#endif
