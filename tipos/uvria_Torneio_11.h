/* Classificação e rodadas dos torneios da carreira (FTS15). Vai tudo para o save. */
#ifndef UVRIA_TORNEIO_11_H
#define UVRIA_TORNEIO_11_H
#include "uvria_fts15_tipos.h"
#include "uvria_CXGSFile.h"

typedef struct {                        /* TLeagueTableEntry */
    uint16_t time;
    uint8_t jogos, vitorias, derrotas, desconhecido_5;
    uint16_t gols_pro, gols_contra;
    uint8_t desconhecido_a[2];
    int32_t movimento;                  /* 0x0c: 0 ficou, 1 subiu, 2 desceu */
} uvria_Colocado_11;
UVRIA_LAYOUT_FIXO(uvria_Colocado_11, movimento, 0xc);
UVRIA_TAMANHO_FIXO(uvria_Colocado_11, 0x10);

typedef struct {                        /* CLeagueTable */
    uint8_t times, grupos;
    uvria_Colocado_11 *linhas;          /* 4: um grupo depois do outro */
    uint8_t *times_por_grupo;
    uint8_t grupos_no_inicio;           /* 0x0c */
} uvria_Classificacao_11;
UVRIA_LAYOUT32(uvria_Classificacao_11, linhas, 4);
UVRIA_LAYOUT32(uvria_Classificacao_11, grupos_no_inicio, 0xc);

typedef struct { uint16_t jogador; uint8_t desconhecido_2, desconhecido_3; } uvria_Gol_11;     /* 0xffff = nenhum */
UVRIA_TAMANHO_FIXO(uvria_Gol_11, 4);
enum { UVRIA_GOLS_POR_TIME_11 = 30, UVRIA_TIMES_NO_TORNEIO_11 = 48, UVRIA_GRUPOS_NO_TORNEIO_11 = 12, UVRIA_SEM_TIME_11 = 0xffff };
typedef struct { uvria_Gol_11 *gols; } uvria_GolsDoTime_11;

typedef struct {                        /* TTournamentRoundInfo: os times jogam aos pares (0 com 1, 2 com 3…) */
    uint8_t cabem_times, cabem_grupos, total, grupos;
    uint16_t *times;
    uint8_t *gols, *resultado;          /* por time */
    uint8_t *times_por_grupo;           /* 0x10 */
    uvria_GolsDoTime_11 *autores;       /* 0x14, por time */
} uvria_Rodada_11;
UVRIA_LAYOUT32(uvria_Rodada_11, times_por_grupo, 0x10);
UVRIA_LAYOUT32(uvria_Rodada_11, autores, 0x14);
UVRIA_TAMANHO32(uvria_Rodada_11, 0x18);

typedef struct {                        /* TTournamentRoundInfoBasic */
    uint8_t cabem_times, cabem_grupos, total, grupos;
    uint16_t *times;
    uint8_t *gols, *times_por_grupo;    /* o segundo tem um lugar por grupo */
} uvria_RodadaBasica_11;
UVRIA_TAMANHO32(uvria_RodadaBasica_11, 0x10);
#endif
