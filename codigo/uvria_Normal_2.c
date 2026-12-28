/* Transformação da normal e do ponto pela matriz homogênea. */
#include "uvria_pontos.h"

static uvria_CXGSVector32 normal_matriz_2(uvria_CXGSVector32 v,const uvria_CXGSMatrix32 *m)
{
    float w=1.0f/(m->m[3][3]+(v.x*m->m[0][3]+v.y*m->m[1][3]+v.z*m->m[2][3]));
    uvria_CXGSVector32 r;
    r.x=(v.x*m->m[0][0]+v.y*m->m[1][0]+v.z*m->m[2][0])*w;
    r.y=(v.x*m->m[0][1]+v.y*m->m[1][1]+v.z*m->m[2][1])*w;
    r.z=(v.x*m->m[0][2]+v.y*m->m[1][2]+v.z*m->m[2][2])*w;
    return r;
}

/* _Z23NormalMatrixMultiplyFLTR12CXGSVector32RKS_RK12CXGSMatrix32 @003b43fc */
void uvria_NormalMatrixMultiplyFLT(uvria_CXGSVector32 *destino,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *matriz)
{
    *destino=normal_matriz_2(*origem,matriz);
}

/* _Z33NormalVectorMatrixMultiply_4x3FLTR12CXGSVector32RKS_S0_S2_RK12CXGSMatrix32 @003b41cc */
void uvria_NormalVectorMatrixMultiply_4x3FLT(uvria_CXGSVector32 *ponto,const uvria_CXGSVector32 *origem,uvria_CXGSVector32 *normal,const uvria_CXGSVector32 *normal_origem,const uvria_CXGSMatrix32 *matriz)
{
    uvria_CXGSVector32 v=*origem,r;
    r.x=matriz->m[3][0]+(v.x*matriz->m[0][0]+v.y*matriz->m[1][0]+v.z*matriz->m[2][0]);
    r.y=matriz->m[3][1]+(v.x*matriz->m[0][1]+v.y*matriz->m[1][1]+v.z*matriz->m[2][1]);
    r.z=matriz->m[3][2]+(v.x*matriz->m[0][2]+v.y*matriz->m[1][2]+v.z*matriz->m[2][2]);
    *ponto=r;
    *normal=normal_matriz_2(*normal_origem,matriz);
}
