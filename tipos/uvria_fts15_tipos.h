/* Tipos da reescrita da libFTS15 (Uvria).
 * Não existe FTS15 de 64 bits: as estruturas são NOSSAS e os campos têm nome. Nada de somar deslocamento a ponteiro.
 * UVRIA_LAYOUT32 confere o deslocamento contra a original na ARM32. Na ARM64 vale uma regra só, por causa do pack(4) abaixo:
 * cada ponteiro cresce 4 bytes e nada mais anda. Assim, dois arquivos que desenham a mesma estrutura concordam sempre, desde que
 * os dois saibam onde há ponteiro: num trecho ainda não lido com ponteiros dentro, some UVRIA_PONTEIROS(quantos) ao tamanho.
 * Estrutura gravada em arquivo não pode ter ponteiro nem long: use UVRIA_LAYOUT_FIXO, que confere nas duas. */
#ifndef UVRIA_FTS15_TIPOS_H
#define UVRIA_FTS15_TIPOS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "uvria_fts15_libc.h"
#if UINTPTR_MAX != UINT32_MAX
#pragma pack(4)
#endif
#define UVRIA_PONTEIROS(quantos) ((quantos) * (sizeof(void *) - 4))

#define UVRIA_LAYOUT_FIXO(tipo, campo, onde) _Static_assert(offsetof(tipo, campo) == (onde), #tipo "." #campo)
#define UVRIA_TAMANHO_FIXO(tipo, bytes) _Static_assert(sizeof(tipo) == (bytes), #tipo)
#if UINTPTR_MAX == UINT32_MAX
#define UVRIA_LAYOUT32(tipo, campo, onde) UVRIA_LAYOUT_FIXO(tipo, campo, onde)
#define UVRIA_TAMANHO32(tipo, bytes) UVRIA_TAMANHO_FIXO(tipo, bytes)
#else
#define UVRIA_LAYOUT32(tipo, campo, onde) _Static_assert(1, "")
#define UVRIA_TAMANHO32(tipo, bytes) _Static_assert(1, "")
#endif

/* Marca o que ainda é do jogo, com o símbolo da original: UVRIA_JOGO(_ZN5CTeam7GetNameEv) extern const char *uvria_CTeam_GetName(...); */
#define UVRIA_JOGO(simbolo)

/* De um campo para a estrutura que o contém. Só para o vetor de new[] que guarda a contagem antes do primeiro elemento. */
#define UVRIA_DONO_DE(ponteiro, tipo, campo) ((tipo *)(void *)((char *)(ponteiro) - offsetof(tipo, campo)))

typedef uint16_t uvria_letra;   /* o wchar_t do jogo tem 16 bits; o do Android tem 32 */

typedef struct {                /* TLeagueTableEntry: uma linha da classificação */
    uint8_t desconhecido_0[2];  /* ainda não lido */
    uint8_t jogos, vitorias, derrotas;
    uint8_t desconhecido_5;
    uint16_t gols_pro, gols_contra;
    uint8_t desconhecido_10[6];
} uvria_TLeagueTableEntry;
UVRIA_LAYOUT_FIXO(uvria_TLeagueTableEntry, gols_pro, 6);
UVRIA_TAMANHO_FIXO(uvria_TLeagueTableEntry, 16);

typedef struct {                /* CLeagueTable: só o começo, a classe ainda não foi lida inteira */
    uint8_t desconhecido_0[4];
    uvria_TLeagueTableEntry *linhas;
} uvria_CLeagueTable;
UVRIA_LAYOUT32(uvria_CLeagueTable, linhas, 4);
#endif
