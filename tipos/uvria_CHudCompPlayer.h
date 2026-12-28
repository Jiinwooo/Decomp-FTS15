/* Identificação do jogador durante as cenas da partida. */
#ifndef UVRIA_CHUDCOMPPLAYER_H
#define UVRIA_CHUDCOMPPLAYER_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    uint32_t cores[2];
    uint8_t desconhecido_1c[8];
    uint32_t cor;
    int32_t lado;
    uvria_letra titulo[96];
    uvria_letra texto[96];
    int32_t textura;
} uvria_CHudCompPlayer;
UVRIA_LAYOUT32(uvria_CHudCompPlayer, cores, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompPlayer, cor, 0x24);
UVRIA_LAYOUT32(uvria_CHudCompPlayer, lado, 0x28);
UVRIA_LAYOUT32(uvria_CHudCompPlayer, titulo, 0x2c);
UVRIA_LAYOUT32(uvria_CHudCompPlayer, texto, 0xec);
UVRIA_LAYOUT32(uvria_CHudCompPlayer, textura, 0x1ac);
#endif
