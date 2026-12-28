#ifndef UVRIA_POOL_REDIMENSIONAVEL_H
#define UVRIA_POOL_REDIMENSIONAVEL_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CelulaPool {struct uvria_CelulaPool *seguinte;} uvria_CelulaPool;
typedef struct uvria_PaginaPool {struct uvria_PaginaPool *seguinte; uint8_t *memoria; uvria_CelulaPool *livre; uint32_t capacidade,passo,usados; bool propria;} uvria_PaginaPool;
typedef struct {uvria_PaginaPool *primeira; unsigned configuracao[3];} uvria_PoolRedimensionavel;
UVRIA_LAYOUT32(uvria_PaginaPool,propria,24);
#endif
