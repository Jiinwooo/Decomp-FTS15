/* Estado serializado e restauração de uma partida FTS15. */
#ifndef UVRIA_CM_3_H
#define UVRIA_CM_3_H
#include "uvria_CBall.h"
#include "uvria_CMatchSetup.h"
typedef struct {uint8_t d0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];uint8_t d4a30[0x8aab-0x4a30 + UVRIA_PONTEIROS(52)], lado, d8aac[0x952c-0x8aac + UVRIA_PONTEIROS(15)];} uvria_JogoSalvo_3;
typedef struct {uvria_CBall corpo;int fim[(0xe4-0xcc)/4];} uvria_BolaSalva_3;
typedef struct {uvria_BolaSalva_3 bola;int trajetoria[0x320c/4];} uvria_ProjecaoSalva_3;
typedef struct {int dados[6];} uvria_EstatPartida_3;
typedef struct {int dados[0x554/4];} uvria_EstatTimes_3;
typedef struct {uint32_t id;int estatisticas[43],total_gols;struct {int minuto,tipo;} gols[64];} uvria_EstatAtleta_3;
typedef struct {int tamanho,modo,slot,d0c,data,banco;uvria_TMatchSetupInfo info;uvria_CTeamManagement tecnicos[2];uvria_JogoSalvo_3 jogo;uvria_ProjecaoSalva_3 projecao;uvria_BolaSalva_3 bola;uvria_EstatPartida_3 estat;uvria_EstatTimes_3 times;uvria_EstatAtleta_3 jogadores[2][32];} uvria_EstadoPartida_3;
UVRIA_TAMANHO32(uvria_JogoSalvo_3,0x952c);
UVRIA_LAYOUT32(uvria_EstadoPartida_3,jogo,0x21f8);
UVRIA_LAYOUT32(uvria_EstadoPartida_3,projecao,0xb724);
UVRIA_LAYOUT32(uvria_EstadoPartida_3,bola,0xea14);
UVRIA_LAYOUT32(uvria_EstadoPartida_3,jogadores,0xf064);
UVRIA_TAMANHO32(uvria_EstadoPartida_3,0x19d64);
#endif
