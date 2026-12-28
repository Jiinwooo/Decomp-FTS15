/* Produto de vetor por matriz: escolhe em execução a versão NEON ou a escalar. */
#include "uvria_pontos.h"
typedef void (*uvria_TransformaVetor)(uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_VectorMatrixMultiply) extern uvria_TransformaVetor uvria_produtoVetor;
UVRIA_JOGO(_VectorMatrixMultiply_4x3) extern uvria_TransformaVetor uvria_produtoVetorAfim;

/* _Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32 @003b3da4 */
void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz)
{
    uvria_produtoVetor(saida, vetor, matriz);
}
/* _Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32 @003b414c */
void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz)
{
    uvria_produtoVetorAfim(saida, vetor, matriz);
}
/* _Z20VectorMatrixMultiplyR12CXGSVector32RKS_PK12CXGSMatrix32 @003b44b4 */
void uvria_VectorMatrixMultiply_ponteiro(uvria_CXGSVector32 *saida, const uvria_CXGSVector32 *vetor, const uvria_CXGSMatrix32 *matriz)
{
    uvria_produtoVetor(saida, vetor, matriz);
}
