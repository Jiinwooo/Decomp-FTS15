/* Escritor intermediário: pixels de 32 bits por linha, stride em bytes. */
#ifndef UVRIA_CXGSTEXTUREWRITERDROPMIP_H
#define UVRIA_CXGSTEXTUREWRITERDROPMIP_H
#include "uvria_CXGSTextureWriter.h"
typedef struct { uvria_EscritorTextura base; unsigned bytes_linha; unsigned reducao; uint32_t *pixels; } uvria_EscritorMip;
UVRIA_LAYOUT32(uvria_EscritorMip,pixels,0x10);
#endif
