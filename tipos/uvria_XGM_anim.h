/* Animações do XGM: como ficam na memória e como estão no arquivo (32 bits). */
#ifndef UVRIA_XGM_ANIM_H
#define UVRIA_XGM_ANIM_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint8_t desconhecido_00[12];
    uint16_t *indices;
    int32_t n0,desconhecido_14,desconhecido_18,n3;
    uint8_t desconhecido_20[12];
    void *matrizes;
} uvria_AnimSub2_2;
typedef struct {
    uint16_t *indices[4];
    int32_t contagens[4];
    void *trilhas[4];
} uvria_AnimSub3_2;
typedef struct { int32_t tipo,chaves,indices; void *dados; int32_t ossos; } uvria_AnimXGM_2;
UVRIA_LAYOUT32(uvria_AnimSub2_2,indices,0xc);
UVRIA_LAYOUT32(uvria_AnimSub2_2,matrizes,0x2c);
UVRIA_TAMANHO32(uvria_AnimSub2_2,48);
UVRIA_TAMANHO32(uvria_AnimSub3_2,48);
UVRIA_LAYOUT32(uvria_AnimXGM_2,dados,0xc);
UVRIA_LAYOUT32(uvria_AnimXGM_2,ossos,0x10);
UVRIA_TAMANHO32(uvria_AnimXGM_2,20);
/* No arquivo os lugares dos ponteiros têm 4 bytes, nas duas arquiteturas. */
typedef struct { int32_t tipo,chaves,indices; uint32_t dados; int32_t ossos; } uvria_AnimDisco;
typedef struct { uint8_t desconhecido_00[12]; uint32_t indices; int32_t n0,desconhecido_14,desconhecido_18,n3; uint8_t desconhecido_20[12]; uint32_t matrizes; } uvria_AnimSub2Disco;
typedef struct { uint32_t indices[4]; int32_t contagens[4]; uint32_t trilhas[4]; } uvria_AnimSub3Disco;
UVRIA_TAMANHO_FIXO(uvria_AnimDisco,20);
UVRIA_TAMANHO_FIXO(uvria_AnimSub2Disco,48);
UVRIA_TAMANHO_FIXO(uvria_AnimSub3Disco,48);
/* Índices de vértice que cada osso move. */
typedef struct { uint16_t *indices; uint16_t total; } uvria_OssoXGM;
UVRIA_TAMANHO32(uvria_OssoXGM,8);
#endif
