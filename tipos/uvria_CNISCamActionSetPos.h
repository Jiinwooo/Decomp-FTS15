#ifndef UVRIA_CNISCAMACTIONSETPOS_H
#define UVRIA_CNISCAMACTIONSETPOS_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable origem, alvo;
    uint8_t desconhecido_2c[2], aplicada;
} uvria_CNISCamActionSetPos;
UVRIA_LAYOUT32(uvria_CNISCamActionSetPos, origem, 0x14);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPos, alvo, 0x20);
UVRIA_LAYOUT32(uvria_CNISCamActionSetPos, aplicada, 0x2e);
#endif
