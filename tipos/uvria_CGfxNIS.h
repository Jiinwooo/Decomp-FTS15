/* Acessórios de cena e as duas marcas por acessório. */
#ifndef UVRIA_CGFXNIS_H
#define UVRIA_CGFXNIS_H
#include "uvria_CGfxSubBoard.h"
typedef struct { uvria_GfxPropPlacar base; int variante; } uvria_TrofeuCena;
typedef struct { bool item[2]; } uvria_MarcasCena;
typedef struct { uvria_GfxPropPlacar *item[2]; } uvria_AcessoriosCena;
UVRIA_TAMANHO32(uvria_TrofeuCena,0x50);
UVRIA_TAMANHO32(uvria_CGfxSubBoard,0x4c);
#endif
