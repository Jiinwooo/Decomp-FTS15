/* Casco de colisão: malha, esferas e dados transformados. */
#ifndef UVRIA_CXGSHULL_H
#define UVRIA_CXGSHULL_H
#include "uvria_pontos.h"

typedef struct { float x, y, z, w; } uvria_Quaternion_hull;
typedef struct { uvria_CXGSVector32 centro; float raio; uint32_t desconhecido_16; } uvria_Esfera_hull;
typedef struct { uint16_t a, b, c; } uvria_Face_hull;
typedef struct { uint16_t a, b; uint8_t desconhecido_04[8]; } uvria_Aresta_hull;
typedef struct { uint8_t desconhecido_00[72 + UVRIA_PONTEIROS(3)]; } uvria_Triangulo_hull;
typedef struct { uint8_t desconhecido_00[36 + UVRIA_PONTEIROS(1)]; } uvria_Hit_hull;

typedef struct {
    int32_t extremos[3][2];
    int32_t n_vertices, n_arestas, n_faces, n_esferas;
    uint32_t desconhecido_28;
    float raio_maximo;
    uvria_CXGSVector32 *vertices;
    uvria_Aresta_hull *arestas;
    uvria_Face_hull *faces;
    uvria_Esfera_hull *esferas;
    uintptr_t desconhecido_40;
    char nome[32];
    uvria_CXGSVector32 posicao, eixo_y, eixo_z, eixo_x;
    int32_t desconhecido_94[3];
    void *auxiliares[6];
    uint8_t desconhecido_b8[4];
    uint8_t malha_pronta, faces_prontas, esferas_prontas;
    uvria_CXGSVector32 minimo, maximo;
    uvria_CXGSVector32 *vertices_mundo;
    uvria_Triangulo_hull *triangulos;
    uvria_CXGSVector32 *centros_mundo;
} uvria_CXGSHull;
UVRIA_LAYOUT32(uvria_CXGSHull, n_esferas, 0x24);
UVRIA_LAYOUT32(uvria_CXGSHull, vertices, 0x30);
UVRIA_LAYOUT32(uvria_CXGSHull, esferas, 0x3c);
UVRIA_LAYOUT32(uvria_CXGSHull, nome, 0x44);
UVRIA_LAYOUT32(uvria_CXGSHull, posicao, 0x64);
UVRIA_LAYOUT32(uvria_CXGSHull, eixo_y, 0x70);
UVRIA_LAYOUT32(uvria_CXGSHull, eixo_z, 0x7c);
UVRIA_LAYOUT32(uvria_CXGSHull, eixo_x, 0x88);
UVRIA_LAYOUT32(uvria_CXGSHull, auxiliares, 0xa0);
UVRIA_LAYOUT32(uvria_CXGSHull, malha_pronta, 0xbc);
UVRIA_LAYOUT32(uvria_CXGSHull, minimo, 0xc0);
UVRIA_LAYOUT32(uvria_CXGSHull, maximo, 0xcc);
UVRIA_LAYOUT32(uvria_CXGSHull, triangulos, 0xdc);
UVRIA_LAYOUT32(uvria_CXGSHull, centros_mundo, 0xe0);
#endif
