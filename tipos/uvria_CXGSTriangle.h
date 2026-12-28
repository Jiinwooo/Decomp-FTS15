/* Coeficientes de interseção do triângulo projetado no seu eixo dominante. */
#ifndef UVRIA_CXGSTRIANGLE_H
#define UVRIA_CXGSTRIANGLE_H
#include "uvria_pontos.h"
typedef struct {
    uvria_CXGSVector32 normal;
    uint8_t eixo, reservado[3];
    float plano, razao_u, razao_v, origem_u, origem_v;
    float beta_v, beta_u, gama_u, gama_v;
    float distancia;
    uint8_t desconhecido_38[0x10 + UVRIA_PONTEIROS(3)];
} uvria_CXGSTriangle;
UVRIA_LAYOUT_FIXO(uvria_CXGSTriangle, distancia, 0x34);
UVRIA_TAMANHO32(uvria_CXGSTriangle, 72);
#endif
