/* Visões de colisão do jogador, da bola e dos vinte e dois participantes. */
#ifndef UVRIA_COL_H
#define UVRIA_COL_H
#include "uvria_pontos.h"
typedef struct {uint8_t desconhecido_00[4];uvria_TPoint3D posicao;uint8_t desconhecido_10[0xc4];uint32_t distancia_bola;uint8_t desconhecido_d8[0x2a + UVRIA_PONTEIROS(1)];uint16_t rotacao;} uvria_JogadorCOL;
typedef struct {uint8_t desconhecido_00[0x14 + UVRIA_PONTEIROS(3)];uvria_JogadorCOL *jogadores[22];uint8_t desconhecido_6c[0x8abe - 0x6c + UVRIA_PONTEIROS(68)];uint8_t colisao_ativa;} uvria_PartidaCOL;
typedef struct {uvria_TPoint3D posicao,velocidade;uint8_t desconhecido_18[16];int alcance;} uvria_BolaCOL;
typedef struct {int a,b,tamanho;} uvria_OssoCOL;
typedef struct {int indice,raio;} uvria_NoCOL;
UVRIA_LAYOUT32(uvria_JogadorCOL,distancia_bola,0xd4);
UVRIA_LAYOUT32(uvria_JogadorCOL,rotacao,0x102);
UVRIA_LAYOUT32(uvria_PartidaCOL,colisao_ativa,0x8abe);
UVRIA_LAYOUT32(uvria_BolaCOL,alcance,0x28);
#endif
