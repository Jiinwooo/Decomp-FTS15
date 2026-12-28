/* Objetivos mensais e da temporada. */
#ifndef UVRIA_CFESSEASONOBJECTIVES_H
#define UVRIA_CFESSEASONOBJECTIVES_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *temporada;
    uvria_CFEComponent *mes;
    bool investiu;
} uvria_CFESSeasonObjectives;
UVRIA_LAYOUT32(uvria_CFESSeasonObjectives, temporada, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonObjectives, mes, 0xf0);
UVRIA_LAYOUT32(uvria_CFESSeasonObjectives, investiu, 0xf4);
#endif
