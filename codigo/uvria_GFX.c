/* Caixa do objeto transladada para o sistema da câmera. */
#include "uvria_CXGSFrustum32.h"
UVRIA_JOGO(_ZN10CXGSCamera20IsAABBInFrustum_FastERK10CXGSAABB32Pb) extern bool uvria_CXGSCamera_IsAABBInFrustum_Fast(const uvria_CXGSAABB32_frustum *,bool *);
/* _Z20GFX_FastOnScreenTestR12CXGSMatrix32R12CXGSVector32S2_ @0018d3f4 */
bool uvria_GFX_FastOnScreenTest(const uvria_CXGSMatrix32 *m,const uvria_CXGSVector32 *a,const uvria_CXGSVector32 *b)
{
    uvria_CXGSAABB32_frustum caixa;
    caixa.minimo=(uvria_CXGSVector32){m->m[3][0]+a->x,m->m[3][1]+a->y,m->m[3][2]+a->z};
    caixa.maximo=(uvria_CXGSVector32){m->m[3][0]+b->x,m->m[3][1]+b->y,m->m[3][2]+b->z};
    caixa.atualizar=1;return uvria_CXGSCamera_IsAABBInFrustum_Fast(&caixa,NULL);
}
