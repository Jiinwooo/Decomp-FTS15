/* O que um quadro de estatísticas mostra (CStat, 0x7c10 bytes): a carga muda com o tipo. */
#ifndef UVRIA_CSTAT_13_H
#define UVRIA_CSTAT_13_H
#include "uvria_CFESSeasonSummary_3.h"
#include "uvria_CSeasonSchedule.h"
enum { UVRIA_STAT_TEXTOS = 0, UVRIA_STAT_JOGO = 1, UVRIA_STAT_LIGA = 3, UVRIA_STAT_RODADA = 4 };
typedef struct {                        /* título na linha 0 */
    int32_t total;
    uvria_letra linhas[31][512];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_13;
UVRIA_TAMANHO32(uvria_CStat_13, 0x7c10);
typedef struct {                        /* os times que disputam a rodada */
    uvria_letra titulo[256];
    int32_t time_usuario, total, times[(0x7c04 - 0x208) / 4];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_rodada_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_rodada_13, times, 0x208);
UVRIA_TAMANHO32(uvria_CStat_rodada_13, 0x7c10);
typedef struct {                        /* o próximo jogo */
    uvria_letra titulo[256], torneio[512];
    int32_t casa, fora, desconhecido_608;
    uvria_CDateInfo data;
    uint8_t desconhecido_61c[0x7c04 - 0x61c];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_jogo_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_jogo_13, data, 0x60c);
UVRIA_TAMANHO32(uvria_CStat_jogo_13, 0x7c10);
typedef struct { uvria_Destaque_temporada_3 itens[3]; } uvria_Destaques_13;     /* os três primeiros de uma lista */
#endif
