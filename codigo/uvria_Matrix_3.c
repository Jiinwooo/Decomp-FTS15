/* Produto de matrizes: escolhe em execução a versão NEON ou a escalar. */
#include "uvria_pontos.h"
typedef void (*uvria_ProdutoMatriz)(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_MatrixMultiply32) extern uvria_ProdutoMatriz uvria_produtoMatriz;
UVRIA_JOGO(_MatrixMultiply32_4x3) extern uvria_ProdutoMatriz uvria_produtoMatrizAfim;

/* _Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_ @003b39f0 */
void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b)
{
    uvria_produtoMatriz(saida, a, b);
}
/* _Z24MatrixMultiply32_4x3NEONR12CXGSMatrix32RKS_S2_ @003b3e24
 * : defeito da original: usa o produto completo, não o afim que o nome promete. */
void uvria_MatrixMultiply32_4x3NEON(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b)
{
    uvria_produtoMatriz(saida, a, b);
}
/* _Z20MatrixMultiply32_4x3R12CXGSMatrix32RKS_S2_ @003b4078 */
void uvria_MatrixMultiply32_4x3(uvria_CXGSMatrix32 *saida, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b)
{
    uvria_produtoMatrizAfim(saida, a, b);
}
