/* Animação de modelo: amostra e chaves de cada osso. */
#ifndef UVRIA_CXGSANIM_3_H
#define UVRIA_CXGSANIM_3_H
#include "uvria_pontos.h"
typedef struct { float x, y, z, w; } uvria_QuaternionAnim_3;
typedef struct { uint32_t cabecalho[2]; uvria_CXGSVector32 escala; uvria_QuaternionAnim_3 rotacao; uvria_CXGSVector32 posicao; } uvria_AmostraAnim_3;
UVRIA_LAYOUT_FIXO(uvria_AmostraAnim_3, rotacao, 0x14);
typedef struct {
    void *indices[4]; int32_t chaves[4];
    void *posicoes, *rotacoes, *escalas; uvria_AmostraAnim_3 *amostra;                       /* 0x20 */
} uvria_OssoAnim_3;
UVRIA_TAMANHO32(uvria_OssoAnim_3, 0x30);
typedef struct { uint32_t tipo; uint8_t desconhecido_04[8]; uvria_OssoAnim_3 *lista; int32_t ossos; } uvria_CabecalhoAnim_3;
UVRIA_LAYOUT32(uvria_CabecalhoAnim_3, lista, 0xc);
typedef struct { uint8_t desconhecido_00[8]; uint16_t total, raiz; void *nos; } uvria_HierarquiaAnim_3;
UVRIA_LAYOUT32(uvria_HierarquiaAnim_3, nos, 0xc);
#endif
