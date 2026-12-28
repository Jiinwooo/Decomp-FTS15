/* Tela do clube e acesso às estatísticas do campeonato. */
#ifndef UVRIA_CFESSEASONMYCLUB_H
#define UVRIA_CFESSEASONMYCLUB_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent **itens;
    uvria_CFEComponent *menu;
} uvria_CFESSeasonMyClub;
UVRIA_LAYOUT32(uvria_CFESSeasonMyClub, itens, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonMyClub, menu, 0xf0);
#endif
