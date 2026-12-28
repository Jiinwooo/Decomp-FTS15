/* Opções de menu distribuídas pelos painéis. */
#ifndef UVRIA_CFEPANELMENU_H
#define UVRIA_CFEPANELMENU_H
#include "uvria_CFEComponent.h"

typedef struct {
    uint8_t desconhecido_0[4];
    intptr_t id_texto;
    uint8_t desconhecido_8[0x24 - 8 + UVRIA_PONTEIROS(3)];
    int32_t alinhamento;
    uint8_t desconhecido_28[8];
    const char *imagem;
    uint8_t desconhecido_34[4];
} uvria_Opcao_painel;
UVRIA_LAYOUT32(uvria_Opcao_painel, id_texto, 4);
UVRIA_LAYOUT32(uvria_Opcao_painel, alinhamento, 0x24);
UVRIA_LAYOUT32(uvria_Opcao_painel, imagem, 0x30);
UVRIA_TAMANHO32(uvria_Opcao_painel, 0x38);

typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[0xbc - 0xa8];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEComponent **paineis;
} uvria_CFEPanelMenu;
UVRIA_LAYOUT32(uvria_CFEPanelMenu, total, 0xa4);
UVRIA_LAYOUT32(uvria_CFEPanelMenu, alteradas, 0xbc);
UVRIA_LAYOUT32(uvria_CFEPanelMenu, opcoes, 0xc8);
UVRIA_LAYOUT32(uvria_CFEPanelMenu, paineis, 0xcc);
#endif
