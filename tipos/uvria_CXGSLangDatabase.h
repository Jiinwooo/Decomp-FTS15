/* Tabelas de localização e estado de carregamento. */
#ifndef UVRIA_CXGSLANGDATABASE_H
#define UVRIA_CXGSLANGDATABASE_H
#include "uvria_CXGSFile.h"
typedef struct {
    uvria_CXGSFile *arquivo; void *texto; uvria_letra **unicode; void *indices,*dados;
    uint32_t tamanho,total; void *catalogo; int idioma; void *nomes; bool carregada;
    unsigned atual; bool troca_bytes; unsigned versao; void *extra_a,*extra_b,*extra_c;
} uvria_BaseIdiomas;
UVRIA_LAYOUT32(uvria_BaseIdiomas,idioma,0x20);
UVRIA_LAYOUT32(uvria_BaseIdiomas,versao,0x34);
#endif
