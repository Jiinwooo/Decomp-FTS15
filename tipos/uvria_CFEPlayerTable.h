/* Apresentação das linhas e segunda seleção da tabela de jogadores. */
#ifndef UVRIA_CFEPLAYERTABLE_H
#define UVRIA_CFEPLAYERTABLE_H
#include "uvria_CFETable.h"

typedef struct {
    uvria_CFETable tabela;
    uint8_t desconhecido_110[8]; void *equipe; int32_t categoria;
    void *dados_linhas;
    uint8_t desconhecido_124[0x100];
    float y_inicial;
    uint8_t desconhecido_228[12];
    uvria_TPoint secundaria;
} uvria_CFEPlayerTable;
UVRIA_LAYOUT32(uvria_CFEPlayerTable, dados_linhas, 0x120);
UVRIA_LAYOUT32(uvria_CFEPlayerTable, y_inicial, 0x224);
UVRIA_LAYOUT32(uvria_CFEPlayerTable, secundaria, 0x234);
#endif
