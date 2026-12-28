#ifndef UVRIA_CNISCAMACTIONFOLLOWBASIC_H
#define UVRIA_CNISCAMACTIONFOLLOWBASIC_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t desconhecido_14[0x28];
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionFollowBasic;
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic, alvo, 0x3c);
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic, direcao, 0x48);
#endif
