/* Estatísticas do time com menu e campo. */
#ifndef UVRIA_CFESTEAMSTATS_H
#define UVRIA_CFESTEAMSTATS_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
    uvria_CFEComponent *campo;
} uvria_CFESTeamStats;
UVRIA_LAYOUT32(uvria_CFESTeamStats, menu, 0xec);
UVRIA_LAYOUT32(uvria_CFESTeamStats, campo, 0xf0);
#endif
