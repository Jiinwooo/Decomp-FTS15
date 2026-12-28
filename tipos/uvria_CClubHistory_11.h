/* Estádio e histórico de clubes da carreira (FTS15). O conteúdo vai para o save. */
#ifndef UVRIA_CCLUBHISTORY_11_H
#define UVRIA_CCLUBHISTORY_11_H
#include "uvria_fts15_tipos.h"
#include "uvria_CXGSFile.h"

enum { UVRIA_SETORES_11 = 8, UVRIA_TEXTURAS_DO_ESTADIO_11 = 10 };
typedef struct { char nome[0x20]; } uvria_NomeDaTextura_11;
typedef struct {
    uint8_t desconhecido_0[0xe34];
    uvria_NomeDaTextura_11 texturas[UVRIA_TEXTURAS_DO_ESTADIO_11];  /* 0xe34: um desenho por setor; "…construction…" durante a obra */
    uint8_t desconhecido_f74[0xfdc - 0xf74];
} uvria_AmbienteDoEstadio_11;           /* TEnvConfig */
UVRIA_LAYOUT_FIXO(uvria_AmbienteDoEstadio_11, desconhecido_f74, 0xf74);
UVRIA_TAMANHO_FIXO(uvria_AmbienteDoEstadio_11, 0xfdc);

typedef struct { int32_t semanas[UVRIA_SETORES_11]; } uvria_Obras_11;   /* TStadiumConstructionInfo: quanto falta em cada setor */
typedef struct {
    uvria_AmbienteDoEstadio_11 ambiente;
    uvria_Obras_11 obras;               /* 0xfdc */
    int32_t publico, jogos_em_casa, bilheteria;         /* 0xffc */
} uvria_Estadio_11;                     /* TSeasonStadiumInfo */
UVRIA_TAMANHO_FIXO(uvria_Estadio_11, 0x1008);

typedef struct {
    uint16_t time;
    uvria_Estadio_11 estadio;           /* 4 */
    int32_t desconhecido_100c;          /* nunca negativo */
} uvria_ClubeDoHistorico_11;            /* TSeasonClubHistoryInfo */
UVRIA_LAYOUT_FIXO(uvria_ClubeDoHistorico_11, estadio, 4);
UVRIA_TAMANHO_FIXO(uvria_ClubeDoHistorico_11, 0x1010);
typedef struct { int32_t total; uvria_ClubeDoHistorico_11 *clubes; } uvria_CClubHistory;
UVRIA_LAYOUT32(uvria_CClubHistory, clubes, 4);
#endif
