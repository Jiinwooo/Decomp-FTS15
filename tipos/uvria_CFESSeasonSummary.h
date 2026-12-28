/* Resumo da temporada e verificação dos objetivos. */
#ifndef UVRIA_CFESSEASONSUMMARY_H
#define UVRIA_CFESSEASONSUMMARY_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[4 + UVRIA_PONTEIROS(1)];
    uvria_CFEComponent *tabelas[5];
    uint8_t desconhecido_104[0x608];
    bool objetivos_conferidos;
} uvria_CFESSeasonSummary;
UVRIA_LAYOUT32(uvria_CFESSeasonSummary, tabelas, 0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonSummary, objetivos_conferidos, 0x70c);
#endif
