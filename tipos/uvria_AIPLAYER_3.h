/* Dados das decisões individuais de ataque e defesa. */
#ifndef UVRIA_AIPLAYER_3_H
#define UVRIA_AIPLAYER_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CTeam.h"
typedef struct {uint8_t d0[12];uvria_CPlayer_3 *jogador;uint8_t d10[0x4c-0x10],pique,d4d[0x5a-0x4d];int16_t pede_chute;uint8_t d5c[4];int16_t rot_pedida;uint8_t d62[0x74-0x62];int rot;} uvria_ControleIA_3;
typedef struct {uint8_t d0[0x5c];int aval_chute,abertura_chute;uint8_t d6c[8];int aval_drible,rot_drible;uint8_t d7c[0xe8-0x7c];uvria_TPoint destino_pressao;uint8_t df0[0x5d4-0xf0];int recuo_pressao;uint8_t d5d8[8];int peso_pressao;uint8_t d5dc[0x608-0x5dc];} uvria_PlanoIA_3;
typedef struct {uint8_t d0,total,d2[2];uvria_ControleIA_3 *controles[6];int modo;} uvria_GrupoControleIA_3;
typedef struct {int quadro,total;uvria_CPlayer_3 *oficiais[3],*elenco[2][11],*goleiros[2],*extras[2][4];uint8_t d94[0x2840-0x94];uvria_CTeam times[2];uvria_CPlayer_3 jogadores[33];uint8_t d7a24[8];uvria_PlanoIA_3 planos[2];uint8_t d863c[0x8640-0x863c];void *controle;uint8_t d8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];uvria_GrupoControleIA_3 grupos[2];uint8_t d89fc[0x8b74-0x89fc + UVRIA_PONTEIROS(2)];int espaco[2][11];uint8_t d8bcc[0x8c3c-0x8bcc];uvria_CPlayer_3 *pressao[2];uint8_t d8c44[8 + UVRIA_PONTEIROS(2)];uvria_CPlayer_3 *adversarios[2];uint8_t d8c54[0x8c68-0x8c54];int distancia_gol[2];uint8_t d8c70[0x8cd0-0x8c70];int marca[2];uint8_t d8cd8[0x8e3c-0x8cd8];int risco[2];uint8_t d8e44[8];int linha_pressao[2];uint8_t d8e54[0x9158-0x8e54 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *goleiro_ia;uint8_t d915c[0x9174-0x915c];int duracao_posse;uint8_t d9178[8];int defesa[2];uint8_t d9188[8];int transicao;uint8_t d9194[12];int ataque[2];} uvria_PartidaIA_3;
UVRIA_LAYOUT32(uvria_PartidaIA_3, planos[0].aval_drible,0x7a98);
UVRIA_LAYOUT32(uvria_PartidaIA_3,distancia_gol,0x8c68);
UVRIA_LAYOUT32(uvria_ControleIA_3,rot,0x74);
typedef struct {uvria_TPoint pos;int z;uvria_TPoint3D vel;uint8_t d18[0x74-0x18];uvria_TPoint futura;} uvria_BolaIA_3;
#endif
