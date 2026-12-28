/* Controle humano e automático da partida. Campos medidos no ARM32. */
#ifndef UVRIA_CTRL_3_H
#define UVRIA_CTRL_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CTeam.h"
#include "uvria_CMatchSetup.h"
typedef struct {uint8_t valor,tipo,apertou,ativo;int16_t angulo;} uvria_BotaoPartida_3;
typedef struct {
    uint8_t opcoes[4],extra,ordem,origem,lado,movimento,d9[3];uvria_CPlayer_3 *jogador;int8_t numero,d11,fixo,anterior;uint8_t alvo,d15[0x24-0x15],pedido,d25[0x34-0x25];uvria_BotaoPartida_3 botoes[4];uint8_t contato,bloqueio,defesa,confirmou,largou,sem_ataque,acao,d53[5];int16_t direcoes[4];uint16_t rot_controle_anterior;uint8_t acao_anterior,ultimo_numero,d64[4],mascara,d69[7];int salvo;int16_t eixo,reserva_76;uint8_t d78[0x90-0x78],pausa,d91[3];
} uvria_ControlePartida_3;
typedef struct {uint8_t manual,total,d2[2];uvria_ControlePartida_3 *lista[5],*cpu;int individual;} uvria_GrupoControles_3;
typedef struct {uint8_t ativo,d1[0x607];} uvria_AtivoCPU_3;
typedef struct {uint8_t ativo,d1[15];int16_t numero;uint8_t d12[0x28-0x12 + UVRIA_PONTEIROS(1)];} uvria_BolaParadaCtrl_3;
typedef struct {
 uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];uvria_CTeam times[2];uint8_t d4a30[0x7a2c-0x4a30 + UVRIA_PONTEIROS(33)];uvria_AtivoCPU_3 ia[2];uint8_t lado_local,d863d[3];uvria_ControlePartida_3 *local,controles[6];uvria_GrupoControles_3 grupos[2];uint8_t d89fc[4];int fase,etapa;uint8_t d8a08[0x8a38-0x8a08];int tempo,numero,lado;uint8_t d8a44[0x8a68-0x8a44];int lado_toque;uint8_t d8a6c[0x8c3c-0x8a6c + UVRIA_PONTEIROS(2)];uvria_CPlayer_3 *pressao[2];uint8_t d8c44[8 + UVRIA_PONTEIROS(2)];uvria_CPlayer_3 *marcador[2];uint8_t d8c54[0x8cd0-0x8c54];int marcado[2];uint8_t d8cd8[8];int proximo[2];uint8_t d8ce8[0x8ed4-0x8ce8 + UVRIA_PONTEIROS(1)];uvria_BolaParadaCtrl_3 bola_parada[2];uint8_t d8f24[0x9180-0x8f24 + UVRIA_PONTEIROS(1)];int tempo_equipe[2];
} uvria_PartidaCtrl_3;
UVRIA_TAMANHO32(uvria_ControlePartida_3,0x94);
UVRIA_LAYOUT32(uvria_ControlePartida_3,botoes,0x34);
UVRIA_LAYOUT32(uvria_ControlePartida_3,mascara,0x68);
UVRIA_LAYOUT32(uvria_PartidaCtrl_3,grupos,0x89bc);
UVRIA_LAYOUT32(uvria_PartidaCtrl_3,pressao,0x8c3c);
UVRIA_LAYOUT32(uvria_PartidaCtrl_3,tempo_equipe,0x9180);
#endif
