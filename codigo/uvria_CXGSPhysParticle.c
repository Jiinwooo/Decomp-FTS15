/* Propriedades e despacho de colisão da partícula. */
#include "uvria_CXGSPhysParticle.h"
UVRIA_JOGO(_ZN8CXGSHull7FindHitERK12CXGSVector32fP11TXGSHitInfo) extern int uvria_CXGSHull_FindHit(uvria_CascoFisico *,const uvria_CXGSVector32 *,float,uvria_ContatoParticula *);
UVRIA_JOGO(_ZN16CXGSPhysParticle19DoCollisionResponseEP8CXGSPhysP13CXGSRigidBodyR11TXGSHitInfo) extern void uvria_CXGSPhysParticle_DoCollisionResponse_corpo(uvria_Particula *,uvria_CXGSPhys *,uvria_CorpoRigid *,uvria_ContatoParticula *);

/* _ZN16CXGSPhysParticle7SetMassEf @00441318 */
void uvria_CXGSPhysParticle_SetMass(uvria_Particula *este,float massa)
{
    este->massa=massa; este->recalcular=true;
}

/* _ZN16CXGSPhysParticle7SetDragEf @00441328 */
void uvria_CXGSPhysParticle_SetDrag(uvria_Particula *este,float arrasto)
{
    este->arrasto=arrasto; este->arrasto_passo=este->passo*arrasto;
}

/* _ZN16CXGSPhysParticle11DoCollisionEP8CXGSPhysP13CXGSRigidBody @00441894
*/
void uvria_CXGSPhysParticle_DoCollision(uvria_Particula *este,uvria_CXGSPhys *fisica,uvria_CorpoRigid *corpo)
{
    uvria_ContatoParticula contato;
    if(uvria_CXGSHull_FindHit(&corpo->casco,&este->posicao,este->raio,&contato)==1)
        uvria_CXGSPhysParticle_DoCollisionResponse_corpo(este,fisica,corpo,&contato);
}

/* _ZN16CXGSPhysParticleD2Ev @004412e8 */
uvria_Particula *uvria_CXGSPhysParticle_destroi(uvria_Particula *este){ return este; }

