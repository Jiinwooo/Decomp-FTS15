/* TImage da interface: a textura pode ser independente ou uma região de atlas. */
#ifndef UVRIA_FTS2D_H
#define UVRIA_FTS2D_H
#include "uvria_CXGSTexture.h"
typedef struct uvria_Atlas_2d uvria_Atlas_2d;
typedef struct {
    uvria_CXGSTexture *textura;uvria_Atlas_2d *atlas;uint16_t regiao,reservado_a;
    bool tem_textura,usa_atlas;uint8_t reservado_e[2];int32_t meia_largura,meia_altura;
} uvria_Imagem_2d;
UVRIA_LAYOUT32(uvria_Imagem_2d,atlas,4);
UVRIA_LAYOUT32(uvria_Imagem_2d,regiao,8);
UVRIA_LAYOUT32(uvria_Imagem_2d,usa_atlas,0xd);
UVRIA_LAYOUT32(uvria_Imagem_2d,meia_largura,0x10);
UVRIA_TAMANHO32(uvria_Imagem_2d,0x18);
typedef struct {float u1,v1,u2,v2;} uvria_Recorte_2d;
#endif
