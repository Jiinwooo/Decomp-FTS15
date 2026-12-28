/* Banco de imagens da interface: seis atlas residentes e três índices por nome. */
#ifndef UVRIA_CFEIMAGES_H
#define UVRIA_CFEIMAGES_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_Atlas_textura uvria_Atlas_textura;
typedef struct { uvria_Atlas_textura *atlas; int32_t id; uint32_t instante; } uvria_Entrada_atlas;
typedef struct { uvria_Entrada_atlas itens[6]; } uvria_Cache_atlas;
typedef struct { uint32_t *itens[3]; } uvria_Listas_atlas;
typedef struct { int32_t itens[3]; } uvria_Contagens_atlas;
typedef struct {
    bool carrega_escala; uint8_t desconhecido_1[3]; uvria_Cache_atlas *cache;
    uvria_Listas_atlas *listas; uvria_Contagens_atlas *contagens;
} uvria_CFEImages;
UVRIA_LAYOUT32(uvria_Entrada_atlas,id,4);
UVRIA_TAMANHO32(uvria_Entrada_atlas,12);
UVRIA_LAYOUT32(uvria_CFEImages,cache,4);
UVRIA_LAYOUT32(uvria_CFEImages,contagens,12);
UVRIA_TAMANHO32(uvria_CFEImages,0x10);
#endif
