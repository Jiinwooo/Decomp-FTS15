/* Tipos de CTeamManagement (FTS15): escalação, tática, funções e o estado dos jogadores na carreira. */
#ifndef UVRIA_CTEAMMANAGEMENT_H
#define UVRIA_CTEAMMANAGEMENT_H
#include "uvria_fts15_tipos.h"
#include "uvria_CTeam.h"
#include "uvria_CTeamLineup.h"

enum { UVRIA_TORNEIOS = 14 };
typedef struct { int16_t jogadores[5]; } uvria_CTeamRoles;      /* capitão e batedores, por ETeamManRole */
typedef struct {
    uint8_t temporadas;                 /* que faltam */
    uint8_t desconhecido_1[3];
    int32_t salario;                    /* 4 */
    bool a_venda, emprestado;           /* 8 */
    uint8_t desconhecido_a[2];
    int32_t clube;                      /* 0xc: de quem é o passe, -2 = do próprio time (provável) */
    uint8_t recusas;                    /* 0x10 */
    uint8_t desconhecido_11[3];
} uvria_ContratoDoJogador;
typedef struct {
    int32_t id;                         /* -1 = vazio */
    uint8_t lesao;                      /* semanas que faltam */
    uint8_t desconhecido_5[3];
    int32_t energia;                    /* 8, cheia em 37500 */
    uint8_t moral;                      /* 0xc */
    uint8_t suspenso[UVRIA_TORNEIOS];   /* 0xd, jogos de gancho em cada torneio */
    uint8_t amarelos[UVRIA_TORNEIOS];   /* 0x1b */
    uint8_t desconhecido_29[3];
    uvria_ContratoDoJogador contrato;   /* 0x2c */
} uvria_TSeasonPlayerState;
UVRIA_LAYOUT_FIXO(uvria_ContratoDoJogador, recusas, 0x10);
UVRIA_LAYOUT_FIXO(uvria_TSeasonPlayerState, contrato, 0x2c);
UVRIA_TAMANHO_FIXO(uvria_TSeasonPlayerState, 0x40);

enum { UVRIA_TECNICO_CARREIRA = 1 };    /* ETeamManType */
struct uvria_CTeamManagement {
    uvria_TSeasonPlayerState jogadores[32];
    uvria_CTeamLineup escalacao;        /* 0x800 */
    uvria_CTeamTactics tatica;          /* 0x84c */
    uvria_CTeamRoles funcoes;           /* 0x84e */
    int32_t tipo;                       /* 0x858 */
    uint8_t desconhecido_85c;
    int32_t time;                       /* 0x860 */
    uint16_t jogador_fixo;
    uvria_CTeam *dono;                  /* 0x868 */
};
UVRIA_LAYOUT_FIXO(uvria_CTeamManagement, escalacao, 0x800);
UVRIA_LAYOUT_FIXO(uvria_CTeamManagement, funcoes, 0x84e);
UVRIA_LAYOUT_FIXO(uvria_CTeamManagement, tipo, 0x858);
UVRIA_LAYOUT_FIXO(uvria_CTeamManagement, jogador_fixo, 0x864);
UVRIA_LAYOUT32(uvria_CTeamManagement, dono, 0x868);
UVRIA_TAMANHO32(uvria_CTeamManagement, 0x86c);
#endif
