/* Câmera e testes de visibilidade. Operações vetoriais de ponto
 * flutuante mantêm a ordem usada pela original. */
#include "uvria_pontos.h"
typedef struct {uvria_CXGSVector32 min,max;} uvria_CaixaCamera_2;
typedef struct {uvria_CXGSVector32 centro;float raio,raio2;} uvria_EsferaCamera_2;
typedef struct {uvria_CXGSVector32 apice,direcao;float angulo,inverso_seno,seno2,cosseno2;} uvria_ConeCamera_2;
typedef struct {uvria_CXGSVector32 normal;float d;} uvria_PlanoCamera_2;
typedef struct {uvria_PlanoCamera_2 planos[6];} uvria_FrustumCamera_2;
UVRIA_TAMANHO_FIXO(uvria_EsferaCamera_2,20);
UVRIA_TAMANHO_FIXO(uvria_ConeCamera_2,40);
UVRIA_TAMANHO_FIXO(uvria_FrustumCamera_2,96);
UVRIA_JOGO(_ZN10CXGSCamera14s_tOrientationE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tOrientation;
UVRIA_JOGO(_ZN10CXGSCamera11s_tPositionE) extern uvria_CXGSVector32 uvria_CXGSCamera_s_tPosition;
UVRIA_JOGO(_ZN10CXGSCamera20s_bViewMatrixChangedE) extern bool uvria_CXGSCamera_s_bViewMatrixChanged;
UVRIA_JOGO(_ZN10CXGSCamera26s_bProjectionMatrixChangedE) extern bool uvria_CXGSCamera_s_bProjectionMatrixChanged;
UVRIA_JOGO(_ZN10CXGSCamera12s_fNearPlaneE) extern float uvria_CXGSCamera_s_fNearPlane;
UVRIA_JOGO(_ZN10CXGSCamera11s_fFarPlaneE) extern float uvria_CXGSCamera_s_fFarPlane;
UVRIA_JOGO(_ZN10CXGSCamera14s_fFieldOfViewE) extern float uvria_CXGSCamera_s_fFieldOfView;
UVRIA_JOGO(_ZN10CXGSCamera21s_fPerspectiveXOffsetE) extern float uvria_CXGSCamera_s_fPerspectiveXOffset;
UVRIA_JOGO(_ZN10CXGSCamera21s_fPerspectiveYOffsetE) extern float uvria_CXGSCamera_s_fPerspectiveYOffset;
UVRIA_JOGO(_ZN10CXGSCamera11s_fOrthoTopE) extern float uvria_CXGSCamera_s_fOrthoTop;
UVRIA_JOGO(_ZN10CXGSCamera14s_fOrthoBottomE) extern float uvria_CXGSCamera_s_fOrthoBottom;
UVRIA_JOGO(_ZN10CXGSCamera12s_fOrthoLeftE) extern float uvria_CXGSCamera_s_fOrthoLeft;
UVRIA_JOGO(_ZN10CXGSCamera13s_fOrthoRightE) extern float uvria_CXGSCamera_s_fOrthoRight;
UVRIA_JOGO(_ZN10CXGSCamera13s_bOrthagonalE) extern bool uvria_CXGSCamera_s_bOrthagonal;
UVRIA_JOGO(_ZN10CXGSCamera16s_iViewportWidthE) extern int uvria_CXGSCamera_s_iViewportWidth;
UVRIA_JOGO(_ZN10CXGSCamera17s_iViewportHeightE) extern int uvria_CXGSCamera_s_iViewportHeight;
UVRIA_JOGO(_ZN10CXGSCamera18s_fWidthOverHeightE) extern float uvria_CXGSCamera_s_fWidthOverHeight;
UVRIA_JOGO(_ZN10CXGSCamera24s_tFrustumBoundingSphereE) extern uvria_EsferaCamera_2 uvria_CXGSCamera_s_tFrustumBoundingSphere;
UVRIA_JOGO(_ZN10CXGSCamera22s_tFrustumBoundingConeE) extern uvria_ConeCamera_2 uvria_CXGSCamera_s_tFrustumBoundingCone;
UVRIA_JOGO(_ZN10CXGSCamera10s_tFrustumE) extern uvria_FrustumCamera_2 uvria_CXGSCamera_s_tFrustum;
UVRIA_JOGO(_Z23MakeOrientationMatrix32RK12CXGSVector32PS0_) extern uvria_CXGSMatrix32 uvria_MakeOrientationMatrix32(const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(_Z20MakeIdentityMatrix32v) extern uvria_CXGSMatrix32 uvria_MakeIdentityMatrix32(void);
UVRIA_JOGO(_Z26XGSGraphics_GetScreenWidthv) extern int uvria_XGSGraphics_GetScreenWidth(void);
UVRIA_JOGO(_Z27XGSGraphics_GetScreenHeightv) extern int uvria_XGSGraphics_GetScreenHeight(void);
UVRIA_JOGO(_ZN10CXGSCamera26EvaluateMatricesAndFrustumEv) extern void uvria_CXGSCamera_EvaluateMatricesAndFrustum(void);
UVRIA_JOGO(_ZNK13CXGSFrustum3223IsAABBInFrustum_PreciseERK10CXGSAABB32Pb) extern bool uvria_CXGSFrustum32_IsAABBInFrustum_Precise(const uvria_FrustumCamera_2 *,const uvria_CaixaCamera_2 *,bool *);
UVRIA_JOGO(_ZNK13CXGSFrustum3220IsAABBInFrustum_FastERK10CXGSAABB32Pb) extern bool uvria_CXGSFrustum32_IsAABBInFrustum_Fast(const uvria_FrustumCamera_2 *,const uvria_CaixaCamera_2 *,bool *);
static uvria_CXGSVector32 sub(uvria_CXGSVector32 a,uvria_CXGSVector32 b){return (uvria_CXGSVector32){a.x-b.x,a.y-b.y,a.z-b.z};}
static uvria_CXGSVector32 escala(uvria_CXGSVector32 a,float s){return (uvria_CXGSVector32){a.x*s,a.y*s,a.z*s};}
static float dot(uvria_CXGSVector32 a,uvria_CXGSVector32 b){return (a.x*b.x+a.y*b.y)+a.z*b.z;}
/* _ZN10CXGSCamera10InitialiseEv @0037d24c
*/
void uvria_CXGSCamera_Initialise(void)
{
    uvria_CXGSCamera_s_tPosition=(uvria_CXGSVector32){0};
    uvria_CXGSCamera_s_tOrientation=uvria_MakeIdentityMatrix32();
    uvria_CXGSCamera_s_fFieldOfView=0x1.0c1524p+0f;
    uvria_CXGSCamera_s_fNearPlane=1.0f;uvria_CXGSCamera_s_fFarPlane=1000.0f;
    uvria_CXGSCamera_s_fPerspectiveXOffset=uvria_CXGSCamera_s_fPerspectiveYOffset=0.0f;
    uvria_CXGSCamera_s_bProjectionMatrixChanged=uvria_CXGSCamera_s_bViewMatrixChanged=true;
    uvria_CXGSCamera_s_iViewportWidth=uvria_XGSGraphics_GetScreenWidth();
    uvria_CXGSCamera_s_iViewportHeight=uvria_XGSGraphics_GetScreenHeight();
    uvria_CXGSCamera_s_bOrthagonal=false;
    uvria_CXGSCamera_s_fWidthOverHeight=(float)uvria_CXGSCamera_s_iViewportWidth/(float)uvria_CXGSCamera_s_iViewportHeight;
}
/* _ZN10CXGSCamera6LookAtERK12CXGSVector32PS1_ @0037ded0
 * A contingência sqrtf da original não é possível após norma² > 1e-5.
 * Complementares: coordenada 0.003162277629598975 para igualdade, e
 * 0.01 para distância pequena acima do limiar; 600 iguais em cada,
 * mutantes >= e 0.50001 reprovados.
*/
void uvria_CXGSCamera_LookAt(const uvria_CXGSVector32 *ponto,const uvria_CXGSVector32 *cima)
{
    uvria_CXGSVector32 dir=sub(*ponto,uvria_CXGSCamera_s_tPosition);
    float d2=dot(dir,dir);
    if(d2>0.00001f){
        dir=escala(dir,1.0f/__builtin_sqrtf(d2));
        uvria_CXGSCamera_s_tOrientation=uvria_MakeOrientationMatrix32(&dir,cima);
        uvria_CXGSCamera_s_bViewMatrixChanged=true;
        uvria_CXGSCamera_s_bOrthagonal=false;
    }
}
/* _ZN10CXGSCamera15SetOrthographicEffffff @0037e114
 * Prova complementar FOV 0.5: 600 iguais, mutante que pula zerar reprova.
 * As escritas intermediárias de flags são sobrescritas pelas finais;
 * MakeOrientationMatrix32 só usa os argumentos, não as flags da câmera.
*/
void uvria_CXGSCamera_SetOrthographic_limites(float perto,float longe,float topo,float fundo,float esquerda,float direita)
{
    uvria_CXGSCamera_s_tPosition=(uvria_CXGSVector32){0};
    uvria_CXGSVector32 frente={0,0,1};
    uvria_CXGSCamera_s_bViewMatrixChanged=true;
    uvria_CXGSCamera_s_tOrientation=uvria_MakeOrientationMatrix32(&frente,NULL);
    if(uvria_CXGSCamera_s_fNearPlane!=perto||uvria_CXGSCamera_s_fFarPlane!=longe){
        uvria_CXGSCamera_s_fNearPlane=perto;uvria_CXGSCamera_s_fFarPlane=longe;
        uvria_CXGSCamera_s_bProjectionMatrixChanged=true;
    }
    if(uvria_CXGSCamera_s_fFieldOfView!=0.0f){
        uvria_CXGSCamera_s_fFieldOfView=0.0f;uvria_CXGSCamera_s_bProjectionMatrixChanged=true;
    }
    uvria_CXGSCamera_s_fOrthoTop=topo;uvria_CXGSCamera_s_fOrthoBottom=fundo;
    uvria_CXGSCamera_s_fOrthoLeft=esquerda;uvria_CXGSCamera_s_fOrthoRight=direita;
    uvria_CXGSCamera_s_bProjectionMatrixChanged=uvria_CXGSCamera_s_bViewMatrixChanged=uvria_CXGSCamera_s_bOrthagonal=true;
}
static float dist_eixo(float c,float min,float max)
{
    if(c<min){float d=c-min;return d*d;}
    if(c>max){float d=c-max;return d*d;}
    return 0.0f;
}
static float distancia_caixa2(const uvria_CaixaCamera_2 *caixa)
{
    uvria_CXGSVector32 c=uvria_CXGSCamera_s_tFrustumBoundingSphere.centro;
    float d=dist_eixo(c.x,caixa->min.x,caixa->max.x)+0.0f;
    d+=dist_eixo(c.y,caixa->min.y,caixa->max.y);
    d+=dist_eixo(c.z,caixa->min.z,caixa->max.z);
    return d;
}
/* _ZN10CXGSCamera23IsAABBInFrustum_PreciseERK10CXGSAABB32Pb @0037efd8
*/
bool uvria_CXGSCamera_IsAABBInFrustum_Precise(const uvria_CaixaCamera_2 *caixa,bool *inteira)
{
    uvria_CXGSCamera_EvaluateMatricesAndFrustum();
    if(distancia_caixa2(caixa)<uvria_CXGSCamera_s_tFrustumBoundingSphere.raio2)
        return uvria_CXGSFrustum32_IsAABBInFrustum_Precise(&uvria_CXGSCamera_s_tFrustum,caixa,inteira);
    if(inteira)*inteira=false;
    return false;
}
/* _ZN10CXGSCamera20IsAABBInFrustum_FastERK10CXGSAABB32Pb @0037ecac
*/
bool uvria_CXGSCamera_IsAABBInFrustum_Fast(const uvria_CaixaCamera_2 *caixa,bool *inteira)
{
    uvria_CXGSVector32 p=uvria_CXGSCamera_s_tPosition;
    if(caixa->min.x<=p.x&&p.x<=caixa->max.x&&caixa->min.y<=p.y&&p.y<=caixa->max.y&&caixa->min.z<=p.z&&p.z<=caixa->max.z){
        if(inteira)*inteira=false;
        return true;
    }
    uvria_CXGSCamera_EvaluateMatricesAndFrustum();
    if(distancia_caixa2(caixa)<uvria_CXGSCamera_s_tFrustumBoundingSphere.raio2)
        return uvria_CXGSFrustum32_IsAABBInFrustum_Fast(&uvria_CXGSCamera_s_tFrustum,caixa,inteira);
    if(inteira)*inteira=false;
    return false;
}
/* _ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb @0037ea24
 * Complementares: a esfera que passa apenas nos planos 1..5 e a
 * projeção de 0,25 rejeitam os mutantes de plano inicial e limiar.
 * ASan nativo com frustum de seis planos rejeita o acesso ao sétimo.
*/
bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaCamera_2 *esfera,bool *inteira)
{
    uvria_CXGSCamera_EvaluateMatricesAndFrustum();
    uvria_CXGSVector32 delta=sub(esfera->centro,uvria_CXGSCamera_s_tFrustumBoundingSphere.centro);
    float soma_raios=uvria_CXGSCamera_s_tFrustumBoundingSphere.raio+esfera->raio;
    if(!(dot(delta,delta)<=soma_raios*soma_raios))goto fora;
    const uvria_ConeCamera_2 *cone=&uvria_CXGSCamera_s_tFrustumBoundingCone;
    float recuo=esfera->raio*cone->inverso_seno;
    delta=sub(esfera->centro,sub(cone->apice,escala(cone->direcao,recuo)));
    float proj=dot(cone->direcao,delta);
    if(!(proj>0.0f)||!(proj*proj>=dot(delta,delta)*cone->cosseno2))goto fora;
    delta=sub(esfera->centro,cone->apice);
    proj=dot(cone->direcao,delta);
    if(proj<0.0f){
        float d2=dot(delta,delta);
        if(proj*proj>=d2*cone->seno2&&!(d2<esfera->raio2))goto fora;
    }
    if(inteira)*inteira=true;
    for(size_t i=0;i<sizeof uvria_CXGSCamera_s_tFrustum.planos/sizeof *uvria_CXGSCamera_s_tFrustum.planos;i++){
        const uvria_PlanoCamera_2 *plano=&uvria_CXGSCamera_s_tFrustum.planos[i];
        float d=plano->d+dot(esfera->centro,plano->normal);
        if(d<-esfera->raio)goto fora;
        if(inteira&&d<esfera->raio)*inteira=false;
    }
    return true;
fora:
    if(inteira)*inteira=false;
    return false;
}
