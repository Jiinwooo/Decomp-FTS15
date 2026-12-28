/* A janela de trocar moedas por dinheiro do clube ("Invest in club"): a peça com o seletor e a tabela, e a caixa em volta dela. */
#ifndef UVRIA_CFECREDITEXCHANGE_H
#define UVRIA_CFECREDITEXCHANGE_H
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"
#include "uvria_CFEMenu_15.h"
#include "uvria_CFETable_15.h"

enum { UVRIA_TROCA_ESTADIO = 1, UVRIA_TROCA_JOGADOR = 2 };
enum { UVRIA_TROCA_PASSO = 10, UVRIA_TROCA_MAXIMO = 5000 };
typedef struct {                        /* TCreditExchangeTypeInfo: para que é o dinheiro */
    int32_t tipo;
    int32_t preco;
    bool confirmada;
} uvria_Motivo_da_troca;
UVRIA_LAYOUT_FIXO(uvria_Motivo_da_troca, confirmada, 8);

typedef struct {                        /* o botão, com a parte que liga e desliga */
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb5 - 0xa4];
    bool ligado;                        /* 0xb5 */
    uint8_t desconhecido_b6[0x4c4 - 0xb6];
} uvria_Botao_da_troca;
UVRIA_LAYOUT32(uvria_Botao_da_troca, ligado, 0xb5);
UVRIA_TAMANHO32(uvria_Botao_da_troca, 0x4c4);

typedef struct {
    uvria_CFEComponent peca;
    uvria_CFEMenu_15 *menu;             /* 0xa4: o seletor de moedas */
    uvria_CFETable_15 *tabela;          /* 0xa8 */
    uvria_Botao_da_troca *investir, *cancelar;
    uvria_CFEComponent *extra;          /* 0xb4: ninguém preenche */
    float x, y, largura, altura;
    uint8_t desconhecido_c8[4];
    const uvria_Motivo_da_troca *motivo;        /* 0xcc; NULL nas finanças */
    bool texto_escuro;
    int32_t moedas, dinheiro, maximo;   /* 0xd4 */
    float texto_y, desvio_y;
} uvria_CFECreditExchange;
UVRIA_LAYOUT32(uvria_CFECreditExchange, menu, 0xa4);
UVRIA_LAYOUT32(uvria_CFECreditExchange, extra, 0xb4);
UVRIA_LAYOUT32(uvria_CFECreditExchange, motivo, 0xcc);
UVRIA_LAYOUT32(uvria_CFECreditExchange, moedas, 0xd4);
UVRIA_LAYOUT32(uvria_CFECreditExchange, desvio_y, 0xe4);
UVRIA_TAMANHO32(uvria_CFECreditExchange, 0xe8);
#endif
