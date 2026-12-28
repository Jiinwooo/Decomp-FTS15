/* Iteração e criação de objetos de física do jogo. */
#include "uvria_CXGSPhys.h"
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN9CXGSClothC1EfP8CXGSPhysR20CXGSCloth_InitParams) extern uvria_Tecido *uvria_CXGSCloth_cria(uvria_Tecido *,float,uvria_CXGSPhys *,void *);
UVRIA_JOGO(_ZN10CXGSSpringC2EfP16CXGSPhysParticleS1_ff) extern uvria_Mola *uvria_CXGSSpring_cria(uvria_Mola *,float,void *,void *,float,float);
UVRIA_JOGO(_ZN9CXGSCloth6RenderERK12CXGSVector32) extern void uvria_CXGSCloth_Render(uvria_Tecido *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN13CXGSRigidBody6RenderEv) extern void uvria_CXGSRigidBody_Render(void *);
UVRIA_JOGO(_ZN12CXGSVector3213s_vZeroVectorE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vZeroVector;

/* _ZN8CXGSPhys19SetPhysMaterialListEPK16TXGSPhysMateriali @0043f148
*/
void uvria_CXGSPhys_SetPhysMaterialList(uvria_CXGSPhys *este,const uvria_MatFisico *lista,int quantidade)
{
    if(este->materiais) uvria_apaga_vetor(este->materiais);
    este->n_mat=quantidade;
    if(!lista){ este->materiais=NULL; return; }
    uint64_t bytes=(uint64_t)(uint32_t)(quantidade ? quantidade : 1)*sizeof *lista;
    este->materiais=uvria_novo_vetor(bytes>UINT32_MAX ? UINT32_MAX : (uint32_t)bytes,0,0);
    memcpy(este->materiais,lista,(uint32_t)bytes);
}

/* _ZN8CXGSPhys15GetPhysMaterialEi @0043f1c4
*/
const uvria_MatFisico * uvria_CXGSPhys_GetPhysMaterial(uvria_CXGSPhys *este,int id)
{
    static const uvria_MatFisico padrao={1.1f,0.3f,0};
    if(!este->n_mat) return este->materiais ? este->materiais : &padrao;
    return &este->materiais[id-1];
}

/* _ZN8CXGSPhys22ProcessRigidBodiesWithEPFvP13CXGSRigidBodyE @0043fd60
*/
void uvria_CXGSPhys_ProcessRigidBodiesWith(uvria_CXGSPhys *este,void (*visitar)(void *))
{
    for(int i=0;i<este->n_corpos;i++) visitar(este->corpos[i]);
}

/* _ZN8CXGSPhys24ProcessPhysParticlesWithEPFvP16CXGSPhysParticleE @004401d4
*/
void uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_CXGSPhys *este,void (*visitar)(void *))
{
    for(int i=0;i<este->n_particulas;i++) visitar(este->particulas[i]);
}

/* _ZN8CXGSPhys8AddClothER20CXGSCloth_InitParams @00440218
*/
uvria_Tecido * uvria_CXGSPhys_AddCloth(uvria_CXGSPhys *este,void *parametros)
{
    if(este->n_tecidos>=este->max_tecidos) return NULL;
    uvria_Tecido *t=uvria_CXGSCloth_cria(uvria_novo(sizeof *t,0,0),este->passo,este,parametros);
    este->tecidos_render[este->n_tecidos_render++]=t; este->tecidos[este->n_tecidos++]=t; return t;
}

/* _ZN8CXGSPhys9AddSpringEP16CXGSPhysParticleS1_ff @0044034c
*/
uvria_Mola * uvria_CXGSPhys_AddSpring(uvria_CXGSPhys *este,void *a,void *b,float rigidez,float amortecimento)
{
    if(este->n_molas>=este->max_molas) return NULL;
    uvria_Mola *m=uvria_CXGSSpring_cria(uvria_novo(sizeof *m,0,0),este->passo,a,b,rigidez,amortecimento);
    este->molas_ativas[este->n_molas_ativas++]=m; este->molas[este->n_molas++]=m; return m;
}

/* _ZN8CXGSPhys6RenderEv @00441128
*/
void uvria_CXGSPhys_Render(uvria_CXGSPhys *este)
{
    for(int i=0;i<este->n_tecidos_render;i++) uvria_CXGSCloth_Render(este->tecidos_render[i],&uvria_CXGSVector32_s_vZeroVector);
    for(int i=0;i<este->n_corpos_render;i++) uvria_CXGSRigidBody_Render(este->corpos_render[i]);
}

