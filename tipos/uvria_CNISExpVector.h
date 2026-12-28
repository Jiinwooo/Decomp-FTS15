#ifndef UVRIA_CNISEXPVECTOR_H
#define UVRIA_CNISEXPVECTOR_H
#include "uvria_CNISExpression.h"
typedef struct {
    uvria_CNISExpression base;
    int32_t tipo_vetor;
    uint8_t eixo, relativo;
    void *componentes; float vetor[3];
} uvria_CNISExpVector;
UVRIA_LAYOUT32(uvria_CNISExpVector, tipo_vetor, 0x1c);
UVRIA_LAYOUT32(uvria_CNISExpVector, componentes, 0x24);
#endif
