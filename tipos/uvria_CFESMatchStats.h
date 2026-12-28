/* Estatísticas, resultados de torneio e revanche. */
#ifndef UVRIA_CFESMATCHSTATS_H
#define UVRIA_CFESMATCHSTATS_H
#include "uvria_CFEPanelScreen.h"

#include "uvria_CFETable.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[8 + UVRIA_PONTEIROS(2)];
    int32_t resultado;
    uvria_CFETable *resultados[12];
    uvria_CFETable *classificacao[12];
    uint8_t desconhecido_158[20];
    uvria_CFEComponent *menu;
    struct uvria_Seletor_stats *seletor_grupo;
    int32_t opcao;
    void *rodadas[12];
    uint8_t desconhecido_1a8[4];
    int32_t torneio;
} uvria_CFESMatchStats;
UVRIA_LAYOUT32(uvria_CFESMatchStats, resultado, 0xf4);
UVRIA_LAYOUT32(uvria_CFESMatchStats, resultados, 0xf8);
UVRIA_LAYOUT32(uvria_CFESMatchStats, classificacao, 0x128);
UVRIA_LAYOUT32(uvria_CFESMatchStats, menu, 0x16c);
UVRIA_LAYOUT32(uvria_CFESMatchStats, seletor_grupo, 0x170);
UVRIA_LAYOUT32(uvria_CFESMatchStats, opcao, 0x174);
UVRIA_LAYOUT32(uvria_CFESMatchStats, rodadas, 0x178);
UVRIA_LAYOUT32(uvria_CFESMatchStats, torneio, 0x1ac);
#endif
