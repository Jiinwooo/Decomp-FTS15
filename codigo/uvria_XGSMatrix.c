/* Matérias-primas do estado de transformação e escolha das versões escalares. */
#include "uvria_pontos.h"
UVRIA_JOGO(dado_00932200) extern uint32_t uvria_matrizesAlteradas;
UVRIA_JOGO(dado_00932204) extern uvria_CXGSMatrix32 uvria_matrizMundo;
UVRIA_JOGO(dado_00932244) extern uvria_CXGSMatrix32 uvria_matrizVista;
UVRIA_JOGO(dado_00932284) extern uvria_CXGSMatrix32 uvria_matrizProjecao;
typedef void (*uvria_ProdutoMatriz)(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
typedef void (*uvria_TransformaVetor)(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
typedef void (*uvria_TransformaPar)(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_MatrixMultiply32) extern uvria_ProdutoMatriz uvria_produtoMatriz;
UVRIA_JOGO(_VectorMatrixMultiply) extern uvria_TransformaVetor uvria_produtoVetor;
UVRIA_JOGO(_NormalMatrixMultiply) extern uvria_TransformaVetor uvria_produtoNormal;
UVRIA_JOGO(_MatrixMultiply32_4x3) extern uvria_ProdutoMatriz uvria_produtoMatrizAfim;
UVRIA_JOGO(_VectorMatrixMultiply_4x3) extern uvria_TransformaVetor uvria_produtoVetorAfim;
UVRIA_JOGO(_NormalVectorMatrixMultiply_4x3) extern uvria_TransformaPar uvria_produtoNormalVetorAfim;
UVRIA_JOGO(_Z19MatrixMultiply32FLTR12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32FLT(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23MatrixMultiply32_4x3FLTR12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32_4x3FLT(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23VectorMatrixMultiplyFLTR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiplyFLT(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23NormalMatrixMultiplyFLTR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_NormalMatrixMultiplyFLT(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z27VectorMatrixMultiply_4x3FLTR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3FLT(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z33NormalVectorMatrixMultiply_4x3FLTR12CXGSVector32RKS_S0_S2_RK12CXGSMatrix32) extern void uvria_NormalVectorMatrixMultiply_4x3FLT(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);

/* _Z19XGSMatrix_GetColumnRK12CXGSMatrix32i @003b36e0
*/
uvria_CXGSVector32 uvria_XGSMatrix_GetColumn(const uvria_CXGSMatrix32 *m,int coluna)
{
    uvria_CXGSVector32 v={m->m[0][coluna],m->m[1][coluna],m->m[2][coluna]};return v;
}

/* _Z23XGSMatrix_SetViewMatrixRK12CXGSMatrix32 @003b3a30 */
void uvria_XGSMatrix_SetViewMatrix(const uvria_CXGSMatrix32 *m)
{
    uvria_matrizVista=*m;uvria_matrizesAlteradas|=1u;
}

/* _Z29XGSMatrix_SetProjectionMatrixRK12CXGSMatrix32 @003b3a94 */
void uvria_XGSMatrix_SetProjectionMatrix(const uvria_CXGSMatrix32 *m)
{
    uvria_matrizProjecao=*m;uvria_matrizesAlteradas|=4u;
}

/* _Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32 @003b3af8 */
void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *m)
{
    uvria_matrizMundo=*m;uvria_matrizesAlteradas|=2u;
}

/* _Z16XGSMatrix_NoNEONv @003b4340 */
void uvria_XGSMatrix_NoNEON(void)
{
    uvria_produtoMatriz=uvria_MatrixMultiply32FLT;
    uvria_produtoVetor=uvria_VectorMatrixMultiplyFLT;
    uvria_produtoNormal=uvria_NormalMatrixMultiplyFLT;
    uvria_produtoMatrizAfim=uvria_MatrixMultiply32_4x3FLT;
    uvria_produtoVetorAfim=uvria_VectorMatrixMultiply_4x3FLT;
    uvria_produtoNormalVetorAfim=uvria_NormalVectorMatrixMultiply_4x3FLT;
}
