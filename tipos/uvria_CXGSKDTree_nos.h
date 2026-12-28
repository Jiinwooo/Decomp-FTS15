/* Árvore de colisão pronta para a partida: nós seguidos e listas de triângulos que se sobrepõem para ocupar menos. */
#ifndef UVRIA_CXGSKDTREE_NOS_H
#define UVRIA_CXGSKDTREE_NOS_H
#include "uvria_fts15_tipos.h"
/* rotulo & 3 é o eixo do corte (0, 1, 2) ou 3 na folha; o resto é a distância até os filhos ou o total de triângulos.
 * valor é a lista da folha ou, no corte, os 32 bits do float do plano. */
typedef struct { uint32_t rotulo; intptr_t *valor; } uvria_NoPronto;
/* Onde cada triângulo já aparece nas listas gravadas. */
typedef struct uvria_LugarTri { intptr_t *onde; struct uvria_LugarTri *anterior; } uvria_LugarTri;
UVRIA_TAMANHO32(uvria_NoPronto,8);
UVRIA_TAMANHO32(uvria_LugarTri,8);
#endif
