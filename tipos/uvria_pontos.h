/* Pontos, vetores e retângulos do motor. */
#ifndef UVRIA_PONTOS_H
#define UVRIA_PONTOS_H
#include "uvria_fts15_tipos.h"

typedef struct { int32_t x, y; } uvria_TPoint;
typedef struct { int32_t x, y, z; } uvria_TPoint3D;
typedef struct { float x, y; } uvria_CXGSVector32x2;
typedef struct { float x, y, z; } uvria_CXGSVector32;
typedef struct { float x, y, largura, altura; } uvria_TRect;
typedef struct { float m[4][4]; } uvria_CXGSMatrix32;
#endif
