/* Transformação de vetores e variantes escalares da aritmética NEON usada pelo jogo. */
#include "uvria_pontos.h"

UVRIA_JOGO(dado_00843b10) extern uvria_CXGSMatrix32 uvria_matrizTemporariaVetor;
UVRIA_JOGO(_Z24VectorMatrixMultiply_4x3R12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_4x3(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
static uint32_t bits(float x){uint32_t v;__builtin_memcpy(&v,&x,4);return v;}
static float real(uint32_t v){float x;__builtin_memcpy(&x,&v,4);return x;}
static float neon(float x){
    uint32_t v=bits(x),e=v&0x7f800000u;
    if(!e)return real(v&0x80000000u);
    if(e==0x7f800000u && (v&0x7fffffu)) return real(0x7fc00000u);
    return x;
}
static float produto(float a,float b){return neon(neon(a)*neon(b));}
static float soma(float a,float b){return neon(neon(a)+neon(b));}
static float efeito_coluna(uvria_CXGSVector32 v,const uvria_CXGSMatrix32 *m,unsigned j){
    float s=soma(m->m[3][j],produto(v.x,m->m[0][j]));
    s=soma(s,produto(v.y,m->m[1][j]));return soma(s,produto(v.z,m->m[2][j]));
}
static float inverso_estimado(float a){
    uint32_t u=bits(neon(a)),s=u&0x80000000u,e=(u>>23)&255u,frac=u&0x7fffffu;
    if(e==255u)return frac?real(0x7fc00000u):real(s);
    if(e==0)return real(s|0x7f800000u);
    if(e>=253u)return real(s);
    unsigned indice=256u+(frac>>15),divisor=2u*indice+1u;
    unsigned arredondado=(262144u+divisor/2u)/divisor;
    float r=real(s|((253u-e)<<23)|((arredondado-256u)<<15));
    for(int i=0;i<2;i++)r=produto(r,soma(2.0f,-produto(r,a)));
    return r;
}
static float proj(uvria_CXGSVector32 v,const uvria_CXGSMatrix32 *m,unsigned j){return m->m[3][j]+((v.x*m->m[0][j]+v.y*m->m[1][j])+v.z*m->m[2][j]);}
static float afim(uvria_CXGSVector32 v,const uvria_CXGSMatrix32 *m,unsigned j){return ((v.x*m->m[0][j]+v.y*m->m[1][j])+v.z*m->m[2][j])+m->m[3][j];}

/* _Z43VectorMatrixMultiply_4x3ScaleAccumulateNeonP12CXGSVector32RKS_PKfRK12CXGSMatrix32 @00379bc0 */
void uvria_VectorMatrixMultiply_4x3ScaleAccumulateNeon(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const float *fator,const uvria_CXGSMatrix32 *m)
{
    uvria_matrizTemporariaVetor=*m;
    uvria_CXGSVector32 v=*origem,a=*saida;float f=*fator;
    *saida=(uvria_CXGSVector32){soma(a.x,produto(efeito_coluna(v,m,0),f)),soma(a.y,produto(efeito_coluna(v,m,1),f)),soma(a.z,produto(efeito_coluna(v,m,2),f))};
}

/* _Z39VectorMatrixMultiply_4x3ScaleAccumulateP12CXGSVector32RKS_PKfRK12CXGSMatrix32 @0037a09c */
void uvria_VectorMatrixMultiply_4x3ScaleAccumulate(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const float *fator,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSVector32 v;uvria_VectorMatrixMultiply_4x3(&v,origem,m);float f=*fator;
    saida->x+=f*v.x;saida->y+=f*v.y;saida->z+=f*v.z;
}

/* _Z24VectorMatrixMultiplyNEONR12CXGSVector32RKS_RK12CXGSMatrix32 @003b3c9c */
void uvria_VectorMatrixMultiplyNEON(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSVector32 v=*origem;float r=inverso_estimado(efeito_coluna(v,m,3));
    *saida=(uvria_CXGSVector32){produto(efeito_coluna(v,m,0),r),produto(efeito_coluna(v,m,1),r),produto(efeito_coluna(v,m,2),r)};
}


/* _Z28VectorMatrixMultiply_4x3NEONR12CXGSVector32RKS_RK12CXGSMatrix32 @003b4098 */
void uvria_VectorMatrixMultiply_4x3NEON(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSVector32 v=*origem;*saida=(uvria_CXGSVector32){efeito_coluna(v,m,0),efeito_coluna(v,m,1),efeito_coluna(v,m,2)};
}

/* _Z27VectorMatrixMultiply_4x3FLTR12CXGSVector32RKS_RK12CXGSMatrix32 @003b40b8 */
void uvria_VectorMatrixMultiply_4x3FLT(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSVector32 v=*origem;*saida=(uvria_CXGSVector32){afim(v,m,0),afim(v,m,1),afim(v,m,2)};
}

/* _Z23VectorMatrixMultiplyFLTR12CXGSVector32RKS_RK12CXGSMatrix32 @003b3cd4 */
void uvria_VectorMatrixMultiplyFLT(uvria_CXGSVector32 *saida,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSVector32 v=*origem;float r=1.0f/proj(v,m,3);
    *saida=(uvria_CXGSVector32){proj(v,m,0)*r,proj(v,m,1)*r,proj(v,m,2)*r};
}
