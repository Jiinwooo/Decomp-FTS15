/* Célula de tabela com rótulo e opções de desenho. */
#ifndef UVRIA_CFETABLECELL_H
#define UVRIA_CFETABLECELL_H
#include "uvria_CFETable.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    void *dados;
    int32_t parametro;
    uvria_letra *rotulo;
    uvria_CFETable *tabela;
    int32_t conteudo;
    int32_t opcoes;
    uint8_t desconhecido_c0[12];
    float desvio_texto_y;
    uint8_t desconhecido_d0[12];
    int32_t alinhamento;
    uint8_t desconhecido_e0[8];
    void *auxiliar;
} uvria_CFETableCell;
UVRIA_LAYOUT32(uvria_CFETableCell, dados, 0xa8);
UVRIA_LAYOUT32(uvria_CFETableCell, parametro, 0xac);
UVRIA_LAYOUT32(uvria_CFETableCell, rotulo, 0xb0);
UVRIA_LAYOUT32(uvria_CFETableCell, tabela, 0xb4);
UVRIA_LAYOUT32(uvria_CFETableCell, conteudo, 0xb8);
UVRIA_LAYOUT32(uvria_CFETableCell, opcoes, 0xbc);
UVRIA_LAYOUT32(uvria_CFETableCell, desvio_texto_y, 0xcc);
UVRIA_LAYOUT32(uvria_CFETableCell, alinhamento, 0xdc);
UVRIA_LAYOUT32(uvria_CFETableCell, auxiliar, 0xe8);
#endif
