/* Tela de configuração dos controles da partida. */
#ifndef UVRIA_CFESCONTROL_H
#define UVRIA_CFESCONTROL_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[0x114 - 0xec + UVRIA_PONTEIROS(2)];
    bool em_partida;
    uint8_t desconhecido_115[3];
    uvria_CFEComponent *controles[2];
    uvria_CFEComponent *menu;
    uint8_t desconhecido_124[4];
    uvria_CFEComponent *menu_painel;
} uvria_CFESControl;
UVRIA_LAYOUT32(uvria_CFESControl, em_partida, 0x114);
UVRIA_LAYOUT32(uvria_CFESControl, controles, 0x118);
UVRIA_LAYOUT32(uvria_CFESControl, menu, 0x120);
UVRIA_LAYOUT32(uvria_CFESControl, menu_painel, 0x128);
#endif
