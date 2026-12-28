/* Uma partícula dos efeitos de menu. */
#ifndef UVRIA_PARTICULA_15_H
#define UVRIA_PARTICULA_15_H
#include "uvria_pontos.h"

typedef struct {
    uint32_t tipo;
    uvria_CXGSVector32 posicao, velocidade, aceleracao;
    uvria_CXGSVector32 empurrao;        /* só os do tipo 8 usam */
    uvria_CXGSVector32 rotacao;
    int32_t ativo, vida;
    float tamanho, largura, altura, encolhe;
    float giro, aceleracao_giro, angulo;
    uint32_t cor;
} uvria_Particula_15;
UVRIA_LAYOUT_FIXO(uvria_Particula_15, ativo, 0x40);
UVRIA_TAMANHO_FIXO(uvria_Particula_15, 0x68);
#endif
