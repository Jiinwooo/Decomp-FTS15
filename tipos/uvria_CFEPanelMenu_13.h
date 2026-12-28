/* O menu de painéis inteiro (0xd8 bytes), para quem cria um. */
#ifndef UVRIA_CFEPANELMENU_13_H
#define UVRIA_CFEPANELMENU_13_H
#include "uvria_CFEPanelMenu.h"
#include "uvria_CFEPanel.h"
typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[0xb4 - 0xa8];
    int32_t selecao;                    /* 0xb4 */
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
    uint8_t desconhecido_d0[8];
} uvria_CFEPanelMenu_13;
UVRIA_LAYOUT32(uvria_CFEPanelMenu_13, selecao, 0xb4);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_13, opcoes, 0xc8);
UVRIA_TAMANHO32(uvria_CFEPanelMenu_13, 0xd8);
typedef struct { uvria_CFEPanel *painel; } uvria_PonteiroPainel_13;
#endif
