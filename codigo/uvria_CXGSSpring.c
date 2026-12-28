#include "uvria_CXGSPhysParticle.h"

/* _ZN10CXGSSpringC2EfP16CXGSPhysParticleS1_ff @00444494 */
uvria_Mola *uvria_CXGSSpring_cria(uvria_Mola *este,float passo,uvria_Particula *a,uvria_Particula *b,float rigidez,float amortecimento)
{
    este->ponta_a=a; este->ponta_b=b; este->rigidez=rigidez; este->amortecimento=amortecimento; este->passo=passo;
    este->rigidez_passo=passo*rigidez; este->amortecimento_passo=passo*amortecimento; este->ativa=1;
    float x=b->posicao.x-a->posicao.x,y=b->posicao.y-a->posicao.y,z=b->posicao.z-a->posicao.z;
    este->comprimento=sqrtf(x*x+y*y+z*z); return este;
}
/* _ZN10CXGSSpringD1Ev @00444554 */
uvria_Mola *uvria_CXGSSpring_destroi(uvria_Mola *este) { return este; }

