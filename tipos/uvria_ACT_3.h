/* Visões usadas pelas ações de bola (ponteiros com a largura da ABI). */
#ifndef UVRIA_ACT_3_H
#define UVRIA_ACT_3_H
#include "uvria_CPlayer.h"
typedef struct { int16_t rot_destino;uint16_t rot;uvria_TPoint3D posicao;uint8_t d10[4];uvria_TPoint3D velocidade;
uint8_t d20[12],time,numero,d2e[2];int32_t estado;int16_t queda,d36;int32_t anim,quadro;
uint8_t d40[0x68-0x40],posse,d69[0x8c-0x69];int32_t espaco[16];uint8_t dcc[4];uint32_t tempo_bola;uint8_t dd4[0xf4-0xd4];void *situacao;uint8_t df8[0x136-0xf8],receptor,d137[0x15c-0x137];uvria_TPoint3D chute,giro;} uvria_JogadorAcao_3;
typedef struct {uint8_t d0[2],gira_chute,d3[4],time,d8[4];uvria_JogadorAcao_3 *jogador;int8_t numero;uint8_t d11[0x24],forca,d36[2];int16_t rot_chute;uint8_t d3a[0x4e - 0x3a],pressao;} uvria_ControleAcao_3;
UVRIA_LAYOUT32(uvria_JogadorAcao_3,chute,0x15c);
UVRIA_LAYOUT32(uvria_ControleAcao_3,rot_chute,0x38);
typedef struct {uint8_t d0[0x57],pe,d58[0x1c];} uvria_PeAcao_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_PeAcao_3 *pes;uint8_t restante[0x8 + UVRIA_PONTEIROS(2)];} uvria_ElencoFisicoAcao_3;
typedef struct {uint8_t d0[4];uvria_ControleAcao_3 *controles[6];int modo_controle;} uvria_ControlesAcao_3;
typedef struct {int quadro;uint8_t d4[16 + UVRIA_PONTEIROS(3)];uvria_JogadorAcao_3 *elenco[2][11],*goleiros[2];uint8_t d74[0x2840 - 0x74 + UVRIA_PONTEIROS(8)];uvria_ElencoFisicoAcao_3 pes[2];uint8_t d4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)], lado_local, d863d[0x89bc-0x863d + UVRIA_PONTEIROS(7)];uvria_ControlesAcao_3 grupos[2];uint8_t d89fc[0x8a40-0x89fc];int lado;uint8_t d8a44[0x8c3c-0x8a44 + UVRIA_PONTEIROS(2)];uvria_JogadorAcao_3 *pressao[2];uint8_t d8c44[0x8c68-0x8c44 + UVRIA_PONTEIROS(4)];int distancia_gol[2];uint8_t d8c70[0x9158-0x8c70 + UVRIA_PONTEIROS(3)];uvria_JogadorAcao_3 *goleiro;uint8_t d915c[0x91a0-0x915c];int pressao_time[2],trocas,tempo_toque;} uvria_PartidaAcao_3;
typedef struct {uint8_t d0[0x54 + UVRIA_PONTEIROS(2)];int16_t *raiz,*giros;uint8_t d5c[8];int16_t rot_corrida;} uvria_AnimAcao_3;
UVRIA_LAYOUT32(uvria_PartidaAcao_3,tempo_toque,0x91ac);
UVRIA_LAYOUT32(uvria_AnimAcao_3,rot_corrida,0x64);
#endif
