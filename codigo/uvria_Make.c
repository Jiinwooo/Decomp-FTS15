/* Matrizes 4 por 4 para transformações e projeção da cena. */
#include "uvria_pontos.h"
static uvria_CXGSMatrix32 diagonal(float x,float y,float z)
{
    uvria_CXGSMatrix32 m={0};
    m.m[0][0]=x; m.m[1][1]=y; m.m[2][2]=z; m.m[3][3]=1.0f;
    return m;
}
static uvria_CXGSMatrix32 translacao(float x,float y,float z)
{
    uvria_CXGSMatrix32 m=diagonal(1.0f,1.0f,1.0f);
    m.m[3][0]=x;m.m[3][1]=y;m.m[3][2]=z;
    return m;
}
/* _Z20MakeIdentityMatrix32v @003b26bc */
uvria_CXGSMatrix32 uvria_MakeIdentityMatrix32(void)
{
    return diagonal(1.0f,1.0f,1.0f);
}
/* _Z21MakeYRotationMatrix32f @003b2cb8 */
uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo)
{
    float c=cosf(angulo),s=sinf(angulo);uvria_CXGSMatrix32 m=diagonal(c,1.0f,c);m.m[2][0]=s;m.m[0][2]=-s;return m;
}
/* _Z21MakeZRotationMatrix32f @003b2d14 */
uvria_CXGSMatrix32 uvria_MakeZRotationMatrix32(float angulo)
{
    float c=cosf(angulo),s=sinf(angulo);uvria_CXGSMatrix32 m=diagonal(c,c,1.0f);m.m[0][1]=s;m.m[1][0]=-s;return m;
}
/* _Z23MakeTranslationMatrix32fff @003b2f24 */
uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32(float x,float y,float z)
{
    return translacao(x,y,z);
}
/* _Z23MakeTranslationMatrix32RK12CXGSVector32 @003b2f6c */
uvria_CXGSMatrix32 uvria_MakeTranslationMatrix32_vetor(const uvria_CXGSVector32 *v)
{
    return translacao(v->x,v->y,v->z);
}
/* _Z17MakeScaleMatrix32f @003b2fc0 */
uvria_CXGSMatrix32 uvria_MakeScaleMatrix32(float largura)
{
    return diagonal(largura,largura,largura);
}
/* _Z17MakeScaleMatrix32fff @003b2ff4 */
uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x,float y,float z)
{
    return diagonal(x,y,z);
}
/* _Z27MakeProjectionMatrixOrtho32ffffff @003b344c */
uvria_CXGSMatrix32 uvria_MakeProjectionMatrixOrtho32(float esq,float dir,float baixo,float cima,float perto,float longe)
{
    uvria_CXGSMatrix32 m=diagonal(2.0f/(dir-esq),2.0f/(cima-baixo),-(1.0f/(longe-perto)));
    m.m[3][0]=(esq+dir)/(esq-dir);m.m[3][1]=(baixo+cima)/(baixo-cima);m.m[3][2]=perto/(perto-longe);return m;
}
