/* Centro e limites do modelo após aplicar a orientação da seção do estádio. */
#include "uvria_CGfxEnv.h"
#include "uvria_pontos.h"
typedef struct { uint8_t desconhecido_00[0xe4 + UVRIA_PONTEIROS(24)]; uvria_CXGSVector32 minimo,maximo; } uvria_MalhaSecao;
typedef struct { uvria_MalhaSecao *malha; uint8_t desconhecido_04[0x48 + UVRIA_PONTEIROS(4)]; uvria_CXGSVector32 centro; } uvria_TEnvModel;
UVRIA_LAYOUT32(uvria_TEnvModel,centro,0x4c);
UVRIA_LAYOUT32(uvria_MalhaSecao,maximo,0xf0);
UVRIA_JOGO(_ZN7CGfxEnv26ms_tSectionUpgradeAnimInfoE) extern uvria_EnvAnimacao uvria_CGfxEnv_animacoes[8];
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *destino,const uvria_CXGSMatrix32 *a,const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *destino,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *matriz);
static void matriz_secao(uvria_CXGSMatrix32 *m,int secao,bool animar)
{
    float escala=(secao==2||secao==6)?-1.0f:1.0f;
    float angulo=(secao>=3&&secao<=6)?0x1.921fb6p1f:0.0f;
    *m=uvria_MakeScaleMatrix32_eixos(escala,1.0f,1.0f);
    uvria_CXGSMatrix32 giro=uvria_MakeYRotationMatrix32(angulo);
    uvria_MatrixMultiply32(m,&giro,m);
    if(secao<8 && animar) m->m[3][1]=uvria_CGfxEnv_animacoes[secao].deslocamento;
}
static void ordena_eixo(float *menor,float *maior)
{
    if(*menor>*maior){float tmp=*menor;*menor=*maior;*maior=tmp;}
}
/* _ZN9TEnvModel9GetBoundsE15EStadiumSectionR12CXGSVector32S2_b @00169818
*/
void uvria_TEnvModel_GetBounds(const uvria_TEnvModel *este,int secao,uvria_CXGSVector32 *minimo,uvria_CXGSVector32 *maximo,bool animar)
{
    uvria_CXGSMatrix32 m; matriz_secao(&m,secao,animar);
    uvria_VectorMatrixMultiply(minimo,&este->malha->minimo,&m);
    uvria_VectorMatrixMultiply(maximo,&este->malha->maximo,&m);
    ordena_eixo(&minimo->x,&maximo->x);ordena_eixo(&minimo->y,&maximo->y);ordena_eixo(&minimo->z,&maximo->z);
}
/* _ZN9TEnvModel9GetCentreE15EStadiumSectionb @0016a758
*/
uvria_CXGSVector32 uvria_TEnvModel_GetCentre(const uvria_TEnvModel *este,int secao,bool animar)
{
    uvria_CXGSMatrix32 m; uvria_CXGSVector32 centro;
    matriz_secao(&m,secao,animar);
    uvria_VectorMatrixMultiply(&centro,&este->centro,&m);
    return centro;
}
