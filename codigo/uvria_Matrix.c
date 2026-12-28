/* Produto de matrizes completas e produto afim de três colunas. */
#include "uvria_pontos.h"
static float limpa(float f){
    uint32_t x;__builtin_memcpy(&x,&f,4);
    if(!(x&0x7f800000u))x&=0x80000000u;else if((x&0x7fffffffu)>0x7f800000u)x=0x7fc00000u;
    __builtin_memcpy(&f,&x,4);return f;
}
static float produto(float a,float b){return limpa(limpa(a)*limpa(b));}
static float soma(float a,float b){return limpa(limpa(a)+limpa(b));}
static uvria_CXGSMatrix32 completa(const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b,bool inicia_zero)
{
    uvria_CXGSMatrix32 r;
    for(unsigned i=0;i<4;i++) for(unsigned j=0;j<4;j++){
        float s=produto(a->m[0][j],b->m[i][0]);if(inicia_zero) s=soma(0.0f,s);
        for(unsigned k=1;k<4;k++) s=soma(s,produto(a->m[k][j],b->m[i][k]));
        r.m[i][j]=s;
    }
    return r;
}


/* _Z20MatrixMultiply32NEONR12CXGSMatrix32RKS_S2_ @003b3b5c */
void uvria_MatrixMultiply32NEON(uvria_CXGSMatrix32 *destino,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b)
{
    *destino=completa(a,b,false);
}

/* _Z19MatrixMultiply32FLTR12CXGSMatrix32RKS_S2_ @003b3bb4 */
void uvria_MatrixMultiply32FLT(uvria_CXGSMatrix32 *destino,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b)
{
    *destino=completa(a,b,true);
}

/* _Z23MatrixMultiply32_4x3FLTR12CXGSMatrix32RKS_S2_ @003b3e44 */
void uvria_MatrixMultiply32_4x3FLT(uvria_CXGSMatrix32 *destino,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b)
{
    for(unsigned i=0;i<4;i++){
        float x=b->m[i][0],y=b->m[i][1];
        for(unsigned j=0;j<3;j++){
            float s=(x*a->m[0][j]+y*a->m[1][j])+a->m[2][j]*b->m[i][2];
            destino->m[i][j]=i==3?a->m[3][j]+s:s;
        }
        destino->m[i][3]=i==3?1.0f:0.0f;
    }
}
