/* Estado do desenho 2D e recorte de tela. */
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(XGS2D_iBlendType) extern int uvria_XGS2D_iBlendType;
UVRIA_JOGO(XGS2D_iVertexShader) extern int uvria_XGS2D_iVertexShader;
UVRIA_JOGO(XGS2D_iPixelShader) extern int uvria_XGS2D_iPixelShader;
UVRIA_JOGO(XGS2D_Platform_pCurTexture) extern uvria_CXGSTexture *uvria_XGS2D_Platform_pCurTexture;
UVRIA_JOGO(XGS_pTex) extern void *uvria_XGS_pTex;
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t,uint32_t);
UVRIA_JOGO(glScissor) extern void uvria_glScissor(int,int,int,int);
UVRIA_JOGO(_Z27XGSGraphics_GetScreenHeightv) extern int uvria_XGSGraphics_GetScreenHeight(void);
UVRIA_JOGO(_ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture) extern uvria_CXGSTexture *uvria_CXGSTextureManager_GetDummyTexture(void *,int);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int,uvria_CXGSTexture *);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffb) extern void uvria_CXGSCamera_SetOrthographic(float,float,bool);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
static int distancia(int a,int b){
    int d=(int)((uint32_t)a-(uint32_t)b);
    return d<0?(int)(0u-(uint32_t)d):d;
}
/* _Z36XGS2D_Platform_DisableScissorTestingv @003762c4 */
void uvria_XGS2D_Platform_DisableScissorTesting(void){
    uvria_glDisable(0xc11);
}
/* _Z35XGS2D_Platform_EnableScissorTestingiiii @00376240
*/
void uvria_XGS2D_Platform_EnableScissorTesting(int x,int y,int x2,int y2){
    uvria_glEnable(0xc11);
    int topo=uvria_XGS_eGraphicsState==5?y:(int)((uint32_t)uvria_XGSGraphics_GetScreenHeight()-(uint32_t)y2);
    uvria_glScissor(x,topo,distancia(x2,x),distancia(y,y2));
}
/* _Z24XGS2D_Platform_SetStatesv @0037601c
*/
void uvria_XGS2D_Platform_SetStates(void){
    uvria_glDisable(0xb71);
    uvria_XGS2D_Platform_pCurTexture=uvria_CXGSTextureManager_GetDummyTexture(uvria_XGS_pTex,0);
    uvria_XGSSetTexture(0,uvria_XGS2D_Platform_pCurTexture);
    uvria_glEnable(0xbe2);
    int mistura=uvria_XGS2D_iBlendType;
    uvria_glEnable(0xbe2);
    uvria_glBlendEquation(0x8006);
    if(mistura==1)uvria_glBlendFunc(1,1);
    else uvria_glBlendFunc(0x302,0x303);
    uvria_XGSSetVertexShader(uvria_XGS2D_iVertexShader,4);
    uvria_XGSSetPixelShader(uvria_XGS2D_iPixelShader);
    uvria_XGSMatrix_SetWorldMatrix(&uvria_matriz_identidade);
    uvria_CXGSCamera_SetOrthographic(0.0f,1.0f,true);
    uvria_CXGSCamera_ApplyCameraSettings();
}
