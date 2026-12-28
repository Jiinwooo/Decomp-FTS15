/* Posição de equipe e zonas de reinício da IA. */
#ifndef UVRIA_AIGAME_3_H
#define UVRIA_AIGAME_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CTeam.h"
typedef struct {uint8_t d0[4];void *controles[6];int modo;} uvria_ControlesZona_3;
typedef struct {uint32_t quadro;int total;uvria_CPlayer_3 *oficiais[3],*elenco[2][11],*goleiros[2],*extras[2][4];
uint8_t d94[0x2840-0x94];uvria_CTeam times[2];uvria_CPlayer_3 jogadores[33];uint8_t d7a24[0x7fca-0x7a24];
int16_t reserva_a;uint8_t d7fcc[0x85d2-0x7fcc];int16_t reserva_b;uint8_t d85d4[0x8640-0x85d4];void *controle;
uint8_t d8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];uvria_ControlesZona_3 controles[2];uint32_t d89fc;int fase,subfase,fase_anterior;uvria_TPoint reinicio;
uint8_t d8a14[0x8a38-0x8a14];int tempo,cobrador,lado;uint8_t d8a44[0x8a92-0x8a44], flag_reinicio, d8a93[0x8c3c-0x8a93 + UVRIA_PONTEIROS(2)];
uvria_CPlayer_3 *pressao[2];uint8_t d8c44[0x8c68-0x8c44 + UVRIA_PONTEIROS(4)];int distancia[2];uint8_t d8c70[0x9158-0x8c70 + UVRIA_PONTEIROS(3)];
uvria_CPlayer_3 *goleiro_ia;uint8_t d915c[0x91c0-0x915c];int espera;uint8_t d91c4[0x9214-0x91c4];int linha[2];} uvria_PartidaZona_3;
UVRIA_LAYOUT32(uvria_PartidaZona_3,reserva_a,0x7fca);
UVRIA_LAYOUT32(uvria_PartidaZona_3,linha,0x9214);
#endif
