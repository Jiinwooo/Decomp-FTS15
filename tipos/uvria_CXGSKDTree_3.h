/* Árvore de colisão: a versão de trabalho, usada enquanto ela é montada, e a versão compacta, usada nas buscas. */
#ifndef UVRIA_CXGSKDTREE_3_H
#define UVRIA_CXGSKDTREE_3_H
#include "uvria_CXGSHull_3.h"

typedef struct { uvria_CXGSVector32 posicao; uint32_t desconhecido_0c; } uvria_VerticeKD_3;
typedef struct { int32_t vertice[3]; uint16_t material, desconhecido_0e; } uvria_FaceKD_3;

/* Montagem: cada nó tem a lista de triângulos dele e, se for dividido, o eixo, o plano e os dois lados. */
enum { UVRIA_KD_FOLHA = 0x8000 };
typedef struct uvria_NoKD_3 uvria_NoKD_3;
struct uvria_NoKD_3 {
    uint32_t *lista;
    int32_t quantos;
    uint32_t eixo;
    float plano;
    uvria_NoKD_3 *esquerda, *direita;
};
typedef struct { uvria_CXGSVector32 minimo, tamanho; } uvria_CaixaKD_3;
typedef struct { float posicao; uint8_t comeca, reserva[3]; uint32_t triangulo; } uvria_EventoKD_3;
UVRIA_TAMANHO_FIXO(uvria_EventoKD_3, 12);

/* Busca: nó de 8 bytes (12 em 64 bits, por causa do ponteiro da folha). "dados" traz o eixo nos 2 bits de baixo e, no resto, a distância até o filho da esquerda.
 * Com 3 nos bits de baixo é folha, e o resto é a quantidade de triângulos. */
typedef struct {
    uint32_t dados;
    float plano;
#if UINTPTR_MAX != UINT32_MAX
    uint8_t reserva[4];
#endif
} uvria_DivisaoKD_3;
typedef struct { uint32_t dados; const uvria_TrianguloCasco_3 *const *lista; } uvria_FolhaKD_3;
/* Na memória é uma fila só, com os dois tipos misturados. Esta divisão serve para a prova preencher cada tipo. */
typedef struct { uvria_DivisaoKD_3 raiz, esquerda, direita; uvria_FolhaKD_3 folhas[4]; } uvria_NosKD_3;
typedef struct { void *triangulo; } uvria_VagaKD_3;
typedef struct {
    uvria_CXGSVector32 minimo, maximo;
    const uvria_NosKD_3 *nos;
    uvria_VagaKD_3 *indices;
    uvria_TrianguloCasco_3 *triangulos;
    uvria_VerticeKD_3 *vertices;
    int32_t total_vertices, total_triangulos, total_indices, total_nos;
} uvria_CXGSKDTree_3;
UVRIA_TAMANHO32(uvria_NoKD_3, 0x18);
UVRIA_TAMANHO32(uvria_DivisaoKD_3, 8);
UVRIA_TAMANHO32(uvria_FolhaKD_3, 8);
UVRIA_LAYOUT32(uvria_CXGSKDTree_3, nos, 0x18);
UVRIA_LAYOUT32(uvria_CXGSKDTree_3, total_indices, 0x30);
_Static_assert(sizeof(uvria_DivisaoKD_3) == sizeof(uvria_FolhaKD_3), "os dois tipos de no precisam ter o mesmo tamanho");
#endif
