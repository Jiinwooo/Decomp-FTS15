/* Tabela com cabeçalhos, seleção e destaque de células. */
#ifndef UVRIA_CFETABLE_H
#define UVRIA_CFETABLE_H
#include "uvria_CFEComponent.h"

typedef struct uvria_CFETableCell_tabela uvria_CFETableCell_tabela;
typedef struct { bool ativo; } uvria_Efeito_tabela;

typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho;
    uvria_Efeito_tabela *pulso;
    int32_t colunas;
    int32_t linhas;
    int32_t total;
    uvria_CFETableCell_tabela **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao;
    int32_t tipo_destaque;
    uvria_TPoint selecao;
    uvria_TPoint destaque;
    uint8_t desconhecido_d8[0xec - 0xd8];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente;
    uint8_t desconhecido_f9;
    bool efeitos_iniciados;
    uint8_t desconhecido_fb[5 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;
} uvria_CFETable;
UVRIA_LAYOUT32(uvria_CFETable, brilho, 0xa4);
UVRIA_LAYOUT32(uvria_CFETable, pulso, 0xa8);
UVRIA_LAYOUT32(uvria_CFETable, colunas, 0xac);
UVRIA_LAYOUT32(uvria_CFETable, linhas, 0xb0);
UVRIA_LAYOUT32(uvria_CFETable, total, 0xb4);
UVRIA_LAYOUT32(uvria_CFETable, celulas, 0xb8);
UVRIA_LAYOUT32(uvria_CFETable, tipo_selecao, 0xc0);
UVRIA_LAYOUT32(uvria_CFETable, tipo_destaque, 0xc4);
UVRIA_LAYOUT32(uvria_CFETable, selecao, 0xc8);
UVRIA_LAYOUT32(uvria_CFETable, destaque, 0xd0);
UVRIA_LAYOUT32(uvria_CFETable, coluna_ordenada, 0xec);
UVRIA_LAYOUT32(uvria_CFETable, crescente, 0xf8);
UVRIA_LAYOUT32(uvria_CFETable, efeitos_iniciados, 0xfa);
UVRIA_LAYOUT32(uvria_CFETable, titulo, 0x100);
#endif
