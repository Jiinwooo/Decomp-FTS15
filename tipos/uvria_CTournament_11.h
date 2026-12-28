/* Torneio da carreira por inteiro (FTS15). O bloco todo, com ponteiros e tudo, é gravado no save. */
#ifndef UVRIA_CTOURNAMENT_11_H
#define UVRIA_CTOURNAMENT_11_H
#include "uvria_Torneio_11.h"

typedef struct {                        /* TTournamentPlayerStat */
    uint16_t id;                        /* 0xffff = lugar vago */
    uint8_t posicao, nota;              /* EPlayerPosition; nota geral do jogador */
    uint8_t forma;                      /* 4: pontos por gol, passe e cartão, zerados todo mês */
    uint8_t jogos, entrou, gols;        /* 5, 6 (veio do banco), 7 */
    uint8_t assistencias, amarelos, vermelhos, desconhecido_b;
} uvria_NumerosDoJogador_11;
UVRIA_TAMANHO_FIXO(uvria_NumerosDoJogador_11, 0xc);
enum { UVRIA_JOGADORES_NO_TIME_11 = 32 };
typedef struct {                        /* TTournamentTeamStat */
    uint16_t time;
    uint8_t forma, media[4], desconhecido_7;    /* media: nota média por posição */
    uvria_NumerosDoJogador_11 jogadores[UVRIA_JOGADORES_NO_TIME_11];
} uvria_NumerosDoTime_11;
UVRIA_LAYOUT_FIXO(uvria_NumerosDoTime_11, jogadores, 8);
UVRIA_TAMANHO_FIXO(uvria_NumerosDoTime_11, 0x188);

typedef struct { uint8_t sobem, rebaixam, desconhecido_2[6]; } uvria_RegrasDoTorneio_11;
UVRIA_TAMANHO_FIXO(uvria_RegrasDoTorneio_11, 8);

typedef struct {                        /* MC_tTournamentHardCodedInfo, por ETournamentID */
    int32_t turnos, grupos;
    const uint8_t *jogos;               /* tabela pronta, uma linha por rodada */
    int32_t desconhecido_c;
    uvria_RegrasDoTorneio_11 regras;    /* 0x10 */
    intptr_t desconhecido_18;
    bool sorteia, liga;                 /* 0x1c */
} uvria_TorneioFixo_11;
UVRIA_LAYOUT32(uvria_TorneioFixo_11, regras, 0x10);
UVRIA_LAYOUT32(uvria_TorneioFixo_11, sorteia, 0x1c);
UVRIA_TAMANHO32(uvria_TorneioFixo_11, 0x20);

enum { UVRIA_TORNEIOS_11 = 64, UVRIA_CANDIDATOS_11 = 96, UVRIA_RESERVAS_11 = 24 };
typedef struct {                        /* TTournamentGeneratedInfo, por ETournamentID */
    int32_t id, total, candidatos, rodadas;
    uint16_t times[UVRIA_CANDIDATOS_11];        /* 0x10 */
    int32_t times_por_grupo[UVRIA_GRUPOS_NO_TORNEIO_11];        /* 0xd0 */
    uint16_t reservas[UVRIA_RESERVAS_11];       /* 0x100: entram no lugar de quem falta ou está repetido */
} uvria_TorneioGerado_11;
UVRIA_LAYOUT_FIXO(uvria_TorneioGerado_11, times_por_grupo, 0xd0);
UVRIA_LAYOUT_FIXO(uvria_TorneioGerado_11, reservas, 0x100);
UVRIA_TAMANHO_FIXO(uvria_TorneioGerado_11, 0x130);

typedef struct { uint8_t *lugares; } uvria_OrdemDaRodada_11;    /* quem joga: posição em atual->times, aos pares; 0xff = folga */
typedef struct {                        /* CTournament */
    bool liga;
    int32_t id;                         /* ETournamentID */
    uint8_t rodadas, turnos;            /* 8 */
    bool usuario_entrou;
    uint8_t total;
    uint16_t *times;                    /* 0x0c: quem começou */
    uint8_t grupos;
    uint8_t *times_por_grupo;
    uvria_OrdemDaRodada_11 *jogos;      /* 0x18: uma linha a mais que as rodadas; só na liga */
    uvria_Classificacao_11 *tabela;
    uvria_RegrasDoTorneio_11 *regras;
    uint8_t rodada;                     /* 0x24 */
    uvria_RodadaBasica_11 *atual;
    uvria_Rodada_11 *anterior;
    uvria_RodadaBasica_11 *penultima;   /* 0x30: só nos torneios 3 e 0x31 */
    bool conta_numeros;
    uvria_NumerosDoTime_11 *numeros;    /* 0x38 */
    bool avisou_titulo;
    uint8_t desconhecido_3d[0x60 - 0x3d];
} uvria_Torneio_11;
UVRIA_LAYOUT32(uvria_Torneio_11, times, 0xc);
UVRIA_LAYOUT32(uvria_Torneio_11, rodada, 0x24);
UVRIA_LAYOUT32(uvria_Torneio_11, numeros, 0x38);
UVRIA_TAMANHO32(uvria_Torneio_11, 0x60);

typedef struct { int32_t jogador; uint16_t time; int32_t valor; } uvria_Destaque_11;     /* THighStatInfo */
UVRIA_TAMANHO_FIXO(uvria_Destaque_11, 0xc);
typedef struct { uint8_t desconhecido_0[4]; bool eliminado, campeao; } uvria_ResultadoDaSemana_11;      /* TSeasonMatchOtherInfo: o time do usuário */
typedef struct { int16_t desconhecido_0, casa, fora; uint8_t desconhecido_6[0xfc - 6]; } uvria_Confronto_11;  /* TSeasonMatchScoreInfo */
UVRIA_TAMANHO_FIXO(uvria_Confronto_11, 0xfc);
#endif
