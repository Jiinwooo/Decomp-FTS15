/* Modelo do jogador exibido nas telas de seleção. */
#ifndef UVRIA_CFE3DPLAYER_H
#define UVRIA_CFE3DPLAYER_H
#include "uvria_pontos.h"

typedef struct {
    struct uvria_CGfxCharacter_menu *modelo;
    void *texturas;
    void *retrato;
    void *jogador;
    uint8_t desconhecido_10[0x44 + UVRIA_PONTEIROS(1)];
    int32_t uniforme;
    uint8_t desconhecido_58[4];
    float giro_y;
    float escala;
    float direcao;
    bool acessorios;
    uvria_TRect area;
    float origem_x;
    float origem_y;
    uint8_t desconhecido_84[0x28];
} uvria_CFE3DPlayer;
UVRIA_LAYOUT32(uvria_CFE3DPlayer, modelo, 0);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, texturas, 4);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, retrato, 8);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, jogador, 0xc);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, uniforme, 0x54);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, giro_y, 0x5c);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, escala, 0x60);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, direcao, 0x64);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, acessorios, 0x68);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, area, 0x6c);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, origem_x, 0x7c);
UVRIA_LAYOUT32(uvria_CFE3DPlayer, origem_y, 0x80);
UVRIA_TAMANHO32(uvria_CFE3DPlayer, 0xac);
#endif
