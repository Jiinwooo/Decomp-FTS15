/* Parâmetros de inércia e arrasto do corpo rígido. */
#include "uvria_CXGSPhysParticle.h"
UVRIA_JOGO(_ZN8CXGSHullD2Ev) extern uvria_CascoFisico *uvria_CXGSHull_destroi(uvria_CascoFisico *);

/* _ZN13CXGSRigidBody10SetInertiaEf @00441e58 */
void uvria_CXGSRigidBody_SetInertia(uvria_CorpoRigid *este,float inercia)
{
    este->inercia=inercia; este->dormindo=false; este->recalcular=true;
}

/* _ZN13CXGSRigidBody7SetDragEf @00441e70 */
void uvria_CXGSRigidBody_SetDrag(uvria_CorpoRigid *este,float arrasto)
{
    este->arrasto=arrasto; este->arrasto_passo=este->passo*arrasto; este->dormindo=false;
}

/* _ZN13CXGSRigidBodyD2Ev @00441d3c */
uvria_CorpoRigid *uvria_CXGSRigidBody_destroi(uvria_CorpoRigid *este){ uvria_CXGSHull_destroi(&este->casco); return este; }

UVRIA_JOGO(dado_006d0198) extern unsigned uvria_material_do_filtro;
UVRIA_JOGO(dado_00935ea4) extern uvria_CXGSPhys *uvria_fisica_do_filtro;
UVRIA_JOGO(_ZN8CXGSPhys15GetPhysMaterialEi) extern const uvria_MatFisico *uvria_CXGSPhys_GetPhysMaterial(uvria_CXGSPhys *,int);

/* FUN_00453ccc @00443ccc
*/
bool uvria_CXGSRigidBody_aceita_material(uint16_t id) {
    const uvria_MatFisico *m=uvria_CXGSPhys_GetPhysMaterial(uvria_fisica_do_filtro,id);
    unsigned bit=m->marca&255u;return bit<32 && ((uvria_material_do_filtro>>bit)&1u);
}
