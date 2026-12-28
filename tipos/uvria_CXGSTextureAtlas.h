#ifndef UVRIA_ATLAS_TEXTURA_H
#define UVRIA_ATLAS_TEXTURA_H
#include "uvria_CXGSTexture.h"
typedef struct { char nome[32]; uint16_t total; uvria_CXGSTexture **texturas; uint16_t total_regioes; void *regioes; } uvria_Atlas;
UVRIA_LAYOUT32(uvria_Atlas,texturas,36);
UVRIA_LAYOUT32(uvria_Atlas,regioes,44);
#endif
