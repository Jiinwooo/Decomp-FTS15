#ifndef UVRIA_EX_3_H
#define UVRIA_EX_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CBall.h"
#include "uvria_CTRL_3.h"
typedef struct {uint16_t rot_destino,rot;uvria_TPoint3D posicao;uint8_t d10[0x2e - 0x10],trava,d2f;int estado;int16_t queda;uint8_t d36[0x42 - 0x36];int16_t passo;uint8_t d44[0x68 - 0x44],cabeca,d69[0xd8 - 0x69];int modo_mov;uint8_t ddc[8];int espera;uvria_TPoint anterior;} uvria_AtletaEx_3;
typedef struct {uint8_t d0[0x6e],fora,d6f[5];} uvria_FichaEx_3;
typedef struct {uint8_t d0[0x10ec];uvria_FichaEx_3 *elenco;uint8_t d10f0[8 + UVRIA_PONTEIROS(2)];} uvria_ElencoEx_3;
typedef struct {uint8_t d0[0xc];int meta;uint8_t d10[0x30 - 0x10];int quantos[2];uvria_TPoint pos[2][11];int bola_parada,dono,duracao,criterio,alvo;void (*inicio)(void);} uvria_RoteiroEx_3;
typedef struct {int modo,d4;uvria_RoteiroEx_3 *roteiro;int restante,d10,fase,quadros,progresso;uint32_t etapas;uint8_t d24[4];int16_t passes,lado,numero;uint8_t d2e[2],falhou,completou,d32[2];} uvria_ExInfo_3;
typedef struct {uint8_t marca,d1[0x7f];} uvria_EstadoLinkEx_3;
typedef struct {uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_AtletaEx_3 *jogadores[2][11],*goleiro[2];uint8_t d74[0x2840 - 0x74 + UVRIA_PONTEIROS(8)];uvria_ElencoEx_3 times[2];uint8_t d4a30[0x89c0 - 0x4a30 + UVRIA_PONTEIROS(40)];uvria_ControlePartida_3 *controle;uint8_t d89c4[0x89fe - 0x89c4 + UVRIA_PONTEIROS(11)], pronto, d89ff;int fase,etapa,jogada;uvria_TPoint ponto;int d8a14,desvio;uint8_t d8a1c[0x8a38 - 0x8a1c];int tempo,numero,lado;uint8_t d8a44[12];int acao;uint8_t d8a54[0x8a8a - 0x8a54], reinicia, d8a8b[2], bloqueio, d8a8e[0x8afc - 0x8a8e + UVRIA_PONTEIROS(2)], penalti, d8afd[0x8ece - 0x8afd + UVRIA_PONTEIROS(7)];int16_t toque;uint8_t d8ed0[4], parada_a, d8ed5[0x8efc - 0x8ed5 + UVRIA_PONTEIROS(1)], parada_b, d8efd[0x8f8c - 0x8efd + UVRIA_PONTEIROS(1)];uvria_EstadoLinkEx_3 link[2];uint8_t d908c[0x9158 - 0x908c];void *reinicio;uint8_t d915c[0x9174 - 0x915c];int posse;} uvria_ExJogo_3;
UVRIA_LAYOUT32(uvria_RoteiroEx_3,inicio,0xfc);
UVRIA_LAYOUT32(uvria_ExInfo_3,passes,0x28);
UVRIA_LAYOUT32(uvria_ExJogo_3,controle,0x89c0);
UVRIA_LAYOUT32(uvria_ExJogo_3,desvio,0x8a18);
UVRIA_LAYOUT32(uvria_ExJogo_3,posse,0x9174);
#endif
