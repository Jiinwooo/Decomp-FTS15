#ifndef UVRIA_GFXRENDER_H
#define UVRIA_GFXRENDER_H
#include "uvria_CGfxPostProcess.h"
typedef struct { float x,y,largura,altura; } uvria_RetanguloRender;
typedef struct { uint8_t desconhecido_00[8]; float largura,altura; uint8_t desconhecido_10[16],sombras; } uvria_EspecificacaoRender;
typedef struct { float largura,altura; uint8_t profundidade,foco; float ganho,limiar; uint8_t nevoa; float inicio,fim,densidade; uint8_t final; } uvria_ConfigPos;
UVRIA_LAYOUT_FIXO(uvria_EspecificacaoRender,sombras,0x20);
UVRIA_LAYOUT_FIXO(uvria_ConfigPos,final,0x24);
UVRIA_TAMANHO32(uvria_CGfxPostProcess,0x134);
#endif
