#ifndef UVRIA_CFEPANELMENU_3_H
#define UVRIA_CFEPANELMENU_3_H
#include "uvria_CFEPanelMenu.h"
typedef struct {
    int32_t tipo;
    intptr_t id;
    bool linha_inteira,inativa;
    uint8_t desconhecido_a[2];
    float escala;
    int32_t *valores;
    uvria_letra **textos;
    int32_t minimo,maximo;
    int32_t *valor;
    int32_t alinhamento;
    uint8_t desconhecido_28[4];
    int32_t passo;
    const char *imagem;
    uint8_t desconhecido_34[4];
} uvria_Opcao_painel_3;
UVRIA_LAYOUT32(uvria_Opcao_painel_3,inativa,9);
UVRIA_LAYOUT32(uvria_Opcao_painel_3,valor,0x20);
UVRIA_LAYOUT32(uvria_Opcao_painel_3,passo,0x2c);
UVRIA_TAMANHO32(uvria_Opcao_painel_3,0x38);
typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t pressionada;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel_3 *opcoes;
    uvria_CFEComponent **paineis;
    int32_t selecionada;
    bool selecao_fixa;
} uvria_CFEPanelMenu_3;
UVRIA_LAYOUT32(uvria_CFEPanelMenu_3,pressionada,0xb4);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_3,alteradas,0xbc);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_3,opcoes,0xc8);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_3,selecionada,0xd0);
UVRIA_LAYOUT32(uvria_CFEPanelMenu_3,selecao_fixa,0xd4);
#endif
