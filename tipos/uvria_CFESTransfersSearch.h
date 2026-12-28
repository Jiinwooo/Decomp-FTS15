/* Filtros e busca de jogadores para transferência. */
#ifndef UVRIA_CFESTRANSFERSSEARCH_H
#define UVRIA_CFESTRANSFERSSEARCH_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *filtros[7];
} uvria_CFESTransfersSearch;
UVRIA_LAYOUT32(uvria_CFESTransfersSearch, filtros, 0xec);
#endif
