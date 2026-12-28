#ifndef UVRIA_MATERIAL_H
#define UVRIA_MATERIAL_H
#include "uvria_fts15_tipos.h"
typedef struct { char nome[64 + UVRIA_PONTEIROS(1)]; uint32_t chave,opcoes; uint8_t parametros[272],camadas[52]; bool cor,normal; uint8_t reserva[2]; unsigned formato; uint8_t marcas[3],reserva197; uintptr_t tecnica; uint8_t ativo,reserva19d; uint16_t unidades[4],reserva1a6; int indice[2]; void *auxiliar,*usuario; } uvria_Material;
UVRIA_LAYOUT32(uvria_Material,formato,0x190);
UVRIA_LAYOUT32(uvria_Material,unidades,0x19e);
UVRIA_TAMANHO32(uvria_Material,0x1b8);
#endif
