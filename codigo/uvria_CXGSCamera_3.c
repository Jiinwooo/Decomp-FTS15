/* Câmera do motor: projeção reta e cálculo das matrizes, do volume visível e dos limites dele. */
#include "uvria_pontos.h"
typedef struct { uvria_CXGSVector32 centro; float raio, raio2; } uvria_EsferaCamera_3;
typedef struct { uvria_CXGSVector32 apice, direcao; float angulo, inverso_seno, seno2, cosseno2; } uvria_ConeCamera_3;
typedef struct { uvria_CXGSVector32 normal; float d; } uvria_PlanoCamera_3;
typedef struct { uvria_PlanoCamera_3 planos[6]; } uvria_FrustumCamera_3;
UVRIA_LAYOUT_FIXO(uvria_ConeCamera_3, cosseno2, 0x24);
UVRIA_TAMANHO_FIXO(uvria_EsferaCamera_3, 20);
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
UVRIA_JOGO(_ZN10CXGSCamera24s_tFrustumBoundingSphereE) extern uvria_EsferaCamera_3 uvria_CXGSCamera_s_tFrustumBoundingSphere;
UVRIA_JOGO(_ZN10CXGSCamera22s_tFrustumBoundingConeE) extern uvria_ConeCamera_3 uvria_CXGSCamera_s_tFrustumBoundingCone;
UVRIA_JOGO(_ZN10CXGSCamera10s_tFrustumE) extern uvria_FrustumCamera_3 uvria_CXGSCamera_s_tFrustum;
UVRIA_JOGO(_Z23MakeOrientationMatrix32RK12CXGSVector32PS0_) extern uvria_CXGSMatrix32 uvria_MakeOrientationMatrix32(const uvria_CXGSVector32 *,const uvria_CXGSVector32 *);
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(_ZN10CXGSCamera19s_tProjectionMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tProjectionMatrix;
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_Z22MakeProjectionMatrix32ffffff) extern uvria_CXGSMatrix32 uvria_MakeProjectionMatrix32(float angulo, float aspecto, float perto, float longe, float desloc_x, float desloc_y);
UVRIA_JOGO(_Z27MakeProjectionMatrixOrtho32ffffff) extern uvria_CXGSMatrix32 uvria_MakeProjectionMatrixOrtho32(float esq, float dir, float baixo, float cima, float perto, float longe);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN13CXGSFrustum3210SetFrustumERK12CXGSMatrix32) extern void uvria_CXGSFrustum32_SetFrustum(uvria_FrustumCamera_3 *este, const uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_Z19XGSMatrix_GetColumnRK12CXGSMatrix32i) extern uvria_CXGSVector32 uvria_XGSMatrix_GetColumn(const uvria_CXGSMatrix32 *m, int32_t coluna);
extern float tanf(float); extern float sinf(float); extern float cosf(float); extern float atanf(float); extern float sqrtf(float);
#pragma STDC FP_CONTRACT OFF

/* _ZN10CXGSCamera15SetOrthographicEffb @0037e3f4
*/
void uvria_CXGSCamera_SetOrthographic(float perto, float longe, bool em_pixels)
{
    float direita = 1.0f, baixo = 1.0f;
    if (em_pixels) {
        direita = (float)uvria_CXGSCamera_s_iViewportWidth;
        baixo = (float)uvria_CXGSCamera_s_iViewportHeight;
    }
    uvria_CXGSCamera_s_tPosition = (uvria_CXGSVector32){0.0f, 0.0f, 0.0f};
    uvria_CXGSCamera_s_bViewMatrixChanged = true;
    uvria_CXGSVector32 frente = {0.0f, 0.0f, 1.0f};
    uvria_CXGSCamera_s_tOrientation = uvria_MakeOrientationMatrix32(&frente, NULL);
    uvria_CXGSCamera_s_bViewMatrixChanged = true;
    if (uvria_CXGSCamera_s_fNearPlane != perto || uvria_CXGSCamera_s_fFarPlane != longe) {
        uvria_CXGSCamera_s_fNearPlane = perto;
        uvria_CXGSCamera_s_fFarPlane = longe;
        uvria_CXGSCamera_s_bProjectionMatrixChanged = true;
    }
    if (uvria_CXGSCamera_s_fFieldOfView != 0.0f) {
        uvria_CXGSCamera_s_fFieldOfView = 0.0f;
        uvria_CXGSCamera_s_bProjectionMatrixChanged = true;
    }
    uvria_CXGSCamera_s_fOrthoTop = 0.0f;
    uvria_CXGSCamera_s_fOrthoLeft = 0.0f;
    uvria_CXGSCamera_s_fOrthoRight = direita;
    uvria_CXGSCamera_s_fOrthoBottom = baixo;
    uvria_CXGSCamera_s_bProjectionMatrixChanged = true;
    uvria_CXGSCamera_s_bViewMatrixChanged = true;
    uvria_CXGSCamera_s_bOrthagonal = true;
}

/* No estado gráfico 5 (desenho em textura) a imagem sai de cabeça para baixo: a projeção troca o sinal da vertical. */
static inline uvria_CXGSMatrix32 projecao(void)
{
    bool invertida = uvria_XGS_eGraphicsState == 5;
    if (uvria_CXGSCamera_s_fFieldOfView == 0.0f) {
        float primeiro = invertida ? uvria_CXGSCamera_s_fOrthoTop : uvria_CXGSCamera_s_fOrthoBottom;
        float segundo = invertida ? uvria_CXGSCamera_s_fOrthoBottom : uvria_CXGSCamera_s_fOrthoTop;
        return uvria_MakeProjectionMatrixOrtho32(uvria_CXGSCamera_s_fOrthoLeft, uvria_CXGSCamera_s_fOrthoRight, primeiro, segundo,
                                                 uvria_CXGSCamera_s_fNearPlane, uvria_CXGSCamera_s_fFarPlane);
    }
    uvria_CXGSMatrix32 m = uvria_MakeProjectionMatrix32(uvria_CXGSCamera_s_fFieldOfView, uvria_CXGSCamera_s_fWidthOverHeight,
                                                        uvria_CXGSCamera_s_fNearPlane, uvria_CXGSCamera_s_fFarPlane,
                                                        uvria_CXGSCamera_s_fPerspectiveXOffset, -uvria_CXGSCamera_s_fPerspectiveYOffset);
    if (invertida) for (int i = 0; i < 3; i++) m.m[i][1] = -m.m[i][1];
    return m;
}

/* _ZN10CXGSCamera26EvaluateMatricesAndFrustumEv @0037d580
*/
void uvria_CXGSCamera_EvaluateMatricesAndFrustum(void)
{
    if (!uvria_CXGSCamera_s_bProjectionMatrixChanged && !uvria_CXGSCamera_s_bViewMatrixChanged) return;
    if (uvria_CXGSCamera_s_bProjectionMatrixChanged) {
        uvria_CXGSCamera_s_tProjectionMatrix = projecao();
        uvria_CXGSCamera_s_bProjectionMatrixChanged = false;
    }
    if (uvria_CXGSCamera_s_bViewMatrixChanged) {
        uvria_CXGSMatrix32 *vista = &uvria_CXGSCamera_s_tViewMatrix;
        *vista = uvria_CXGSCamera_s_tOrientation;
        uvria_CXGSVector32 posicao;
        uvria_VectorMatrixMultiply(&posicao, &uvria_CXGSCamera_s_tPosition, &uvria_CXGSCamera_s_tOrientation);
        vista->m[3][0] = -posicao.x;
        vista->m[3][1] = -posicao.y;
        for (int i = 0; i < 3; i++) vista->m[i][2] = -vista->m[i][2];
        vista->m[3][2] = posicao.z;
        uvria_CXGSCamera_s_bViewMatrixChanged = false;
    }
    uvria_CXGSMatrix32 combinada;
    uvria_MatrixMultiply32(&combinada, &uvria_CXGSCamera_s_tProjectionMatrix, &uvria_CXGSCamera_s_tViewMatrix);
    uvria_CXGSFrustum32_SetFrustum(&uvria_CXGSCamera_s_tFrustum, &combinada);

    /* Esfera em volta do volume visível: centro no meio da profundidade. */
    float fundo = uvria_CXGSCamera_s_fFarPlane - uvria_CXGSCamera_s_fNearPlane;
    float altura = fundo * tanf(uvria_CXGSCamera_s_fFieldOfView * 0.5f);
    float metade = fundo * 0.5f;
    float largura = altura / uvria_CXGSCamera_s_fWidthOverHeight;
    float resto = fundo - (metade + uvria_CXGSCamera_s_fNearPlane);
    float raio = sqrtf((altura * altura + largura * largura) + resto * resto);
    uvria_CXGSVector32 direcao = uvria_XGSMatrix_GetColumn(&uvria_CXGSCamera_s_tOrientation, 2);
    float distancia = metade + uvria_CXGSCamera_s_fNearPlane;
    uvria_CXGSVector32 posicao = uvria_CXGSCamera_s_tPosition;
    uvria_CXGSCamera_s_tFrustumBoundingSphere.centro = (uvria_CXGSVector32){
        posicao.x + direcao.x * distancia, posicao.y + direcao.y * distancia, direcao.z * distancia + posicao.z};
    uvria_CXGSCamera_s_tFrustumBoundingSphere.raio = raio;
    uvria_CXGSCamera_s_tFrustumBoundingSphere.raio2 = raio * raio;

    /* Cone em volta da vista: ângulo até o canto da tela. */
    float tangente = tanf(uvria_CXGSCamera_s_fFieldOfView * 0.5f);
    int32_t meia_altura = uvria_CXGSCamera_s_iViewportHeight >> 1, meia_largura = uvria_CXGSCamera_s_iViewportWidth >> 1;
    float plano = (float)meia_altura / tangente;
    float canto = sqrtf((float)(meia_largura * meia_largura) + (float)(meia_altura * meia_altura));
    float angulo = atanf(canto / plano);
    uvria_ConeCamera_3 *cone = &uvria_CXGSCamera_s_tFrustumBoundingCone;
    cone->apice = uvria_CXGSCamera_s_tPosition;
    cone->direcao = direcao;
    cone->angulo = angulo;
    float seno = sinf(angulo);
    cone->inverso_seno = 1.0f / seno;
    cone->seno2 = seno * seno;
    float cosseno = cosf(cone->angulo);
    cone->cosseno2 = cosseno * cosseno;
}
