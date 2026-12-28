/* Menu com uma opção em cada painel. */
#ifndef UVRIA_CFEPANELMENU_15_H
#define UVRIA_CFEPANELMENU_15_H
#include "uvria_CFEPanel_15.h"

typedef uvria_letra *uvria_Rotulo_painel_15;
typedef struct {
    int32_t tipo;               /* EButtonStyle: 0 botão, 1 e 2 valor com setas */
    void *rotulo;               /* número do texto (-1 = nenhum) ou o próprio texto, quando o menu não tem_rotulos. No ARM64 precisa da largura de um ponteiro */
    bool linha_inteira, bloqueada;
    float escala;
    const int32_t *valores;
    uvria_Rotulo_painel_15 *textos;
    int32_t inicio, total;
    int32_t *valor;
    int32_t alinhamento;
    bool dinheiro, com_unidade;
    int32_t passo;
    const char *imagem;
    bool destacada;
} uvria_Opcao_painel_15;
UVRIA_LAYOUT32(uvria_Opcao_painel_15, escala, 0xc);
UVRIA_LAYOUT32(uvria_Opcao_painel_15, valor, 0x20);
UVRIA_LAYOUT32(uvria_Opcao_painel_15, destacada, 0x34);
UVRIA_TAMANHO32(uvria_Opcao_painel_15, 0x38);

typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    float altura, largura, espaco;
    int32_t apertada;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    bool tem_rotulos;           /* os rótulos são números */
    uint8_t desconhecido_c1[7];
    uvria_Opcao_painel_15 *opcoes;
    uvria_CFEPanel_15 **paineis;
    int32_t selecionada;
    bool selecao_fixa, mostra_rotulo;
} uvria_CFEPanelMenu_15;
UVRIA_LAYOUT32(uvria_CFEPanelMenu_15, tem_rotulos, 0xc0);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_15, opcoes, 0xc8);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_15, mostra_rotulo, 0xd5);
#endif
