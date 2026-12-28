#ifndef UVRIA_CNISACTIONPLAYANIM_H
#define UVRIA_CNISACTIONPLAYANIM_H
#include "uvria_CNISAction.h"
#include "uvria_CNISScene.h"
typedef struct {
    uvria_CNISAction acao;
    uint32_t animacao;
    uint8_t desconhecido_18[2], indice_cache, desconhecido_1b[7], modo, desconhecido_23;
    uvria_CNISRelVariable origem, destino;
    uint8_t desconhecido_3c[4];
    uvria_TPoint3D passo;
    uint8_t iniciou, desconhecido_4d;
    int16_t duracao;
} uvria_CNISActionPlayAnim;
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, animacao, 0x14);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, indice_cache, 0x1a);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, modo, 0x22);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, origem, 0x24);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, destino, 0x30);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, passo, 0x40);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, iniciou, 0x4c);
UVRIA_LAYOUT32(uvria_CNISActionPlayAnim, duracao, 0x4e);
#endif
