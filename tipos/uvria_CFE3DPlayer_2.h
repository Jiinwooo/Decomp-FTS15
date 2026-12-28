#ifndef UVRIA_CFE3DPLAYER_2_H
#define UVRIA_CFE3DPLAYER_2_H
#include "uvria_pontos.h"
#include "uvria_TPlayerInfo.h"
typedef struct { uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)]; uint32_t mascara; void *texturas[4]; } uvria_KitTexturas_2;
typedef struct { void *modelo; uint8_t desconhecido_4[0xac-4 + UVRIA_PONTEIROS(31)]; float escala; } uvria_CharacterEscala_2;
UVRIA_LAYOUT32(uvria_CharacterEscala_2,escala,0xac);
typedef struct {
    uvria_CharacterEscala_2 *personagem;
    uvria_KitTexturas_2 *kit;
    void *alvo_texture,*jogador;
    uvria_TPlayerInfo *info;
    uvria_CXGSMatrix32 matriz;
    int32_t time;
    bool alternativo;
    uint8_t desconhecido_59[3];
    float angulo,escala,angulo_alvo;
    bool visivel;
    uint8_t desconhecido_69[3];
    uvria_TRect area;
    float deslocamento[3];
    int32_t animacao,quadros,limite;
    bool arrastando;
    uint8_t desconhecido_95[3];
    uvria_CXGSVector32x2 toque,origem;
    float movimento;
} uvria_CFE3DPlayer_2;
UVRIA_LAYOUT32(uvria_CFE3DPlayer_2,time,0x54);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_2,area,0x6c);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_2,animacao,0x88);
UVRIA_LAYOUT32(uvria_CFE3DPlayer_2,movimento,0xa8);

#endif
