/* Aviso na parte superior da tela de partida. */
#ifndef UVRIA_CHUDCOMPTOPMESSAGE_H
#define UVRIA_CHUDCOMPTOPMESSAGE_H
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
} uvria_CHudCompTopMessage;
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, cores, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, cor, 0x24);
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, lado, 0x28);
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, titulo, 0x2c);
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, texto, 0xec);
UVRIA_LAYOUT32(uvria_CHudCompTopMessage, textura, 0x1ac);
#endif
