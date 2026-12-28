#ifndef UVRIA_ALVO_TEXTURA_H
#define UVRIA_ALVO_TEXTURA_H
#include "uvria_CXGSRenderBuffer.h"
typedef struct {uvria_BufferRender *cor,*profundidade; uint8_t desconhecido_08[24]; uvria_CXGSTexture *textura; uint8_t desconhecido_24[8 + UVRIA_PONTEIROS(1)];} uvria_AlvoTextura;
UVRIA_LAYOUT32(uvria_AlvoTextura,textura,32);
UVRIA_TAMANHO32(uvria_AlvoTextura,44);
#endif
