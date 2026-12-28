/* Tipos de CFEPanelScreen (FTS15): tela feita de painéis. Quem herda começa com `uvria_CFEPanelScreen tela;`. */
#ifndef UVRIA_CFEPANELSCREEN_H
#define UVRIA_CFEPANELSCREEN_H
#include "uvria_CFEScreen.h"
#include "uvria_CFEPanel.h"

typedef struct {
    uvria_CFEScreen tela;
    uvria_CFEPanel *paineis[4][10];     /* 0x2c: [coluna][ordem] */
    int32_t totais[4];                  /* 0xcc */
    uint8_t desconhecido_dc[0xec - 0xdc];
} uvria_CFEPanelScreen;
UVRIA_LAYOUT32(uvria_CFEPanelScreen, paineis, 0x2c);
UVRIA_LAYOUT32(uvria_CFEPanelScreen, totais, 0xcc);
UVRIA_TAMANHO32(uvria_CFEPanelScreen, 0xec);
#endif
