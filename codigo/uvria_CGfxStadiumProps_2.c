/* Carregamento e desenho dos modelos de pódio e plinto no estádio. */
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
typedef struct { uint32_t desconhecido_00; uvria_OpcoesTextura opcoes; } uvria_OpGlobProps_2;
typedef void (*uvria_MaterialProps_2)(const void *,int,uvria_CXGSTexture **,void *);
typedef void (*uvria_ConstanteProps_2)(const void *,const void *,void *,void *);
typedef void (*uvria_EstadoProps_2)(const void *,int,uint32_t *,void *);
UVRIA_JOGO(_ZN10CGfxPodium9ms_pModelE) extern void *uvria_CGfxPodium_ms_pModel;
UVRIA_JOGO(_ZN10CGfxPlinth9ms_pModelE) extern void *uvria_CGfxPlinth_ms_pModel;
UVRIA_JOGO(_ZN10CGfxPodium17ms_iPodiumTextureE) extern int uvria_CGfxPodium_ms_iPodiumTexture;
UVRIA_JOGO(_ZN10CGfxPodium10ms_bActiveE) extern bool uvria_CGfxPodium_ms_bActive;
UVRIA_JOGO(_ZN10CGfxPlinth10ms_bActiveE) extern bool uvria_CGfxPlinth_ms_bActive;
UVRIA_JOGO(_ZN10CGfxPodium10ms_mMatrixE) extern uvria_CXGSMatrix32 uvria_CGfxPodium_ms_mMatrix;
UVRIA_JOGO(_ZN10CGfxPlinth10ms_mMatrixE) extern uvria_CXGSMatrix32 uvria_CGfxPlinth_ms_mMatrix;
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpGlobProps_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int uvria_CXGSTextureManager_LoadTexture(void *,const char *,const uvria_OpcoesTextura *);
UVRIA_JOGO(_ZN7CGfxNIS9SetActiveENS_8ENISPropEb) extern void uvria_CGfxNIS_SetActive(int,bool);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(_ZN10CGfxPodium16PodiumMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxPodium_PodiumMaterialCB(const void *,int,uvria_CXGSTexture **,void *);
UVRIA_JOGO(_ZN7CGfxEnv10ConstantCBEPK12CXGSMatLibIDS2_R15CShaderRegisterPv) extern void uvria_CGfxEnv_ConstantCB(const void *,const void *,void *,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(uvria_MaterialProps_2,uvria_ConstanteProps_2,uvria_EstadoProps_2,void *);
/* _ZN16CGfxStadiumProps8ShutdownEv @0018b83c
*/
void uvria_CGfxStadiumProps_Shutdown(void){
    if(uvria_CGfxPodium_ms_pModel){
        uvria_CModelManager_FreeModel(uvria_CGfxPodium_ms_pModel);
        uvria_CGfxPodium_ms_pModel=NULL;
    }
    if(uvria_CGfxPodium_ms_iPodiumTexture!=-1){
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CGfxPodium_ms_iPodiumTexture,false);
        uvria_CGfxPodium_ms_iPodiumTexture=-1;
    }
    if(uvria_CGfxPlinth_ms_pModel){
        uvria_CModelManager_FreeModel(uvria_CGfxPlinth_ms_pModel);
        uvria_CGfxPlinth_ms_pModel=NULL;
        uvria_CGfxNIS_SetActive(0,false);
    }
}
/* _ZN16CGfxStadiumProps6RenderEv @0018b630 */
void uvria_CGfxStadiumProps_Render(void){
    if(uvria_CGfxPodium_ms_pModel&&uvria_CGfxPodium_ms_bActive){
        uvria_CXGSMatLib_SetCallbacks(uvria_CGfxPodium_PodiumMaterialCB,uvria_CGfxEnv_ConstantCB,NULL,NULL);
        uvria_CXGSModel_Render(uvria_CGfxPodium_ms_pModel,&uvria_CGfxPodium_ms_mMatrix,-1.0f);
        uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
    }
    if(uvria_CGfxPlinth_ms_pModel&&uvria_CGfxPlinth_ms_bActive)
        uvria_CXGSModel_Render(uvria_CGfxPlinth_ms_pModel,&uvria_CGfxPlinth_ms_mMatrix,-1.0f);
}
/* _ZN16CGfxStadiumProps4InitEv @0018ba14 */
void uvria_CGfxStadiumProps_Init(void){
    uvria_CGfxPodium_ms_iPodiumTexture=uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex,"PKG:/Data/models/podium/podium.png",&uvria_g_tGlobalTexLoadOptions.opcoes);
    uvria_CGfxPodium_ms_pModel=uvria_CModelManager_LoadModel("PKG:/Data/models/Podium/Podium.XGM","PKG:/Data/models/Podium/",0,true,false);
    uvria_CGfxPlinth_ms_pModel=uvria_CModelManager_LoadModel("PKG:/Data/models/Plinth/Plinth.XGM","PKG:/Data/models/Plinth/",0,true,false);
}
