#ifndef UVRIA_GFXBALL_H
#define UVRIA_GFXBALL_H
#include "uvria_GFXNET.h"
#include "uvria_CMatchSetup.h"
typedef struct { uvria_TPoint3D posicao; uint8_t desconhecido_0c[72]; int32_t orientacao[4]; } uvria_BolaGrafica;
typedef struct { int campos[2]; uintptr_t campo_8; int campo_c; uint8_t opcoes[8]; int minimo,maximo; } uvria_OpcoesTexturaBola;
typedef struct { uint32_t marca; uvria_OpcoesTexturaBola padrao; } uvria_GlobaisTexturaBola;
UVRIA_LAYOUT_FIXO(uvria_BolaGrafica,orientacao,84);
UVRIA_LAYOUT_FIXO(uvria_GlobaisTexturaBola,padrao,4);
#endif
