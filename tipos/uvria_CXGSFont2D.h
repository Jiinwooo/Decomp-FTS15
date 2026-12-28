#ifndef UVRIA_FONTE2D_H
#define UVRIA_FONTE2D_H
#include "uvria_CXGSFontBase.h"
#include "uvria_CXGSTexture.h"
typedef struct {float metricas[10]; uint16_t pagina; uint8_t variante,reservado;} uvria_Glifo2D;
typedef struct {uvria_CXGSFontBase base; int paginas; uvria_CXGSTexture **texturas; uvria_Glifo2D *glifos;} uvria_Fonte2D;
typedef struct {const void *vt; uvria_Fonte2D *fonte; int caracteres,paginas; void *lotes,*vertices;} uvria_BufferFonte2D;
UVRIA_LAYOUT32(uvria_Fonte2D,glifos,0x34);
UVRIA_TAMANHO32(uvria_BufferFonte2D,24);
#endif
