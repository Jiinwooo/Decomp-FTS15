/* A tabela inteira (0x118 bytes), para quem cria uma. É a mesma CFETable, com a parte que os outros cabeçalhos não nomeiam. */
#ifndef UVRIA_CFETABLE_13_H
#define UVRIA_CFETABLE_13_H
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho, *pulso;
    int32_t colunas, linhas, total;                 /* 0xac */
    uvria_CFETableCell_tabela **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao, tipo_destaque;            /* 0xc0 */
    uvria_TPoint selecao, destaque;                 /* 0xc8 */
    uint8_t desconhecido_d8[0xe8 - 0xd8];
    bool interativa;                                /* 0xe8 */
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;
    uint8_t desconhecido_f0[8];
    bool crescente;                                 /* 0xf8 */
    uint8_t desconhecido_f9;
    bool efeitos_iniciados;
    uint8_t desconhecido_fb[5 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;                             /* 0x100 */
    uint8_t desconhecido_110[8];
} uvria_CFETable_13;
UVRIA_LAYOUT32(uvria_CFETable_13, linhas, 0xb0);
UVRIA_LAYOUT32(uvria_CFETable_13, selecao, 0xc8);
UVRIA_LAYOUT32(uvria_CFETable_13, interativa, 0xe8);
UVRIA_LAYOUT32(uvria_CFETable_13, titulo, 0x100);
UVRIA_TAMANHO32(uvria_CFETable_13, 0x118);
#endif
