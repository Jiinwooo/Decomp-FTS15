/* Câmera do motor: tudo é estático, só existe uma. */
#include "uvria_pontos.h"

UVRIA_JOGO(_ZN10CXGSCamera14s_tOrientationE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tOrientation;
UVRIA_JOGO(_ZN10CXGSCamera11s_tPositionE) extern uvria_CXGSVector32 uvria_CXGSCamera_s_tPosition;
UVRIA_JOGO(_ZN10CXGSCamera20s_bViewMatrixChangedE) extern bool uvria_CXGSCamera_s_bViewMatrixChanged;
UVRIA_JOGO(_ZN10CXGSCamera26s_bProjectionMatrixChangedE) extern bool uvria_CXGSCamera_s_bProjectionMatrixChanged;
UVRIA_JOGO(_ZN10CXGSCamera12s_fNearPlaneE) extern float uvria_CXGSCamera_s_fNearPlane;
UVRIA_JOGO(_ZN10CXGSCamera11s_fFarPlaneE) extern float uvria_CXGSCamera_s_fFarPlane;
UVRIA_JOGO(_ZN10CXGSCamera14s_fFieldOfViewE) extern float uvria_CXGSCamera_s_fFieldOfView;
UVRIA_JOGO(_Z23MakeOrientationMatrix32RK12CXGSVector32PS0_) extern uvria_CXGSMatrix32 uvria_MakeOrientationMatrix32(const uvria_CXGSVector32 *frente, const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_Z19XGSMatrix_GetColumnRK12CXGSMatrix32i) extern uvria_CXGSVector32 uvria_XGSMatrix_GetColumn(const uvria_CXGSMatrix32 *m, int32_t coluna);

/* _ZN10CXGSCamera8ShutdownEv @0037d524 */
void uvria_CXGSCamera_Shutdown(void)
{
}

/* _ZN10CXGSCamera11SetPositionERK12CXGSVector32 @0037dbb8
*/
void uvria_CXGSCamera_SetPosition(const uvria_CXGSVector32 *onde)
{
    uvria_CXGSCamera_s_tPosition = *onde;
    uvria_CXGSCamera_s_bViewMatrixChanged = true;
}

/* _ZN10CXGSCamera11GetPositionER12CXGSVector32 @0037dbf8
*/
void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *onde)
{
    *onde = uvria_CXGSCamera_s_tPosition;
}

/* _ZN10CXGSCamera12SetDirectionERK12CXGSVector32PS1_ @0037dd1c */
void uvria_CXGSCamera_SetDirection(const uvria_CXGSVector32 *frente, const uvria_CXGSVector32 *cima)
{
    uvria_CXGSCamera_s_tOrientation = uvria_MakeOrientationMatrix32(frente, cima);
    uvria_CXGSCamera_s_bViewMatrixChanged = true;
}

/* _ZN10CXGSCamera19GetForwardDirectionER12CXGSVector32 @0037ddf8
*/
void uvria_CXGSCamera_GetForwardDirection(uvria_CXGSVector32 *direcao)
{
    *direcao = uvria_XGSMatrix_GetColumn(&uvria_CXGSCamera_s_tOrientation, 2);
}

/* _ZN10CXGSCamera14GetUpDirectionER12CXGSVector32 @0037de40
*/
void uvria_CXGSCamera_GetUpDirection(uvria_CXGSVector32 *direcao)
{
    *direcao = uvria_XGSMatrix_GetColumn(&uvria_CXGSCamera_s_tOrientation, 1);
}

/* _ZN10CXGSCamera17GetRightDirectionER12CXGSVector32 @0037de88
*/
void uvria_CXGSCamera_GetRightDirection(uvria_CXGSVector32 *direcao)
{
    *direcao = uvria_XGSMatrix_GetColumn(&uvria_CXGSCamera_s_tOrientation, 0);
}

/* _ZN10CXGSCamera19SetNearAndFarPlanesEff @0037e31c */
void uvria_CXGSCamera_SetNearAndFarPlanes(float perto, float longe)
{
    if (uvria_CXGSCamera_s_fNearPlane == perto && uvria_CXGSCamera_s_fFarPlane == longe) return;
    uvria_CXGSCamera_s_fNearPlane = perto;
    uvria_CXGSCamera_s_fFarPlane = longe;
    uvria_CXGSCamera_s_bProjectionMatrixChanged = true;
}

/* _ZN10CXGSCamera6SetFOVEf @0037e39c */
void uvria_CXGSCamera_SetFOV(float angulo)
{
    if (uvria_CXGSCamera_s_fFieldOfView == angulo) return;
    uvria_CXGSCamera_s_fFieldOfView = angulo;
    uvria_CXGSCamera_s_bProjectionMatrixChanged = true;
}

UVRIA_JOGO(_ZN10CXGSCamera23s_tViewProjectionMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewProjectionMatrix;
UVRIA_JOGO(_ZN10CXGSCamera19s_tProjectionMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tProjectionMatrix;
UVRIA_JOGO(_ZN10CXGSCamera13s_tViewMatrixE) extern uvria_CXGSMatrix32 uvria_CXGSCamera_s_tViewMatrix;
UVRIA_JOGO(_ZN10CXGSCamera11s_fOrthoTopE) extern float uvria_CXGSCamera_s_fOrthoTop;
UVRIA_JOGO(_ZN10CXGSCamera14s_fOrthoBottomE) extern float uvria_CXGSCamera_s_fOrthoBottom;
UVRIA_JOGO(_ZN10CXGSCamera12s_fOrthoLeftE) extern float uvria_CXGSCamera_s_fOrthoLeft;
UVRIA_JOGO(_ZN10CXGSCamera13s_fOrthoRightE) extern float uvria_CXGSCamera_s_fOrthoRight;
UVRIA_JOGO(_ZN10CXGSCamera13s_bOrthagonalE) extern bool uvria_CXGSCamera_s_bOrthagonal;
UVRIA_JOGO(_ZN10CXGSCamera16s_iViewportWidthE) extern int uvria_CXGSCamera_s_iViewportWidth;
UVRIA_JOGO(_ZN10CXGSCamera17s_iViewportHeightE) extern int uvria_CXGSCamera_s_iViewportHeight;
UVRIA_JOGO(_ZN10CXGSCamera18s_fWidthOverHeightE) extern float uvria_CXGSCamera_s_fWidthOverHeight;
UVRIA_JOGO(_ZN10CXGSCamera26EvaluateMatricesAndFrustumEv) extern void uvria_CXGSCamera_EvaluateMatricesAndFrustum(void);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z29XGSMatrix_SetProjectionMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetProjectionMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z23XGSMatrix_SetViewMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetViewMatrix(const uvria_CXGSMatrix32 *);

/* _ZN10CXGSCamera19ApplyCameraSettingsEv @0037d528 */
void uvria_CXGSCamera_ApplyCameraSettings(void)
{
    uvria_CXGSCamera_EvaluateMatricesAndFrustum();
    uvria_MatrixMultiply32(&uvria_CXGSCamera_s_tViewProjectionMatrix,&uvria_CXGSCamera_s_tProjectionMatrix,&uvria_CXGSCamera_s_tViewMatrix);
    uvria_XGSMatrix_SetProjectionMatrix(&uvria_CXGSCamera_s_tProjectionMatrix);
    uvria_XGSMatrix_SetViewMatrix(&uvria_CXGSCamera_s_tViewMatrix);
}


/* _ZN10CXGSCamera16GetOrthoSettingsERfS0_S0_S0_ @0037e7ac */
bool uvria_CXGSCamera_GetOrthoSettings(float *topo,float *fundo,float *esquerda,float *direita)
{
    *topo=uvria_CXGSCamera_s_fOrthoTop; *fundo=uvria_CXGSCamera_s_fOrthoBottom; *esquerda=uvria_CXGSCamera_s_fOrthoLeft; *direita=uvria_CXGSCamera_s_fOrthoRight;
    return uvria_CXGSCamera_s_bOrthagonal;
}


/* _ZN10CXGSCamera11GetViewportERiS0_ @0037e820 */
void uvria_CXGSCamera_GetViewport(int *largura,int *altura)
{
    *largura=uvria_CXGSCamera_s_iViewportWidth; *altura=uvria_CXGSCamera_s_iViewportHeight;
}


/* _ZN10CXGSCamera11SetViewportEiif @0037e858 */
void uvria_CXGSCamera_SetViewport(int largura,int altura,float aspecto)
{
    uvria_CXGSCamera_s_iViewportWidth=largura; uvria_CXGSCamera_s_iViewportHeight=altura;
    uvria_CXGSCamera_s_fWidthOverHeight=aspecto==0.0f ? (float)largura/(float)altura : aspecto;
    uvria_CXGSCamera_s_bViewMatrixChanged=true; uvria_CXGSCamera_s_bProjectionMatrixChanged=true;
}


/* _ZN10CXGSCamera6GetFOVEv @0037e914 */
float uvria_CXGSCamera_GetFOV(void)
{
    return uvria_CXGSCamera_s_fFieldOfView;
}


/* _ZN10CXGSCamera19GetNearAndFarPlanesERfS0_ @0037e934 */
void uvria_CXGSCamera_GetNearAndFarPlanes(float *perto,float *longe)
{
    *perto=uvria_CXGSCamera_s_fNearPlane; *longe=uvria_CXGSCamera_s_fFarPlane;
}

