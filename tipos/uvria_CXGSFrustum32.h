/* Seis planos de corte e os limites da caixa alinhada aos eixos. */
#ifndef UVRIA_CXGSFRUSTUM32_H
#define UVRIA_CXGSFRUSTUM32_H
#include "uvria_pontos.h"
typedef struct { uvria_CXGSVector32 normal; float constante; } uvria_Plano_frustum;
typedef struct { uvria_Plano_frustum planos[6]; } uvria_CXGSFrustum32;
typedef struct {
    uvria_CXGSVector32 minimo, maximo, centro, semieixo;
    uint8_t atualizar;
} uvria_CXGSAABB32_frustum;
UVRIA_LAYOUT_FIXO(uvria_CXGSAABB32_frustum, atualizar, 0x30);
UVRIA_TAMANHO_FIXO(uvria_CXGSFrustum32, 0x60);
#endif
