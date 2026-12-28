#ifndef UVRIA_CNISCAMACTIONFOLLOW_H
#define UVRIA_CNISCAMACTIONFOLLOW_H
#include "uvria_CNISCamAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable origem, alvo;
} uvria_CNISCamActionFollow;
UVRIA_LAYOUT32(uvria_CNISCamActionFollow, origem, 0x14);
UVRIA_LAYOUT32(uvria_CNISCamActionFollow, alvo, 0x20);
#endif
