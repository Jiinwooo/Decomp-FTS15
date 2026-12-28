/* Simulação e desenho da rede do gol e de seus dois lados no replay. */
#include "uvria_GFXNET.h"
#pragma STDC FP_CONTRACT OFF
enum { UVRIA_REDE_QUADROS=240, UVRIA_REDE_PONTOS=109 };
UVRIA_JOGO(dado_00703d10) extern uvria_EstadoRede uvria_estadoRede;
UVRIA_JOGO(dado_00703e68) extern uvria_CXGSVector32 uvria_repousoRede[2][109];
UVRIA_JOGO(dado_006c32f0) extern int32_t uvria_texturaRedeCarregada;
UVRIA_JOGO(g_pStaticObjectShadow) extern uvria_SombraRede *uvria_g_pStaticObjectShadow[24];
UVRIA_JOGO(G_tReplayGoalNet) extern uvria_DeslocRede uvria_G_tReplayGoalNet[240*2*109];
UVRIA_JOGO(GFXNET_bBallCollided) extern uint8_t uvria_GFXNET_bBallCollided;
UVRIA_JOGO(GFXNET_iBallCollidedFrames) extern int32_t uvria_GFXNET_iBallCollidedFrames;
UVRIA_JOGO(_ZN12CXGSVector3213s_vZeroVectorE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vZeroVector;
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN22CGFXSHADOWStaticShadowD1Ev) extern uvria_SombraRede *uvria_CGFXSHADOWStaticShadow_destroi(uvria_SombraRede *);
UVRIA_JOGO(_ZN22CGFXSHADOWStaticShadowC2EP9CXGSModel) extern uvria_SombraRede *uvria_CGFXSHADOWStaticShadow_cria(uvria_SombraRede *,void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN8CXGSPhys24ProcessPhysParticlesWithEPFvP16CXGSPhysParticleE) extern void uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_CXGSPhys *,void (*)(uvria_ParticulaRede *));
UVRIA_JOGO(_ZN8CXGSPhys6RenderEv) extern void uvria_CXGSPhys_Render(uvria_CXGSPhys *);
UVRIA_JOGO(_Z20MakeIdentityMatrix32v) extern uvria_CXGSMatrix32 uvria_MakeIdentityMatrix32(void);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaRede *,bool *);
UVRIA_JOGO(_Z19GoalFrameConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv) extern void uvria_GoalFrameConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,void **,void *),void (*)(const void *,const void *,void *,void *),void (*)(const void *,int,unsigned *,void *),void *);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(func_0016ce78) extern void uvria_GFXNET_CompactarParticula(uvria_ParticulaRede *);
static uvria_DeslocRede *lado_replay(int quadro,int lado)
{
    return &uvria_G_tReplayGoalNet[(quadro*2+lado)*UVRIA_REDE_PONTOS];
}
/* _Z20GFXNET_GoalFrameKillv @0016cb48 */
void uvria_GFXNET_GoalFrameKill(void)
{
    for(int i=12;i<=13;i++){
        if(uvria_g_pStaticObjectShadow[i]){
            uvria_apaga(uvria_CGFXSHADOWStaticShadow_destroi(uvria_g_pStaticObjectShadow[i]));
            uvria_g_pStaticObjectShadow[i]=NULL;
        }
    }
    if(uvria_estadoRede.trave){uvria_CModelManager_FreeModel(uvria_estadoRede.trave);uvria_estadoRede.trave=NULL;}
}
/* _Z21GFXNET_ReplayStoreNeti @0016cde4
*/
void uvria_GFXNET_ReplayStoreNet(int quadro)
{
    int indice=(quadro+240)%240;
    for(int lado=0;lado<2;lado++){
        uvria_estadoRede.atual=lado_replay(indice,lado);uvria_estadoRede.repouso=uvria_repousoRede[lado];
        uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_estadoRede.fisica[lado],uvria_GFXNET_CompactarParticula);
    }
}
static uvria_CXGSVector32 descompacta(uvria_CXGSVector32 base,uvria_DeslocRede d)
{
    const float escala=2.0f/32767.0f;
    return (uvria_CXGSVector32){base.x+d.x*escala,base.y+d.y*escala,base.z+d.z*escala};
}
/* FUN_0017d068 @0016d068 */
void uvria_GFXNET_RestaurarParticula(uvria_ParticulaRede *particula)
{
    particula->posicao=descompacta(*uvria_estadoRede.repouso++,*uvria_estadoRede.atual++);
    particula->velocidade=uvria_CXGSVector32_s_vZeroVector;
}
/* _Z24GFXNET_CollisionCallback12CXGSVector32S_P13CXGSRigidBodyPvt @0016d2d8
*/
void uvria_GFXNET_CollisionCallback(uvria_CXGSVector32 ponto,uvria_CXGSVector32 normal,void *corpo,void *usuario,uint16_t contato)
{
    (void)ponto;(void)normal;(void)corpo;(void)usuario;(void)contato;
    uvria_GFXNET_bBallCollided=1;if(!uvria_GFXNET_iBallCollidedFrames) uvria_GFXNET_iBallCollidedFrames=16;
}
/* _Z13GFXNET_Renderv @0016ea18 */
void uvria_GFXNET_Render(void)
{
    uvria_CXGSPhys_Render(uvria_estadoRede.fisica[0]);uvria_CXGSPhys_Render(uvria_estadoRede.fisica[1]);
}
/* _Z20GFXNET_GoalFrameInitv @0016ca48
*/
void uvria_GFXNET_GoalFrameInit(void)
{
    if(uvria_estadoRede.trave) return;
    char caminho[128]="data/models/goal/goal_frame.xgm";
    uvria_estadoRede.trave=uvria_CModelManager_LoadModel(caminho,"data/models/goal/",0,false,false);
    for(int lado=0;lado<2;lado++){
        uvria_SombraRede *s=uvria_novo(sizeof *s,0,0);
        uvria_g_pStaticObjectShadow[12+lado]=uvria_CGFXSHADOWStaticShadow_cria(s,uvria_estadoRede.trave);
    }
}
/* _Z22GFXNET_GoalFrameRenderi @0016cc14
*/
void uvria_GFXNET_GoalFrameRender(int lado)
{
    int sinal=lado?1:-1;
    uvria_CXGSMatrix32 identidade=uvria_MakeIdentityMatrix32();
    uvria_EsferaRede esfera={{-0.0f,0x1.5554p+0f,(float)(sinal*0x1c2aaa)/32768.0f},6.0f,36.0f};
    uvria_CXGSMatrix32 giro=uvria_MakeYRotationMatrix32(lado?0.0f:0x1.921fb6p+1f);
    uvria_CXGSMatrix32 modelo;uvria_MatrixMultiply32(&modelo,&identidade,&giro);
    uvria_CXGSMatrix32 escala=uvria_MakeScaleMatrix32_eixos(1.1f,1.1f,1.1f);
    uvria_MatrixMultiply32(&modelo,&modelo,&escala);
    modelo.m[3][0]=-0.0f;modelo.m[3][1]=0.0f;modelo.m[3][2]=55.0f*sinal;
    uvria_g_pStaticObjectShadow[12+lado]->matriz=modelo;
    if(uvria_CXGSCamera_IsSphereInFrustum(&esfera,NULL)){
        uvria_CXGSMatLib_SetCallbacks(NULL,uvria_GoalFrameConstantCB,NULL,NULL);
        uvria_CXGSModel_Render(uvria_estadoRede.trave,&modelo,-1.0f);
        uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
    }
}
UVRIA_JOGO(_ZN10CXGSKDTreeD1Ev) extern void *uvria_CXGSKDTree_destroi(void *);
UVRIA_JOGO(_ZN8CXGSPhysD1Ev) extern uvria_CXGSPhys *uvria_CXGSPhys_destroi(uvria_CXGSPhys *);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *,int,bool);
UVRIA_JOGO(func_0016d1dc) extern void uvria_GFXNET_InterpolarParticula(uvria_ParticulaRede *);
/* _Z28GFXNET_ReplayRestoreNetBlendiii @0016d118
*/
void uvria_GFXNET_ReplayRestoreNetBlend(int quadro,int decorrido,int total)
{
    int proximo=(quadro+1)%240;
    for(int lado=0;lado<2;lado++){
        uvria_estadoRede.atual=lado_replay(quadro,lado);uvria_estadoRede.proximo=lado_replay(proximo,lado);
        uvria_estadoRede.repouso=uvria_repousoRede[lado];uvria_estadoRede.mistura=(float)decorrido/(float)total;
        uvria_CXGSPhys_ProcessPhysParticlesWith(uvria_estadoRede.fisica[lado],uvria_GFXNET_InterpolarParticula);
    }
}
static void encerra_fisica(uvria_CXGSPhys **fisica)
{
    if(*fisica){uvria_apaga(uvria_CXGSPhys_destroi(*fisica));*fisica=NULL;}
}
/* _Z15GFXNET_Shutdownv @0016ddec
*/
void uvria_GFXNET_Shutdown(void)
{
    if(uvria_estadoRede.modelo){
        uvria_CModelManager_FreeModel(uvria_estadoRede.modelo);uvria_estadoRede.modelo=NULL;
    }
    if(uvria_estadoRede.arvore){
        uvria_apaga(uvria_CXGSKDTree_destroi(uvria_estadoRede.arvore));uvria_estadoRede.arvore=NULL;
    }
    encerra_fisica(&uvria_estadoRede.fisica[0]);encerra_fisica(&uvria_estadoRede.fisica[1]);
    if(uvria_texturaRedeCarregada>=0){uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_texturaRedeCarregada,true);uvria_texturaRedeCarregada=-1;}
}

