/* Registros de modelos e cores usados pela interface em três dimensões. */
#ifndef UVRIA_CUI3D_H
#define UVRIA_CUI3D_H
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSVertexList.h"
typedef struct uvria_ModeloUI3D uvria_ModeloUI3D;
typedef struct uvria_AlvoUI3D uvria_AlvoUI3D;
typedef struct {uint8_t desconhecido_00[0x40 + UVRIA_PONTEIROS(1)];int32_t hash_textura;} uvria_MaterialUI3D;
UVRIA_LAYOUT32(uvria_MaterialUI3D,hash_textura,0x40);
typedef struct {uint8_t desconhecido_00[0x14];uint32_t cor;} uvria_TonalidadeUI3D;
UVRIA_LAYOUT32(uvria_TonalidadeUI3D,cor,0x14);
typedef struct {float vermelho,verde,azul,alfa;} uvria_CorUI3D;
#endif
