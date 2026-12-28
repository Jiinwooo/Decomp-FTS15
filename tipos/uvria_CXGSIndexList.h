/* Buffer de índices: capacidade e cursor são distintos da contagem da plataforma. */
#ifndef UVRIA_CXGS_INDEX_LIST_H
#define UVRIA_CXGS_INDEX_LIST_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint8_t estado, desconhecido_01[3];
    uint32_t buffer_plataforma, capacidade, usados, passo;
    int modo; uint8_t *dados, *cursor;
    bool proprio;
} uvria_CXGSIndexList;
UVRIA_LAYOUT32(uvria_CXGSIndexList,passo,0x10);
UVRIA_LAYOUT32(uvria_CXGSIndexList,proprio,0x20);
#endif
