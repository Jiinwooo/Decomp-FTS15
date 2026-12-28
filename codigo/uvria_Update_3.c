/* Atualiza os registros de transformação usados pelos shaders. */
#include "uvria_pontos.h"
typedef float uvria_ConstanteMatriz_3[4];
typedef void (*uvria_ProdutoMatriz_3)(uvria_CXGSMatrix32 *saida,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(dado_00932200) extern uint32_t uvria_matrizesAlteradas;
UVRIA_JOGO(dado_00932204) extern uvria_CXGSMatrix32 uvria_matrizMundo;
UVRIA_JOGO(dado_00932244) extern uvria_CXGSMatrix32 uvria_matrizVista;
UVRIA_JOGO(dado_00932284) extern uvria_CXGSMatrix32 uvria_matrizProjecao;
UVRIA_JOGO(_MatrixMultiply32) extern uvria_ProdutoMatriz_3 uvria_produtoMatriz;
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *m);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int n,const uvria_ConstanteMatriz_3 *valores,unsigned qtd);
static uvria_CXGSMatrix32 uvria_transposta_3(uvria_CXGSMatrix32 m){
    uvria_CXGSMatrix32 t;
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)t.m[i][j]=m.m[j][i];return t;
}
/* _Z26UpdateMatrixConstRegistersv @003b36fc
*/
void uvria_UpdateMatrixConstRegisters(void){
    if(!uvria_matrizesAlteradas)return;
    uvria_CXGSMatrix32 m;
    if(uvria_matrizesAlteradas&1){
        uvria_ConstanteMatriz_3 v={uvria_matrizVista.m[0][2],uvria_matrizVista.m[1][2],uvria_matrizVista.m[2][2],0.f};
        uvria_XGSSetShaderConstant(33,&v,1);
    }
    if(uvria_matrizesAlteradas&2)uvria_XGSSetShaderConstant(0,uvria_matrizMundo.m,4);
    if(uvria_matrizesAlteradas&3){uvria_produtoMatriz(&m,&uvria_matrizVista,&uvria_matrizMundo);uvria_XGSSetShaderConstant(1,m.m,4);}
    if(uvria_matrizesAlteradas&7){
        if(!(uvria_matrizesAlteradas&3))uvria_produtoMatriz(&m,&uvria_matrizVista,&uvria_matrizMundo);
        uvria_produtoMatriz(&m,&uvria_matrizProjecao,&m);uvria_XGSSetShaderConstant(2,m.m,4);
    }
    if(uvria_matrizesAlteradas&2){
        m=uvria_transposta_3(uvria_MakeMatrix32Inverse(&uvria_matrizMundo));uvria_XGSSetShaderConstant(3,m.m,4);
    }
    if(uvria_matrizesAlteradas&1){
        m=uvria_MakeMatrix32Inverse(&uvria_matrizVista);uvria_XGSSetShaderConstant(4,m.m,4);
    }
    uvria_matrizesAlteradas=0;
}
