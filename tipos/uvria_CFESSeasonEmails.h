/* Caixa de entrada e decisões sobre ofertas de emprego. */
#ifndef UVRIA_CFESSEASONEMAILS_H
#define UVRIA_CFESSEASONEMAILS_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    void *tracado;
} uvria_CFESSeasonEmails;
UVRIA_LAYOUT32(uvria_CFESSeasonEmails, tracado, 0xec);
#endif
