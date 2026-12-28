#ifndef UVRIA_VERTICES_ANEL_H
#define UVRIA_VERTICES_ANEL_H
#include "uvria_CXGSVertexList.h"
typedef struct { uvria_CXGSVertexList base; uint8_t *ocupado; } uvria_AnelVertices;
UVRIA_LAYOUT32(uvria_AnelVertices,ocupado,100);
#endif
