/* Tabela com seleção e rolagem vertical pelo arrasto. */
#ifndef UVRIA_CFEBASICTABLESCROLL_H
#define UVRIA_CFEBASICTABLESCROLL_H
#include "uvria_CFETable.h"
typedef struct {
    uvria_CFETable tabela;
    uint8_t desconhecido_110[8];bool toque_ativo;
    uint8_t desconhecido_119[7];float velocidade,deslocamento,toque_x,toque_y;
    bool arrastando;uint8_t desconhecido_131[7];int32_t linha;
    bool selecionou,pressionado;uint8_t desconhecido_13e[2];int32_t quadros;
} uvria_CFEBasicTableScroll;
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll,toque_ativo,0x118);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll,velocidade,0x120);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll,arrastando,0x130);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll,linha,0x138);
UVRIA_LAYOUT32(uvria_CFEBasicTableScroll,quadros,0x140);
#endif
