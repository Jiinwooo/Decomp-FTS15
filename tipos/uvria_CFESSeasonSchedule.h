/* Calendário de jogos da temporada. */
#ifndef UVRIA_CFESSEASONSCHEDULE_H
#define UVRIA_CFESSEASONSCHEDULE_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *agenda;
    uvria_CFEComponent **tabelas;
} uvria_CFESSeasonSchedule;
UVRIA_LAYOUT32(uvria_CFESSeasonSchedule, agenda, 0xec);
UVRIA_LAYOUT32(uvria_CFESSeasonSchedule, tabelas, 0xf0);
#endif
