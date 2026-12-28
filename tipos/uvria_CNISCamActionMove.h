#ifndef UVRIA_CNISCAMACTIONMOVE_H
#define UVRIA_CNISCAMACTIONMOVE_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t desconhecido_14[0x54];
    uvria_CNISRelVariable origem, alvo;
} uvria_CNISCamActionMove;
UVRIA_LAYOUT32(uvria_CNISCamActionMove, origem, 0x68);
UVRIA_LAYOUT32(uvria_CNISCamActionMove, alvo, 0x74);
#endif
