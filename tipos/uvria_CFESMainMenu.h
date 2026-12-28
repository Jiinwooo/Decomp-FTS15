/* Menu principal, início da carreira e avisos de atualização. */
#ifndef UVRIA_CFESMAINMENU_H
#define UVRIA_CFESMAINMENU_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[16];
    uvria_CFEComponent **itens;
    uvria_CFEComponent *menu;
} uvria_CFESMainMenu;
UVRIA_LAYOUT32(uvria_CFESMainMenu, itens, 0xfc);
UVRIA_LAYOUT32(uvria_CFESMainMenu, menu, 0x100);
#endif
