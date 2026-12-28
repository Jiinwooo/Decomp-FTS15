/* Conversões entre tela, mundo e coordenadas fixas da partida. */
#include "uvria_pontos.h"
UVRIA_JOGO(GFXCAMERA_bOverrideViewport) extern bool uvria_GFXCAMERA_bOverrideViewport;
UVRIA_JOGO(GFXCAMERA_iViewPortWidth) extern int uvria_GFXCAMERA_iViewPortWidth;
UVRIA_JOGO(GFXCAMERA_iViewPortHeight) extern int uvria_GFXCAMERA_iViewPortHeight;
UVRIA_JOGO(GFXCAMERA_fDOFDistance) extern float uvria_GFXCAMERA_fDOFDistance;
UVRIA_JOGO(GFXCAMERA_fFOV) extern float uvria_GFXCAMERA_fFOV;
UVRIA_JOGO(GFXCAMERA_fDefaultNearClipPlane) extern float uvria_GFXCAMERA_fDefaultNearClipPlane;
UVRIA_JOGO(GFXCAMERA_fDefaultFarClipPlane) extern float uvria_GFXCAMERA_fDefaultFarClipPlane;
UVRIA_JOGO(GFXCAMERA_mInvView) extern uvria_CXGSMatrix32 uvria_GFXCAMERA_mInvView;
UVRIA_JOGO(GFXCAMERA_mProjMatrix) extern uvria_CXGSMatrix32 uvria_GFXCAMERA_mProjMatrix;
UVRIA_JOGO(GFXCAMERA_mViewMatrix) extern uvria_CXGSMatrix32 uvria_GFXCAMERA_mViewMatrix;
UVRIA_JOGO(GFXCAMERA_vCamDir) extern uvria_CXGSVector32 uvria_GFXCAMERA_vCamDir;
UVRIA_JOGO(GFXCAMERA_vCamRight) extern uvria_CXGSVector32 uvria_GFXCAMERA_vCamRight;
UVRIA_JOGO(GFXCAMERA_vCamUp) extern uvria_CXGSVector32 uvria_GFXCAMERA_vCamUp;
UVRIA_JOGO(GFXCAMERA_vPos) extern uvria_CXGSVector32 uvria_GFXCAMERA_vPos;
UVRIA_JOGO(GFXCAMERA_vTarget) extern uvria_CXGSVector32 uvria_GFXCAMERA_vTarget;
UVRIA_JOGO(GFXCAMERA_vUp) extern uvria_CXGSVector32 uvria_GFXCAMERA_vUp;
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_ZN10CXGSCamera19s_tProjectionMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tProjectionMatrix;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z19MakeMatrix32InverseRK12CXGSMatrix32) extern uvria_CXGSMatrix32 uvria_MakeMatrix32Inverse(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *,const uvria_CXGSVector32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN10CXGSCamera11SetPositionERK12CXGSVector32) extern void uvria_CXGSCamera_SetPosition(const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int,int,float);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN10CXGSCamera19SetNearAndFarPlanesEff) extern void uvria_CXGSCamera_SetNearAndFarPlanes(float,float);
UVRIA_JOGO(_ZN10CXGSCamera6LookAtERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_LookAt(const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN10CXGSCamera6SetFOVEf) extern void uvria_CXGSCamera_SetFOV(float);
extern float sqrtf(float);
void uvria_GFXCAMERA_ScreenToWorld(uvria_CXGSVector32 *,const uvria_TPoint *,float);
static int inteiro(float f){if(f!=f) return 0;if(f>=0x1p31f) return INT32_MAX;if(f<=-0x1p31f) return INT32_MIN;return (int)f;}
static uvria_CXGSVector32 mundo(const uvria_TPoint3D *v){return (uvria_CXGSVector32){(float)v->x*-0x1p-15f,(float)v->z*0x1p-15f,(float)v->y*0x1p-15f};}
static uvria_CXGSVector32 cruz(uvria_CXGSVector32 a,uvria_CXGSVector32 b){return (uvria_CXGSVector32){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static uvria_CXGSVector32 escala_v(uvria_CXGSVector32 a,float s){return (uvria_CXGSVector32){a.x*s,a.y*s,a.z*s};}
/* _Z26GFXCAMERA_OverrideViewportbii @0017b468 */
void uvria_GFXCAMERA_OverrideViewport(bool usar,int largura,int altura)
{
    uvria_GFXCAMERA_bOverrideViewport=usar;
    uvria_GFXCAMERA_iViewPortWidth=usar?largura:inteiro(uvria_CContext_s_fHardwareWidth);
    uvria_GFXCAMERA_iViewPortHeight=usar?altura:inteiro(uvria_CContext_s_fHardwareHeight);
}

/* _Z22GFXCAMERA_ScreenToGameP8TPoint3DP6TPointi @0017b8dc */
void uvria_GFXCAMERA_ScreenToGame(uvria_TPoint3D *saida,const uvria_TPoint *tela,int altura)
{
    uvria_CXGSVector32 p;uvria_GFXCAMERA_ScreenToWorld(&p,tela,(float)altura*0x1p-15f);
    *saida=(uvria_TPoint3D){inteiro(-(p.x*32768.0f)),inteiro(p.z*32768.0f),inteiro(p.y*32768.0f)};
}

/* _Z23GFXCAMERA_WorldToScreenP6TPointP12CXGSVector32 @0017ba9c */
void uvria_GFXCAMERA_WorldToScreen(uvria_TPoint *saida,const uvria_CXGSVector32 *mundo_)
{
    uvria_CXGSVector32 olho,tela;
    uvria_VectorMatrixMultiply(&olho,mundo_,&uvria_GFXCAMERA_mViewMatrix);
    if(olho.z<1.0f) olho.z=1.0f;
    uvria_VectorMatrixMultiply(&tela,&olho,&uvria_GFXCAMERA_mProjMatrix);
    saida->x=inteiro((0.5f-tela.x*0.5f)*(float)uvria_GFXCAMERA_iViewPortWidth);
    saida->y=inteiro((0.5f+tela.y*0.5f)*(float)uvria_GFXCAMERA_iViewPortHeight);
}

/* _Z29GFXCAMERA_ApplyIngameSettingsff @0017b570 */
void uvria_GFXCAMERA_ApplyIngameSettings(float perto,float longe)
{
    uvria_CXGSCamera_SetPosition(&uvria_GFXCAMERA_vPos);uvria_CXGSCamera_LookAt(&uvria_GFXCAMERA_vTarget,&uvria_GFXCAMERA_vUp);
    uvria_CXGSCamera_SetFOV(uvria_GFXCAMERA_fFOV);
    uvria_CXGSCamera_SetNearAndFarPlanes(perto==-1.0f?uvria_GFXCAMERA_fDefaultNearClipPlane:perto,longe==-1.0f?uvria_GFXCAMERA_fDefaultFarClipPlane:longe);
    uvria_CXGSCamera_SetViewport(uvria_GFXCAMERA_iViewPortWidth,uvria_GFXCAMERA_iViewPortHeight,0.0f);
    uvria_CXGSCamera_ApplyCameraSettings();
}

/* _Z13GFXCAMERA_SetP8TPoint3DS0_S0_ii @0017b648 */
void uvria_GFXCAMERA_Set(const uvria_TPoint3D *alvo,const uvria_TPoint3D *pos,const uvria_TPoint3D *cima,int campo,int distancia)
{
    uvria_GFXCAMERA_vTarget=mundo(alvo);uvria_GFXCAMERA_vPos=mundo(pos);uvria_GFXCAMERA_vUp=mundo(cima);
    float proporcao=uvria_CContext_s_fViewportWidth/uvria_CContext_s_fViewportHeight;
    if(proporcao>16.0f/9.0f+0.01f)proporcao=568.0f/320.0f;
    uvria_GFXCAMERA_fFOV=((float)campo*0x1.921fb6p0f/8096.0f)*(1.5f/proporcao);
    uvria_GFXCAMERA_fDOFDistance=(float)distancia*0x1p-15f;
}

/* _Z23GFXCAMERA_ScreenToWorldP12CXGSVector32P6TPointf @0017b79c */
void uvria_GFXCAMERA_ScreenToWorld(uvria_CXGSVector32 *saida,const uvria_TPoint *pixel,float altura)
{
    float px=(float)pixel->x+0.5f,py=(float)pixel->y+0.5f;
    float x=((px+px)/uvria_CContext_s_fViewportWidth-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[0][0];
    float y=-((py+py)/uvria_CContext_s_fViewportHeight-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[1][1];
    const uvria_CXGSMatrix32 *m=&uvria_GFXCAMERA_mInvView;
    float d[3];for(unsigned j=0;j<3;j++) d[j]=m->m[2][j]+(x*m->m[0][j]+y*m->m[1][j]);
    float escala=(altura-m->m[3][1])/(d[1]>=-0.01f?-0.01f:d[1]);
    *saida=(uvria_CXGSVector32){m->m[3][0]+d[0]*escala,m->m[3][1]+d[1]*escala,m->m[3][2]+d[2]*escala};
}

/* _Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D @0017b978 */
void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *saida,const uvria_TPoint3D *jogo)
{
    uvria_CXGSVector32 p=mundo(jogo),olho,tela;
    uvria_VectorMatrixMultiply(&olho,&p,&uvria_GFXCAMERA_mViewMatrix);
    uvria_VectorMatrixMultiply(&tela,&olho,&uvria_GFXCAMERA_mProjMatrix);
    float x=tela.x*0.5f,y=tela.y*0.5f;
    saida->x=inteiro(uvria_CContext_s_fViewportWidth*(olho.z<0?0.5f+x:0.5f-x));
    saida->y=inteiro(uvria_CContext_s_fViewportHeight*(olho.z<0?0.5f-y:0.5f+y));
}

/* _Z24GFXCAMERA_UpdateMatricesv @0017bb68
 * Os dois desvios de raiz NaN exigem vetores não finitos. Uma prova complementar cobriu ambos. */
void uvria_GFXCAMERA_UpdateMatrices(void)
{
    uvria_GFXCAMERA_mViewMatrix=uvria_CXGSCamera_s_tViewMatrix;
    for(int i=0;i<4;i++) uvria_GFXCAMERA_mViewMatrix.m[i][2]=-uvria_GFXCAMERA_mViewMatrix.m[i][2];
    uvria_GFXCAMERA_mInvView=uvria_MakeMatrix32Inverse(&uvria_GFXCAMERA_mViewMatrix);
    uvria_GFXCAMERA_mProjMatrix=uvria_CXGSCamera_s_tProjectionMatrix;
    uvria_CXGSVector32 d={uvria_GFXCAMERA_vPos.x-uvria_GFXCAMERA_vTarget.x,uvria_GFXCAMERA_vPos.y-uvria_GFXCAMERA_vTarget.y,uvria_GFXCAMERA_vPos.z-uvria_GFXCAMERA_vTarget.z};
    uvria_GFXCAMERA_vCamDir=escala_v(d,1.0f/sqrtf((d.x*d.x+d.y*d.y)+d.z*d.z));
    uvria_CXGSVector32 r=cruz(uvria_GFXCAMERA_vUp,uvria_GFXCAMERA_vCamDir);
    uvria_GFXCAMERA_vCamRight=escala_v(r,1.0f/sqrtf(r.z*r.z+(r.x*r.x+r.y*r.y)));
    uvria_GFXCAMERA_vCamUp=cruz(uvria_GFXCAMERA_vCamDir,uvria_GFXCAMERA_vCamRight);
}
