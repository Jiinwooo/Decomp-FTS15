#ifndef UVRIA_CNISEXPINT_H
#define UVRIA_CNISEXPINT_H
#include "uvria_CNISExpression.h"
typedef struct {
    uvria_CNISExpression base;
    uint8_t opcoes, desconhecido_1d, componente, desconhecido_1f;
    int32_t valor;
} uvria_CNISExpInt;
UVRIA_LAYOUT32(uvria_CNISExpInt, opcoes, 0x1c);
UVRIA_LAYOUT32(uvria_CNISExpInt, valor, 0x20);
#endif
