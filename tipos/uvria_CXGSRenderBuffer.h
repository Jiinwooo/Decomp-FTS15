#ifndef UVRIA_RENDERBUFFER_H
#define UVRIA_RENDERBUFFER_H
#include "uvria_CXGSTexture.h"
typedef struct { int largura,altura,formato; uint32_t desconhecido_0c,id; bool profundidade; uvria_CXGSTexture *textura; } uvria_BufferRender;
UVRIA_LAYOUT32(uvria_BufferRender,textura,24);
#endif
