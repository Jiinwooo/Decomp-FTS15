#ifndef UVRIA_COMM_3_H
#define UVRIA_COMM_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CBall.h"
typedef struct {uint8_t d0[0x12 + UVRIA_PONTEIROS(1)];int8_t fixo;} uvria_ControlFala_3;
typedef struct {int16_t id;uint8_t d2[0x72];} uvria_FichaFala_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_FichaFala_3 *elenco;uint8_t d4[0x8 + UVRIA_PONTEIROS(2)];} uvria_ReferenciaTime_3;
typedef struct {int quadro;uint8_t d4[0x14-4 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];uvria_ReferenciaTime_3 times[2];uint8_t d4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)], lado_local, d863d[3];uvria_ControlFala_3 *controle;uint8_t d8644[0x8a00-0x8644 + UVRIA_PONTEIROS(18)];int fase,etapa,jogada;uint8_t d8a0c[0x8a38-0x8a0c];int tempo,numero,lado;uint8_t d8a44[0x8a6c-0x8a44];uvria_TPoint anterior;uint8_t d8a74[0x8a92-0x8a74], adulto, d8a93[0x8aa5-0x8a93], muda, d8aa6[5], mandante, d8aac[8], placar[2], d8ab6[0x8c3c-0x8ab6 + UVRIA_PONTEIROS(2)];uvria_CPlayer_3 *pressao[2];uint8_t d8c44[0x8c68-0x8c44 + UVRIA_PONTEIROS(4)];int distancia_gol[2];uint8_t d8c70[0x8e4c-0x8c70];int linha[2];uint8_t d8e54[0x9170-0x8e54 + UVRIA_PONTEIROS(4)];int tempo_passe,tempo_posse,tempo_toque;uint8_t d917c[0x91b4-0x917c];int momento;uint8_t d91b8[0x91dc-0x91b8];int restante,minuto;uint8_t d91e4[0x9204-0x91e4],periodo,d9205[6],prorrogacao,d920c[0x9430-0x920c],penaltis;} uvria_JogoFala_3;
typedef struct {int espera,tipo,prioridade,variante;uint8_t chute,d11[3];} uvria_FalaAgendada_3;
typedef struct {uint8_t idle[8];int tempo_tipo[1462];uvria_FalaAgendada_3 eventos[4];int tempo_fala[(0x4730-0x1730)/4],quadro,lado,numero,tipo;} uvria_InfoFala_3;
UVRIA_LAYOUT32(uvria_InfoFala_3,eventos,0x16e0);
UVRIA_LAYOUT32(uvria_InfoFala_3,tempo_fala,0x1730);
UVRIA_LAYOUT32(uvria_JogoFala_3,placar,0x8ab4);
UVRIA_LAYOUT32(uvria_JogoFala_3,prorrogacao,0x920b);
#endif
