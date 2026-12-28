/* Tela da loja e avisos de resultado de compra. */
#ifndef UVRIA_CFESSHOP_H
#define UVRIA_CFESSHOP_H
#include "uvria_CFEPanelScreen.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
    uint8_t desconhecido_f0[20 + UVRIA_PONTEIROS(4)];
    int32_t total;
} uvria_CFESShop;
UVRIA_LAYOUT32(uvria_CFESShop, menu, 0xec);
UVRIA_LAYOUT32(uvria_CFESShop, total, 0x104);
#endif
