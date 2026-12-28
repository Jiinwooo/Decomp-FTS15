/* Nós da árvore espacial de colisão e os vetores que pertencem à árvore. */
#ifndef UVRIA_CXGSKDTREE_H
#define UVRIA_CXGSKDTREE_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_NoKD uvria_NoKD;
struct uvria_NoKD { int32_t *triangulos; uint32_t itens,tipo; float plano; uvria_NoKD *esquerda,*direita; };
typedef struct { uint8_t desconhecido_00[0x48 + UVRIA_PONTEIROS(3)]; } uvria_TrianguloKD;
typedef struct { uint8_t desconhecido_00[24]; void *nos,*indices; uvria_TrianguloKD *triangulos; void *vertices; } uvria_ArvoreKD;
UVRIA_LAYOUT32(uvria_NoKD,esquerda,16);
UVRIA_LAYOUT32(uvria_ArvoreKD,vertices,0x24);
#endif
