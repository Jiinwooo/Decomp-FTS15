/* Escolha do tipo de treinamento e exibição das estatísticas. */
#ifndef UVRIA_CFESCOACHINGSELECTTYPE_H
#define UVRIA_CFESCOACHINGSELECTTYPE_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
} uvria_CFESCoachingSelectType;
UVRIA_LAYOUT32(uvria_CFESCoachingSelectType, menu, 0xec);
#endif
