/* Diretório e índice de entradas do pacote. */
#ifndef UVRIA_CXGSFILEITERATOR_PAK_H
#define UVRIA_CXGSFILEITERATOR_PAK_H
#include "uvria_CXGSFile.h"
typedef struct { const char *nome; uint32_t tamanho,desconhecido_08,marcas,instante,comprimido; } uvria_EntradaPAK;
typedef struct uvria_DiretorioPAK uvria_DiretorioPAK;
struct uvria_DiretorioPAK { const char *nome; int arquivos,pastas; uvria_EntradaPAK *entradas; uvria_DiretorioPAK *diretorios; };
typedef struct { const void *vt; void *sistema; uvria_DiretorioPAK *diretorio; int indice; } uvria_CXGSFileIterator_PAK;
UVRIA_TAMANHO32(uvria_EntradaPAK,24);
UVRIA_TAMANHO32(uvria_DiretorioPAK,20);
#endif
