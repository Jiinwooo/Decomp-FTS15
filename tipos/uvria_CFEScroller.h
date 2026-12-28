/* Tipos de CFEScroller (FTS15): a área que rola com o dedo. */
#ifndef UVRIA_CFESCROLLER_H
#define UVRIA_CFESCROLLER_H
#include "uvria_pontos.h"

typedef struct {
    float desvio_x, desvio_y;
    uint8_t desconhecido_8[8];
    uvria_TRect rolavel;            /* 0x10: o conteúdo inteiro */
    uvria_TRect tocavel;            /* 0x20: a janela */
    int32_t estilo, direcao;        /* 0x30 */
    float passo_x, passo_y;
    float atrito;                   /* 0x40 */
    uint8_t desconhecido_44[0x4c - 0x44];
    int32_t colunas, linhas;
    uint8_t desconhecido_54[0x5c - 0x54];
    float limiar;
    uint8_t desconhecido_60[0x68 - 0x60];
    float velocidade_x, velocidade_y;
    uint8_t desconhecido_70[0x90 - 0x70];
    bool ligada, rolava;            /* 0x90, 0x91 */
} uvria_CFEScroller;
UVRIA_LAYOUT_FIXO(uvria_CFEScroller, rolavel, 0x10);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller, atrito, 0x40);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller, velocidade_x, 0x68);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller, ligada, 0x90);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller,colunas,0x4c);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller,linhas,0x50);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller,limiar,0x5c);
UVRIA_LAYOUT_FIXO(uvria_CFEScroller,rolava,0x91);
UVRIA_TAMANHO_FIXO(uvria_CFEScroller, 0x94);
#endif
