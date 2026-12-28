#ifndef UVRIA_CNISACT_H
#define UVRIA_CNISACT_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CNISAct uvria_CNISAct;
typedef struct uvria_CNISScene uvria_CNISScene;
/* Início de uma cena, suficiente para a consulta da duração pelo ato. */
typedef struct {
    uvria_CNISAct *ato;
    uint8_t desconhecido_4[6];
    int16_t duracao;
} uvria_CNISScene_ato;
UVRIA_LAYOUT32(uvria_CNISScene_ato, duracao, 0xa);
typedef struct { uint8_t primeiro, demais[5]; } uvria_GrupoGatilho;
struct uvria_CNISAct {
    uint8_t desconhecido_0[4];
    uint8_t total, atual;
    uvria_GrupoGatilho grupos[3]; /* O primeiro byte do terceiro grupo também indica o time. */
    uint8_t desconhecido_18[8];
    uvria_CNISScene_ato *cenas[20];
    uint8_t desconhecido_70[4];
    void *dados;
};
UVRIA_LAYOUT32(uvria_CNISAct, grupos[2].primeiro, 0x12);
UVRIA_LAYOUT32(uvria_CNISAct, cenas, 0x20);
UVRIA_LAYOUT32(uvria_CNISAct, dados, 0x74);
#endif
