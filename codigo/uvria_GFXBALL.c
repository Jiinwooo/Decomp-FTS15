/* Modelos da bola, orientação em ponto fixo e seleção de detalhe por distância. */
#include "uvria_GFXBALL.h"
UVRIA_JOGO(cBall) extern uvria_BolaGrafica uvria_cBall;
UVRIA_JOGO(GFXBALL_mMatrix) extern uvria_CXGSMatrix32 uvria_GFXBALL_mMatrix;
UVRIA_JOGO(GFXBALL_pModelBall) extern void *uvria_GFXBALL_pModelBall[3];
UVRIA_JOGO(g_pStaticObjectShadow) extern uvria_SombraRede *uvria_g_pStaticObjectShadow[24];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_GlobaisTexturaBola uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(dado_006c342c) extern int uvria_texturaDifusaBola;
UVRIA_JOGO(dado_006c3430) extern int uvria_texturaBrilhoBola;
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int uvria_CXGSTextureManager_LoadTexture(void *,const char *,const uvria_OpcoesTexturaBola *);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *,int,bool);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *);
UVRIA_JOGO(_Z14BallMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_BallMaterialCB(const void *,int,void **,void *);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN22CGFXSHADOWStaticShadowD1Ev) extern uvria_SombraRede *uvria_CGFXSHADOWStaticShadow_destroi(uvria_SombraRede *);
UVRIA_JOGO(_ZN22CGFXSHADOWStaticShadowC2EP9CXGSModel) extern uvria_SombraRede *uvria_CGFXSHADOWStaticShadow_cria(uvria_SombraRede *,void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaRede *,bool *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,void **,void *),void (*)(const void *,const void *,void *,void *),void (*)(const void *,int,unsigned *,void *),void *);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,uvria_CXGSMatrix32 *,float);
extern float sqrtf(float);
void uvria_GFXBALL_SetTexture(int bola);
static void libera_textura(int *id){if(*id!=-1) uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,*id,false);}

/* _Z24GFXBALL_UpdateBallMatrixv @0017a97c */
void uvria_GFXBALL_UpdateBallMatrix(void)
{
    float x=uvria_cBall.orientacao[2]*0x1p-12f,y=uvria_cBall.orientacao[1]*0x1p-12f,z=uvria_cBall.orientacao[0]*0x1p-12f,w=uvria_cBall.orientacao[3]*0x1p-12f;
    float a=y*x-z*w,b=x*z+y*w,c=y*x+z*w,d=y*z-x*w,e=x*z-y*w,f=y*z+x*w;
    float xz=x*x+z*z,xy=x*x+y*y;
    uvria_CXGSMatrix32 orientacao={{{(y*y+z*z)*-2.0f+1.0f,a+a,b+b,0},{c+c,1.0f-(xz+xz),d+d,0},{e+e,f+f,1.0f-(xy+xy),0},{0,0,0,1}}};
    float k=0x1.54c986p-9f;uvria_CXGSMatrix32 escala=uvria_MakeScaleMatrix32_eixos(k,k,k);
    uvria_MatrixMultiply32(&uvria_GFXBALL_mMatrix,&orientacao,&escala);
    uvria_CXGSMatrix32 ajuste=uvria_MakeYRotationMatrix32(-0x1.921fb6p0f);
    uvria_MatrixMultiply32(&uvria_GFXBALL_mMatrix,&ajuste,&uvria_GFXBALL_mMatrix);
    uvria_GFXBALL_mMatrix.m[3][0]=uvria_cBall.posicao.x*-0x1p-15f;
    uvria_GFXBALL_mMatrix.m[3][1]=uvria_cBall.posicao.z*0x1p-15f;
    uvria_GFXBALL_mMatrix.m[3][2]=uvria_cBall.posicao.y*0x1p-15f;
    uvria_GFXBALL_mMatrix.m[3][3]=1.0f;
    if(uvria_g_pStaticObjectShadow[14]) uvria_g_pStaticObjectShadow[14]->matriz=uvria_GFXBALL_mMatrix;
}

/* _Z14GFXBALL_Renderv @0017acc8
 * A chamada de sqrtf fora do caminho normal requer uma posição não finita. */
void uvria_GFXBALL_Render(void)
{
    uvria_EsferaRede esfera={{uvria_GFXBALL_mMatrix.m[3][0],uvria_GFXBALL_mMatrix.m[3][1],uvria_GFXBALL_mMatrix.m[3][2]},0.2f,0x1.47ae16p-5f};
    if(!uvria_CXGSCamera_IsSphereInFrustum(&esfera,NULL)) return;
    uvria_CXGSVector32 p;uvria_CXGSCamera_GetPosition(&p);
    float x=p.x-uvria_GFXBALL_mMatrix.m[3][0],y=p.y-uvria_GFXBALL_mMatrix.m[3][1],z=p.z-uvria_GFXBALL_mMatrix.m[3][2];
    float distancia=sqrtf(x*x+y*y+z*z);int nivel=distancia<15?0:distancia<30?1:2;
    uvria_CXGSMatLib_SetCallbacks(uvria_BallMaterialCB,NULL,NULL,NULL);
    uvria_CXGSModel_Render(uvria_GFXBALL_pModelBall[nivel],&uvria_GFXBALL_mMatrix,-1.0f);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}

/* _Z12GFXBALL_Initv @0017b04c
*/
void uvria_GFXBALL_Init(void)
{
    const char *const caminho[3]={"data/models/ball/ball_0.xgm","data/models/ball/ball_1.xgm","data/models/ball/ball_2.xgm"};
    for(unsigned i=0;i<sizeof uvria_GFXBALL_pModelBall/sizeof uvria_GFXBALL_pModelBall[0];i++) if(!uvria_GFXBALL_pModelBall[i])
        uvria_GFXBALL_pModelBall[i]=uvria_CModelManager_LoadModel(caminho[i],i?"data/models/Ball":"data/models/ball",0x40,false,false);
    uvria_GFXBALL_SetTexture(uvria_CMatchSetup_ms_tInfo.bola);
    if(!uvria_g_pStaticObjectShadow[14])
        uvria_g_pStaticObjectShadow[14]=uvria_CGFXSHADOWStaticShadow_cria(uvria_novo(sizeof(uvria_SombraRede),0,16),uvria_GFXBALL_pModelBall[2]);
}

/* _Z18GFXBALL_SetTexture5EBall @0017b1e0
*/
void uvria_GFXBALL_SetTexture(int bola)
{
    const char *const caminho[2]={"Data/Models/Ball/football_diff_0.png","Data/Models/Ball/football_diff_1.png"};
    if(bola==-1) bola=0;
    if((unsigned)bola>=2) return;
    libera_textura(&uvria_texturaDifusaBola);
    uvria_texturaDifusaBola=uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex,caminho[bola],&uvria_g_tGlobalTexLoadOptions.padrao);
    libera_textura(&uvria_texturaBrilhoBola);
    uvria_texturaBrilhoBola=uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex,"Data/Models/Ball/football_spec.png",&uvria_g_tGlobalTexLoadOptions.padrao);
}

/* _Z16GFXBALL_Shutdownv @0017b2d8
*/
void uvria_GFXBALL_Shutdown(void)
{
    for(unsigned i=0;i<sizeof uvria_GFXBALL_pModelBall/sizeof uvria_GFXBALL_pModelBall[0];i++) if(uvria_GFXBALL_pModelBall[i]){uvria_CModelManager_FreeModel(uvria_GFXBALL_pModelBall[i]);uvria_GFXBALL_pModelBall[i]=NULL;}
    if(uvria_texturaDifusaBola!=-1){libera_textura(&uvria_texturaDifusaBola);uvria_texturaDifusaBola=-1;}
    if(uvria_texturaBrilhoBola!=-1){libera_textura(&uvria_texturaBrilhoBola);uvria_texturaBrilhoBola=-1;}
    if(uvria_g_pStaticObjectShadow[14]){uvria_apaga(uvria_CGFXSHADOWStaticShadow_destroi(uvria_g_pStaticObjectShadow[14]));uvria_g_pStaticObjectShadow[14]=NULL;}
}
