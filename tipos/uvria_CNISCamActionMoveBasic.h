#ifndef UVRIA_CNISCAMACTIONMOVEBASIC_H
#define UVRIA_CNISCAMACTIONMOVEBASIC_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t desconhecido_14[0x34];
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionMoveBasic;
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic, alvo, 0x48);
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic, direcao, 0x54);
#endif
