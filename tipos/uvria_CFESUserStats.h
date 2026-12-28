/* Estatísticas gerais, carreira, títulos e finanças do usuário. */
#ifndef UVRIA_CFESUSERSTATS_H
#define UVRIA_CFESUSERSTATS_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t opcao;
    uvria_CFEComponent *menu;
    uvria_CFEComponent *geral;
    uvria_CFEComponent *carreira;
    uvria_CFEComponent *titulos;
    uvria_CFEComponent *financas;
} uvria_CFESUserStats;
UVRIA_LAYOUT32(uvria_CFESUserStats, opcao, 0xec);
UVRIA_LAYOUT32(uvria_CFESUserStats, menu, 0xf0);
UVRIA_LAYOUT32(uvria_CFESUserStats, geral, 0xf4);
UVRIA_LAYOUT32(uvria_CFESUserStats, carreira, 0xf8);
UVRIA_LAYOUT32(uvria_CFESUserStats, titulos, 0xfc);
UVRIA_LAYOUT32(uvria_CFESUserStats, financas, 0x100);
#endif
