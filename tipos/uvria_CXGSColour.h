/* Três componentes de cor usados pelas conversões RGB/HSL. */
#ifndef UVRIA_CXGS_COLOUR_H
#define UVRIA_CXGS_COLOUR_H
#include "uvria_fts15_tipos.h"
typedef struct { float vermelho,verde,azul; } uvria_CXGSColour;
typedef struct { float matiz,saturacao,luminosidade; } uvria_CXGSColourHsl;
UVRIA_LAYOUT_FIXO(uvria_CXGSColour,azul,8);
UVRIA_LAYOUT_FIXO(uvria_CXGSColourHsl,luminosidade,8);
#endif
