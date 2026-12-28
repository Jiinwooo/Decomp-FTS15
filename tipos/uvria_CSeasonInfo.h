/* Tipos de CSeasonMonthlyInfo e CSeasonPerTurnInfo (FTS15): o que o técnico fez no mês e na rodada, para os objetivos da carreira. */
#ifndef UVRIA_CSEASONINFO_H
#define UVRIA_CSEASONINFO_H
#include "uvria_fts15_tipos.h"

typedef struct {
    uint8_t gols_feitos, amarelos, vermelhos, gols_sofridos;
    uint8_t treinos_time, treinos_individuais;
    uint8_t contratacoes, treinadores;
    uint8_t vitorias, derrotas;
    bool contratou_goleiro, contratou_zagueiro;
    bool ampliou_estadio, renovou_contrato;
    bool contratou_meia, contratou_atacante;
    bool investiu_no_clube;             /* 0x10 */
} uvria_CSeasonMonthlyInfo;
UVRIA_TAMANHO_FIXO(uvria_CSeasonMonthlyInfo, 0x11);

typedef struct {
    int16_t desconhecido_0;
    int16_t time_casa, time_fora;       /* -2 = nenhum */
    int16_t desconhecido_6[122];
} uvria_TSeasonMatchScoreInfo;
UVRIA_TAMANHO_FIXO(uvria_TSeasonMatchScoreInfo, 0xfa);
typedef struct { int32_t desconhecido_0, desconhecido_4; } uvria_TSeasonMatchOtherInfo;

typedef struct {
    bool achou_proxima;
    uvria_TSeasonMatchScoreInfo placar;         /* 0x02 */
    uvria_TSeasonMatchOtherInfo outros;         /* 0xfc */
    bool simulou_ultima;                        /* 0x104 */
    int32_t creditos_objetivos, xp_objetivos;   /* 0x108 */
    bool desconhecido_110;
} uvria_CSeasonPerTurnInfo;
UVRIA_LAYOUT_FIXO(uvria_CSeasonPerTurnInfo, placar, 2);
UVRIA_LAYOUT_FIXO(uvria_CSeasonPerTurnInfo, outros, 0xfc);
UVRIA_LAYOUT_FIXO(uvria_CSeasonPerTurnInfo, creditos_objetivos, 0x108);
UVRIA_LAYOUT_FIXO(uvria_CSeasonPerTurnInfo, desconhecido_110, 0x110);
#endif
