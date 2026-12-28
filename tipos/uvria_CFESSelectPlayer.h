/* Seleção de jogador, lado do uniforme e opções de ajuda. */
#ifndef UVRIA_CFESSELECTPLAYER_H
#define UVRIA_CFESSELECTPLAYER_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    void *time;
    uvria_CFEComponent *campo;
    uvria_CFEComponent *menu;
} uvria_CFESSelectPlayer;
UVRIA_LAYOUT32(uvria_CFESSelectPlayer, time, 0xec);
UVRIA_LAYOUT32(uvria_CFESSelectPlayer, campo, 0xf0);
UVRIA_LAYOUT32(uvria_CFESSelectPlayer, menu, 0xf4);
#endif
