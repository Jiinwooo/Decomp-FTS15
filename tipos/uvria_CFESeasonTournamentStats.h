/* Quatro quadros de estatísticas de um torneio. */
#ifndef UVRIA_CFESEASONTOURNAMENTSTATS_H
#define UVRIA_CFESEASONTOURNAMENTSTATS_H
#include "uvria_CFEPanel.h"
#include "uvria_CFEPanelMenu.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_CFEComponent *quadros[4];
} uvria_CFESeasonTournamentStats;
UVRIA_LAYOUT32(uvria_CFESeasonTournamentStats,quadros[0],0xa4);
UVRIA_LAYOUT32(uvria_CFESeasonTournamentStats,quadros[3],0xb0);
#endif
