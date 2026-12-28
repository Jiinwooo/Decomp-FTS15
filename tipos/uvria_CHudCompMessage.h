/* Mensagem da partida com título, texto e ícone. */
#ifndef UVRIA_CHUDCOMPMESSAGE_H
#define UVRIA_CHUDCOMPMESSAGE_H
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
} uvria_CHudCompMessage;
UVRIA_LAYOUT32(uvria_CHudCompMessage, cores, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompMessage, cor, 0x24);
UVRIA_LAYOUT32(uvria_CHudCompMessage, lado, 0x28);
UVRIA_LAYOUT32(uvria_CHudCompMessage, titulo, 0x2c);
UVRIA_LAYOUT32(uvria_CHudCompMessage, texto, 0xec);
UVRIA_LAYOUT32(uvria_CHudCompMessage, textura, 0x1ac);
#endif
