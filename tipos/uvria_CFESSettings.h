/* Menu de configurações do jogo. */
#ifndef UVRIA_CFESSETTINGS_H
#define UVRIA_CFESSETTINGS_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
} uvria_CFESSettings;
UVRIA_LAYOUT32(uvria_CFESSettings, menu, 0xec);
#endif
