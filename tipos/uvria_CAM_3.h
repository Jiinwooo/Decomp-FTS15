/* Câmeras de acompanhamento da partida. */
#ifndef UVRIA_CAM_3_H
#define UVRIA_CAM_3_H
#include "uvria_pontos.h"
#include "uvria_CBall.h"
#include "uvria_CMatchSetup.h"
typedef struct {uvria_TPoint xy;int z;} uvria_PontoCamera_3;
typedef struct {uint8_t d0[4];uvria_PontoCamera_3 pos;uint8_t d10[0x2c-0x10],time;} uvria_PessoaCamera_3;
typedef struct {uint8_t d0[7],lado,d8[4];uvria_PessoaCamera_3 *pessoa;int8_t jogador,d11,fixo;uint8_t d13[0x94-0x13];} uvria_ControleCamera_3;
typedef struct {int modo,zoom,d8,giro,inclinacao,distancia,ajuste;uint8_t d1c[0x28-0x1c];int abertura;uvria_TPoint3D alvo,vertical,pos;uint8_t d50[0x68-0x50],suavizar,d69[0x80-0x69];} uvria_Camera_3;
typedef struct {uint8_t d0[8];uvria_PessoaCamera_3 *arbitros[3],*jogadores[2][11];uint8_t d6c[0x863c-0x6c + UVRIA_PONTEIROS(49)], time_local, d863d[7 + UVRIA_PONTEIROS(1)];uvria_ControleCamera_3 controles[4];uint8_t d8894[0x8a00-0x8894 + UVRIA_PONTEIROS(14)];int fase,etapa;uint8_t d8a08[0x8a38-0x8a08];int tempo;int batedor,time_batedor;uint8_t d8a44[0x8a8d-0x8a44],time_autor;uint16_t autor;uint8_t contra,d8a91[0x8aac-0x8a91],penalti,d8aad[7],placar[2],d8ab6[0x8ad2-0x8ab6],lado_retorno,d8ad3,jogador_retorno,d8ad5[7];int linha_retorno;uint8_t d8ae0[0x8afc-0x8ae0 + UVRIA_PONTEIROS(2)], orientando, d8afd[3];int angulo;uint8_t d8b04[0x8f24-0x8b04 + UVRIA_PONTEIROS(9)];uvria_Camera_3 cameras[4];uvria_TPoint vistas[4];int alvo_replay[4];uint8_t d9154[0x9210-0x9154 + UVRIA_PONTEIROS(1)], lado_linha, d9211[11];int linha[2];uint8_t d9224[0x9334-0x9224];int linha_x;uint8_t d9338[0x9430-0x9338], disputa_penaltis, d9431[0x94fc-0x9431 + UVRIA_PONTEIROS(3)], segue, d94fd[0x9526-0x94fd], seguido;} uvria_JogoCamera_3;
UVRIA_LAYOUT32(uvria_JogoCamera_3,controles[0].pessoa,0x8650);
UVRIA_LAYOUT32(uvria_JogoCamera_3,cameras,0x8f24);
UVRIA_LAYOUT32(uvria_Camera_3,pos,0x44);
UVRIA_LAYOUT32(uvria_JogoCamera_3,seguido,0x9526);
typedef struct {uint8_t d0[0x2d438];int16_t lado;uint8_t d2d43a[0x2ea4c-0x2d43a];int total;uint8_t d2ea50[8];uvria_TPoint origem,vetor;} uvria_ReplayCamera_3;
#endif
