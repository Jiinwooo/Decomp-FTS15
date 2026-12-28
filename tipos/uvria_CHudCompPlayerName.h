/* Nomes dos jogadores e cores dos dois times. */
#ifndef UVRIA_CHUDCOMPPLAYERNAME_H
#define UVRIA_CHUDCOMPPLAYERNAME_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    uint8_t desconhecido_14[0xac - 0x14];
    uint32_t fundos[2];
    uint32_t textos[2];
    int32_t estado_nome;
    int32_t jogador_anterior;
    int32_t quadros;
} uvria_CHudCompPlayerName;
UVRIA_LAYOUT32(uvria_CHudCompPlayerName, fundos, 0xac);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName, textos, 0xb4);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName, estado_nome, 0xbc);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName, jogador_anterior, 0xc0);
UVRIA_LAYOUT32(uvria_CHudCompPlayerName, quadros, 0xc4);
#endif
