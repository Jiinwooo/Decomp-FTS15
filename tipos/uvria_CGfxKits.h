/* Texturas auxiliares do kit de um time. */
#ifndef UVRIA_CGFXKITS_H
#define UVRIA_CGFXKITS_H
#include "uvria_CXGSTexture.h"
typedef struct { void *equipe; int32_t tamanho, perfis; uvria_CXGSTexture *texturas[4]; } uvria_TexturasUniforme;
UVRIA_LAYOUT32(uvria_TexturasUniforme,texturas,0x0c);
#endif
