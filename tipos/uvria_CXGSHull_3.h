/* Casco de colisão com todos os campos nomeados, para as funções que montam e testam o casco. */
#ifndef UVRIA_CXGSHULL_3_H
#define UVRIA_CXGSHULL_3_H
#include "uvria_pontos.h"

typedef struct {
    uvria_CXGSVector32 normal;
    uint8_t eixo, reservado;
    uint16_t material;
    float coeficientes[10];
    const uvria_CXGSVector32 *vertices[3];
    uint32_t id;
} uvria_TrianguloCasco_3;
typedef struct { uvria_CXGSVector32 ponto; float distancia, inverso; } uvria_VerticeCasco_3;
typedef struct { uint16_t a, b; float comprimento, inverso; } uvria_ArestaCasco_3;
typedef struct { uint16_t v[3]; } uvria_FaceCasco_3;
typedef struct { uvria_CXGSVector32 centro; float raio, raio2; } uvria_EsferaCasco_3;
/* Quatro coordenadas do mesmo eixo, lado a lado, para as contas de quatro em quatro. */
typedef struct { float v[4]; } uvria_Quatro_3;
typedef struct { uvria_Quatro_3 x, y, z; } uvria_QuatroPontos_3;
typedef struct {
    uvria_CXGSVector32 ponto, normal;
    float profundidade;
    const uvria_TrianguloCasco_3 *triangulo;
    uint16_t material;
    uint8_t reservado[2];
} uvria_Contato_3;
typedef struct {
    int32_t menor, maior;
} uvria_ExtremosCasco_3;
typedef struct {
    uvria_ExtremosCasco_3 extremos[3];
    int32_t n_vertices, n_arestas, n_faces, n_esferas;
    float raio, raio_maximo;
    uvria_VerticeCasco_3 *vertices;
    uvria_ArestaCasco_3 *arestas;
    uvria_FaceCasco_3 *faces;
    uvria_EsferaCasco_3 *esferas;
    void *modelo;
    char nome[32];
    uvria_CXGSVector32 posicao, eixo_y, eixo_z, eixo_x, tamanho;
    uvria_Quatro_3 *local_x, *local_y, *local_z, *mundo_x, *mundo_y, *mundo_z;
    int32_t n_quartetos;
    uint8_t malha_pronta, faces_prontas, esferas_prontas, reservado_bf;
    uvria_CXGSVector32 minimo, maximo;
    uvria_CXGSVector32 *vertices_mundo;
    uvria_TrianguloCasco_3 *triangulos;
    uvria_CXGSVector32 *centros_mundo;
    uvria_CXGSVector32 alcance, minimo_local, maximo_local;
} uvria_CXGSHull_3;
UVRIA_LAYOUT32(uvria_CXGSHull_3, raio, 0x28);
UVRIA_LAYOUT32(uvria_CXGSHull_3, nome, 0x44);
UVRIA_LAYOUT32(uvria_CXGSHull_3, tamanho, 0x94);
UVRIA_LAYOUT32(uvria_CXGSHull_3, n_quartetos, 0xb8);
UVRIA_LAYOUT32(uvria_CXGSHull_3, minimo, 0xc0);
UVRIA_LAYOUT32(uvria_CXGSHull_3, vertices_mundo, 0xd8);
UVRIA_LAYOUT32(uvria_CXGSHull_3, alcance, 0xe4);
UVRIA_TAMANHO32(uvria_CXGSHull_3, 0x108);
UVRIA_TAMANHO_FIXO(uvria_VerticeCasco_3, 20);
UVRIA_TAMANHO_FIXO(uvria_ArestaCasco_3, 12);
UVRIA_TAMANHO_FIXO(uvria_FaceCasco_3, 6);
UVRIA_TAMANHO32(uvria_Contato_3, 36);
UVRIA_LAYOUT32(uvria_TrianguloCasco_3, vertices, 0x38);
UVRIA_TAMANHO32(uvria_TrianguloCasco_3, 72);
#endif
