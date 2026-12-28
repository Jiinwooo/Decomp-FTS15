/* Tela do treino: o menu ocupa todo o componente abaixo do título. */
#ifndef UVRIA_CFESTRAININGMENU_H
#define UVRIA_CFESTRAININGMENU_H
#include "uvria_CFEScreen.h"
#include "uvria_CFEMenu.h"
typedef struct {uvria_CFEScreen tela;uvria_CFEMenu *menu;} uvria_CFESTrainingMenu;
UVRIA_LAYOUT32(uvria_CFESTrainingMenu,menu,0x2c);
#endif
