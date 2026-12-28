/* Resumo da temporada, próximos jogos, objetivos e agentes. */
#ifndef UVRIA_CFESSEASONHUB_H
#define UVRIA_CFESSEASONHUB_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
    uint8_t desconhecido_f0[16];
    uvria_CFEComponent **estatisticas;
} uvria_CFESSeasonHub;
UVRIA_LAYOUT32(uvria_CFESSeasonHub, menu, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonHub, estatisticas, 0x100);
#endif
