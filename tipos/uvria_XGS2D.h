/* Pontos de textura, entradas de atlas e vértices usados pelo desenho 2D. */
#ifndef UVRIA_XGS2D_H
#define UVRIA_XGS2D_H
#include "uvria_CXGS2D_BatchController.h"
#include "uvria_CXGSTextureManager.h"
typedef struct { float u,v,largura,altura; } uvria_UV2D;
typedef struct { float x,y; uint32_t cor; float u,v; } uvria_Vertice2D;
typedef struct { uint16_t largura; uint8_t dados_02[2]; uint16_t altura; uint8_t dados_06[2];
    float largura_uv,altura_uv; } uvria_Textura2D;
typedef struct { uint8_t dados_00[4]; uint16_t indice_textura,reservado; uvria_UV2D uv; uint8_t dados_18[8]; } uvria_ItemAtlas2D;
typedef struct { uint8_t dados_00[0x24]; uvria_Textura2D **texturas; uint16_t total,reservado; uvria_ItemAtlas2D *itens; } uvria_Atlas2D;
UVRIA_TAMANHO_FIXO(uvria_UV2D,16);
UVRIA_TAMANHO_FIXO(uvria_Vertice2D,20);
UVRIA_LAYOUT32(uvria_Textura2D,largura_uv,8);
UVRIA_LAYOUT32(uvria_Textura2D,altura_uv,12);
UVRIA_TAMANHO_FIXO(uvria_ItemAtlas2D,32);
UVRIA_LAYOUT32(uvria_Atlas2D,texturas,0x24);
UVRIA_LAYOUT32(uvria_Atlas2D,total,0x28);
UVRIA_LAYOUT32(uvria_Atlas2D,itens,0x2c);
#endif
