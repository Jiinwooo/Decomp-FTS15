/* Entrada de arquivo em pacote e acesso à fila do arquivo hospedeiro. */
#ifndef UVRIA_CXGSFILE_PAK_H
#define UVRIA_CXGSFILE_PAK_H
#include "uvria_CXGSFile.h"
typedef struct { int64_t tamanho,instante; } uvria_AtributosPAK;
typedef struct { const void *vt; void *aviso; uvria_CXGSFile *hospedeiro; } uvria_SistemaPAK;
typedef struct {
    uvria_CXGSFile base; int erro; const void *entrada; uint32_t posicao;
    uvria_SistemaPAK *sistema; uint8_t folga[4]; uvria_AtributosPAK atributos;
} uvria_CXGSFile_PAK;
UVRIA_LAYOUT32(uvria_CXGSFile_PAK,entrada,8);
UVRIA_LAYOUT32(uvria_CXGSFile_PAK,atributos,24);
#endif
