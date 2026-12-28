/* Menu de opções: a peça inteira e cada linha dele. */
#ifndef UVRIA_CFEMENU_15_H
#define UVRIA_CFEMENU_15_H
#include "uvria_CFEMenu.h"

typedef uvria_letra *uvria_Rotulo_menu_15;
typedef struct {
    int32_t tipo;               /* EButtonStyle: 0 botão, 1 rótulo e valor com setas, 2 valor com setas nas pontas */
    int32_t rotulo;             /* número do texto; -1 = sem rótulo */
    bool linha_inteira, bloqueada, vip;
    float escala;
    const int32_t *valores;     /* textos dos valores, pelo número */
    uvria_Rotulo_menu_15 *textos;       /* ou os textos prontos */
    int32_t inicio, total;      /* faixa do valor; total -1 = sem limite */
    int32_t *valor;
    int32_t alinhamento, formato, passo;
    bool repetir;               /* segurar a seta continua mudando */
    uint32_t cor_texto, cor_seta, cor_fundo;
} uvria_Opcao_menu_15;
UVRIA_LAYOUT32(uvria_Opcao_menu_15, escala, 0xc);
UVRIA_LAYOUT32(uvria_Opcao_menu_15, valor, 0x20);
UVRIA_LAYOUT32(uvria_Opcao_menu_15, cor_fundo, 0x3c);
UVRIA_TAMANHO32(uvria_Opcao_menu_15, 0x40);
enum { MENU_COM_UNIDADE = 1, MENU_DINHEIRO_OU_NADA = 2, MENU_DINHEIRO = 4 };     /* formato */

typedef struct {
    uvria_CFEComponent peca;
    int32_t total, linhas_inteiras, colunas, estilo;
    float altura, largura, espaco;
    int32_t selecao, apertada;
    bool seta_esquerda;         /* qual seta da opção apertada */
    uint8_t desconhecido_cc[4];
    uvria_Mudanca_menu *mudancas;
    bool tem_rotulos;
    uint8_t desconhecido_d8[4];
    uvria_Opcao_menu_15 *opcoes;
    int32_t desconhecido_e0, quadros;   /* quadros com a seta apertada */
    bool como_esta;             /* não passa o texto para maiúsculas */
    int32_t fonte;
} uvria_CFEMenu_15;
UVRIA_LAYOUT32(uvria_CFEMenu_15, total, 0xa4);
UVRIA_LAYOUT32(uvria_CFEMenu_15, seta_esquerda, 0xc8);
UVRIA_LAYOUT32(uvria_CFEMenu_15, mudancas, 0xd0);
UVRIA_LAYOUT32(uvria_CFEMenu_15, tem_rotulos, 0xd4);
UVRIA_LAYOUT32(uvria_CFEMenu_15, opcoes, 0xdc);
UVRIA_LAYOUT32(uvria_CFEMenu_15, fonte, 0xec);
UVRIA_TAMANHO32(uvria_CFEMenu_15, 0xf0);
#endif
