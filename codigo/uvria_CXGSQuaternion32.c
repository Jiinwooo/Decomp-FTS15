/* Converte a matriz de rotação em quatérnio usando o maior elemento diagonal. */
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
typedef struct { float eixo[3],w; } uvria_CXGSQuaternion32;
UVRIA_LAYOUT_FIXO(uvria_CXGSQuaternion32,w,12);
/* _ZN16CXGSQuaternion32C2ERK12CXGSMatrix32 @00391cec
 * Os três comandos após a raiz do traço positivo exigiriam raiz NaN para argumento maior que 1. */
uvria_CXGSQuaternion32 *uvria_CXGSQuaternion32_cria(uvria_CXGSQuaternion32 *este,const uvria_CXGSMatrix32 *matriz)
{
    const float (*m)[4]=matriz->m;
    float traco=(m[0][0]+m[1][1])+m[2][2];
    if(traco>0.0f){
        float raiz=sqrtf(traco+1.0f),fator=0.5f/raiz;
        este->w=raiz*0.5f;
        este->eixo[0]=fator*(m[2][1]-m[1][2]);
        este->eixo[1]=fator*(m[0][2]-m[2][0]);
        este->eixo[2]=fator*(m[1][0]-m[0][1]);
    }else{
        int i=m[1][1]>m[0][0]?1:0;
        if(m[2][2]>m[i][i])i=2;
        int j=(i+1)%3,k=(j+1)%3;
        float raiz=sqrtf((m[i][i]-(m[j][j]+m[k][k]))+1.0f),fator=0.5f/raiz;
        este->eixo[i]=raiz*0.5f;
        este->w=fator*(m[k][j]-m[j][k]);
        este->eixo[j]=fator*(m[j][i]+m[i][j]);
        este->eixo[k]=fator*(m[k][i]+m[i][k]);
    }
    return este;
}
