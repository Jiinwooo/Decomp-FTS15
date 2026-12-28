/* Entrada do nome do técnico na temporada. */
#ifndef UVRIA_CFESSEASONMANAGERNAME_H
#define UVRIA_CFESSEASONMANAGERNAME_H
#include "uvria_CFEPanelScreen.h"

#include "uvria_CFEKeyboard.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEKeyboard *teclado;
} uvria_CFESSeasonManagerName;
UVRIA_LAYOUT32(uvria_CFESSeasonManagerName, teclado, 0xec);
#endif
