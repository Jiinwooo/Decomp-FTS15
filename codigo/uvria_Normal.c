/* Despacho de transformações de vetores normais. */
#include "uvria_pontos.h"
typedef void (*uvria_MultiplicaNormal)(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_NormalMatrixMultiply) extern uvria_MultiplicaNormal uvria_produtoNormal;
/* As duas etapas de Newton da ARM usam a estimativa/reciprocal-step de ponto flutuante
 * NEON, não uma divisão comum. As multiplicações e somas do ARMv7 não são fundidas. */
#include <arm_neon.h>
static float32x4_t multiplica_linhas(float32x4_t total,uvria_CXGSVector32 v,const uvria_CXGSMatrix32 *m)
{
#pragma clang fp contract(off)
    total=vaddq_f32(total,vmulq_n_f32(vld1q_f32(m->m[0]),v.x));
    total=vaddq_f32(total,vmulq_n_f32(vld1q_f32(m->m[1]),v.y));
    return vaddq_f32(total,vmulq_n_f32(vld1q_f32(m->m[2]),v.z));
}
/* A instrução recíproca do ARMv7 arredonda o produto antes da subtração; no ARM64 a operação nativa combina os dois. */
static inline float32x2_t passo_armv7(float32x2_t a,float32x2_t b)
{
#if defined(__aarch64__)
    float32x2_t produto=vmul_f32(a,b);
    float32x2_t aprox=vsub_f32(vdup_n_f32(2.0f),produto);
    uint32x2_t aa=vand_u32(vreinterpret_u32_f32(a),vdup_n_u32(0x7fffffffu));
    uint32x2_t bb=vand_u32(vreinterpret_u32_f32(b),vdup_n_u32(0x7fffffffu));
    uint32x2_t especial=vorr_u32(vand_u32(vceq_u32(aa,vdup_n_u32(0)),vceq_u32(bb,vdup_n_u32(0x7f800000u))),vand_u32(vceq_u32(bb,vdup_n_u32(0)),vceq_u32(aa,vdup_n_u32(0x7f800000u))));
    return vbsl_f32(especial,vdup_n_f32(2.0f),aprox);
#else
    return vrecps_f32(a,b);
#endif
}
static uvria_CXGSVector32 normaliza_peso(uvria_CXGSVector32 entrada,const uvria_CXGSMatrix32 *m,float peso_base)
{
    float32x4_t base=vsetq_lane_f32(peso_base,vdupq_n_f32(0.0f),3);
    float32x4_t r=multiplica_linhas(base,entrada,m);
    float32x2_t w=vget_high_f32(r),f=vrecpe_f32(w);
    f=vmul_f32(f,passo_armv7(f,w));f=vmul_f32(f,passo_armv7(f,w));
    r=vmulq_n_f32(r,vget_lane_f32(f,1));
    return (uvria_CXGSVector32){vgetq_lane_f32(r,0),vgetq_lane_f32(r,1),vgetq_lane_f32(r,2)};
}
/* _Z24NormalMatrixMultiplyNEONR12CXGSVector32RKS_RK12CXGSMatrix32 @003b3dc4 */
void uvria_NormalMatrixMultiplyNEON(uvria_CXGSVector32 *destino,const uvria_CXGSVector32 *entrada,const uvria_CXGSMatrix32 *matriz)
{
    *destino=normaliza_peso(*entrada,matriz,matriz->m[3][3]);
}
/* _Z34NormalVectorMatrixMultiply_4x3NEONR12CXGSVector32RKS_S0_S2_RK12CXGSMatrix32 @003b416c */
void uvria_NormalVectorMatrixMultiply_4x3NEON(uvria_CXGSVector32 *a,const uvria_CXGSVector32 *p,uvria_CXGSVector32 *b,const uvria_CXGSVector32 *q,const uvria_CXGSMatrix32 *m)
{
    uvria_CXGSMatrix32 matriz=*m;
    float32x4_t r=multiplica_linhas(vld1q_f32(matriz.m[3]),*p,&matriz);
    *a=(uvria_CXGSVector32){vgetq_lane_f32(r,0),vgetq_lane_f32(r,1),vgetq_lane_f32(r,2)};
    /* A segunda operação semeia W com q->x (vld1 usa r3, não r5). */
    *b=normaliza_peso(*q,&matriz,q->x);
}
/* _Z20NormalMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32 @003b3e04 */
void uvria_NormalMatrixMultiply(uvria_CXGSVector32 *destino,const uvria_CXGSVector32 *normal,const uvria_CXGSMatrix32 *matriz)
{
    uvria_produtoNormal(destino,normal,matriz);
}
