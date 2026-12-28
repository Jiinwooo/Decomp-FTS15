#ifndef UVRIA_MEM_H
#define UVRIA_MEM_H
#include "uvria_CXGSMemPool_Resizing.h"
typedef struct {uint32_t capacidade; char nome[16]; uint8_t marcas[8];} uvria_HeapCfg;
UVRIA_TAMANHO_FIXO(uvria_HeapCfg,28);
#endif
