/* Menu de opções com ajuste de valor e indicação de mudanças. */
#ifndef UVRIA_CFEMENU_H
#define UVRIA_CFEMENU_H
#include "uvria_CFEComponent.h"

typedef struct {
    bool alterada;
    uint8_t desconhecido_1[3];
    int32_t valor;
} uvria_Mudanca_menu;
UVRIA_LAYOUT32(uvria_Mudanca_menu, valor, 4);
UVRIA_TAMANHO32(uvria_Mudanca_menu, 8);

typedef struct {
    uint8_t desconhecido_0[0x24 + UVRIA_PONTEIROS(3)];
    int32_t alinhamento;                /* 0x24 */
    uint8_t desconhecido_28[4];
    int32_t passo;
    bool repetir;
    uint8_t desconhecido_31[3];
    uint32_t cor_texto, cor_seta;
    uint8_t desconhecido_3c[4];
} uvria_Opcao_menu;
UVRIA_LAYOUT32(uvria_Opcao_menu, passo, 0x2c);
UVRIA_LAYOUT32(uvria_Opcao_menu, repetir, 0x30);
UVRIA_LAYOUT32(uvria_Opcao_menu, cor_texto, 0x34);
UVRIA_LAYOUT32(uvria_Opcao_menu, cor_seta, 0x38);
UVRIA_TAMANHO32(uvria_Opcao_menu, 0x40);

typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[8];
    int32_t estilo;
    uint8_t desconhecido_b4[4];
    float largura;                      /* 0xb8 */
    uint8_t desconhecido_bc[0xd0 - 0xbc];
    uvria_Mudanca_menu *mudancas;
    uint8_t desconhecido_d4[8];
    uvria_Opcao_menu *opcoes;
    uint8_t desconhecido_e0[16];
} uvria_CFEMenu;
UVRIA_LAYOUT32(uvria_CFEMenu, total, 0xa4);
UVRIA_LAYOUT32(uvria_CFEMenu, estilo, 0xb0);
UVRIA_LAYOUT32(uvria_CFEMenu, largura, 0xb8);
UVRIA_LAYOUT32(uvria_CFEMenu, mudancas, 0xd0);
UVRIA_LAYOUT32(uvria_CFEMenu, opcoes, 0xdc);
UVRIA_TAMANHO32(uvria_CFEMenu, 0xf0);
#endif
