/* Controle do quadro, recorte e sequência de pós-processamento. */
#include "uvria_GFXRENDER.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecificacaoRender *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXRENDER_tScissorRect) extern uvria_RetanguloRender uvria_GFXRENDER_tScissorRect;
UVRIA_JOGO(GFXRENDER_pPostProcess) extern uvria_CGfxPostProcess *uvria_GFXRENDER_pPostProcess;
UVRIA_JOGO(_ZN7CReplay16s_bRecordingXVIDE) extern uint8_t uvria_CReplay_s_bRecordingXVID;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(GFXRENDER_iTargetTime) extern uint32_t uvria_GFXRENDER_iTargetTime;
UVRIA_JOGO(GFXRENDER_bForceRender) extern uint8_t uvria_GFXRENDER_bForceRender;
UVRIA_JOGO(GFXRENDER_bIsDepthPass) extern uint8_t uvria_GFXRENDER_bIsDepthPass;
UVRIA_JOGO(GFXRENDER_bEnableScissor) extern uint8_t uvria_GFXRENDER_bEnableScissor;
UVRIA_JOGO(GFXRENDER_bRenderPlayers) extern uint8_t uvria_GFXRENDER_bRenderPlayers;
UVRIA_JOGO(GFXRENDER_bRenderShadows) extern uint8_t uvria_GFXRENDER_bRenderShadows;
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_ZN15CGfxPostProcessD1Ev) extern uvria_CGfxPostProcess * uvria_CGfxPostProcess_destroi(uvria_CGfxPostProcess *);
UVRIA_JOGO(_Z21GFXRENDER_RenderScenev) extern void uvria_GFXRENDER_RenderScene(void);
UVRIA_JOGO(_Z13GFXSCENE_Initv) extern void uvria_GFXSCENE_Init(void);
UVRIA_JOGO(_Z26GFXCAMERA_OverrideViewportbii) extern void uvria_GFXCAMERA_OverrideViewport(bool,int,int);
UVRIA_JOGO(_Z33XGSGraphics_DepthTextureSupportedv) extern bool uvria_XGSGraphics_DepthTextureSupported(void);
UVRIA_JOGO(_ZN15CGfxPostProcessC1ERK20CGfxPostProcessSetup) extern uvria_CGfxPostProcess * uvria_CGfxPostProcess_cria(uvria_CGfxPostProcess *,const uvria_ConfigPos *);
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float,float);
UVRIA_JOGO(_Z24GFXCAMERA_UpdateMatricesv) extern void uvria_GFXCAMERA_UpdateMatrices(void);
UVRIA_JOGO(_Z19GFXFADE_IsFadingOutv) extern uint8_t uvria_GFXFADE_IsFadingOut(void);
UVRIA_JOGO(_ZN10CGfxPlayer11SkinPlayersEv) extern void uvria_CGfxPlayer_SkinPlayers(void);
UVRIA_JOGO(_Z24GFXBALL_UpdateBallMatrixv) extern void uvria_GFXBALL_UpdateBallMatrix(void);
UVRIA_JOGO(_ZN10CGfxShadow15RenderToTextureEv) extern void uvria_CGfxShadow_RenderToTexture(void);
UVRIA_JOGO(_ZN15CGfxPostProcess12SetDOFValuesEbfff) extern void uvria_CGfxPostProcess_SetDOFValues(uvria_CGfxPostProcess *,bool,float,float,float);
UVRIA_JOGO(_ZN15CGfxPostProcess14SetBloomValuesEff) extern void uvria_CGfxPostProcess_SetBloomValues(uvria_CGfxPostProcess *,float,float);
UVRIA_JOGO(_ZN15CGfxPostProcess12SetFogValuesEbfffj) extern void uvria_CGfxPostProcess_SetFogValues(uvria_CGfxPostProcess *,bool,float,float,float,unsigned);
UVRIA_JOGO(_ZN15CGfxPostProcess9PreRenderEv) extern void uvria_CGfxPostProcess_PreRender(uvria_CGfxPostProcess *);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int,int,int,int);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN15CGfxPostProcess6RenderEv) extern void uvria_CGfxPostProcess_Render(uvria_CGfxPostProcess *);
UVRIA_JOGO(_ZN12CGraphicsHUD6RenderEv) extern void uvria_CGraphicsHUD_Render(void);
UVRIA_JOGO(_ZN6CGFXFX8Render2DEv) extern void uvria_CGFXFX_Render2D(void);
static int coord(float x)
{
    if(x!=x) return 0;
    if(x>=0x1p31f) return INT32_MAX;
    if(x<=-0x1p31f) return INT32_MIN;
    return (int)x;
}
static void tela_inteira(void)
{
    uvria_GFXRENDER_tScissorRect=(uvria_RetanguloRender){0,0,uvria_CContext_s_fHardwareWidth,uvria_CContext_s_fHardwareHeight};
}

/* _Z24GFXRENDER_ResetFrameTimev @0036c85c */
void uvria_GFXRENDER_ResetFrameTime(void)
{
    uvria_GFXRENDER_iTargetTime=(uint32_t)uvria_SYSCORE_GetTick();
}

/* _Z18GFXRENDER_Shutdownv @0036cc68 */
void uvria_GFXRENDER_Shutdown(void)
{
    if(!uvria_GFXRENDER_pPostProcess) return;
    uvria_apaga(uvria_CGfxPostProcess_destroi(uvria_GFXRENDER_pPostProcess));
    uvria_GFXRENDER_pPostProcess=NULL;
}

/* _Z24GFXRENDER_SetForceRenderb @0036ccb4 */
void uvria_GFXRENDER_SetForceRender(bool forcar)
{
    uvria_GFXRENDER_bForceRender=forcar;
}

/* _Z26GFXRENDER_RenderDepthScenev @0036d278 */
void uvria_GFXRENDER_RenderDepthScene(void)
{
    uvria_GFXRENDER_bIsDepthPass=1;
    uvria_GFXRENDER_RenderScene();
    uvria_GFXRENDER_bIsDepthPass=0;
}

/* _Z25GFXRENDER_RenderMainScenev @0036d2ac */
void uvria_GFXRENDER_RenderMainScene(void)
{
    uvria_GFXRENDER_RenderScene();
}

/* _Z19GFXRENDER_UpdateFPSv @0036d4c8 */
void uvria_GFXRENDER_UpdateFPS(void)
{
    return;
}

/* _Z21GFXRENDER_RenderDebugv @0036d4f0 */
void uvria_GFXRENDER_RenderDebug(void)
{
    return;
}

/* _Z14GFXRENDER_Initv @0036ca58
*/
void uvria_GFXRENDER_Init(void)
{
    uvria_GFXSCENE_Init();uvria_GFXCAMERA_OverrideViewport(false,0,0);
    uvria_GFXRENDER_bEnableScissor=0;tela_inteira();
    uvria_ConfigPos config={.largura=uvria_GFXSPEC_pSpecification->largura,.altura=uvria_GFXSPEC_pSpecification->altura,
                          .ganho=0.015f,.limiar=0.25f,.inicio=0.25f,.fim=0.25f,.densidade=0.015f};
    config.profundidade=uvria_XGSGraphics_DepthTextureSupported();
    uvria_CGfxPostProcess *pos=uvria_novo(sizeof *pos,0,0);
    uvria_GFXRENDER_pPostProcess=uvria_CGfxPostProcess_cria(pos,&config);
}

/* _Z23GFXRENDER_EnableScissorbiiii @0036cb70 */
void uvria_GFXRENDER_EnableScissor(bool habilitar,int x,int y,int largura,int altura)
{
    uvria_GFXRENDER_bEnableScissor=habilitar;
    if(!habilitar){tela_inteira();return;}
    float escala=uvria_CContext_s_fHardwareWidth/uvria_CContext_s_fViewportWidth;
    uvria_GFXRENDER_tScissorRect=(uvria_RetanguloRender){x*escala,y*escala,largura*escala,altura*escala};
}

/* _Z19GFXRENDER_PreRenderv @0036d2b0
*/
void uvria_GFXRENDER_PreRender(void)
{
    uvria_GFXCAMERA_ApplyIngameSettings(-1.0f,-1.0f);uvria_GFXCAMERA_UpdateMatrices();
    if(!uvria_GFXFADE_IsFadingOut()){
        if(uvria_GFXRENDER_bRenderPlayers) uvria_CGfxPlayer_SkinPlayers();
        uvria_GFXBALL_UpdateBallMatrix();
    }
    if(uvria_GFXSPEC_pSpecification->sombras && uvria_GFXRENDER_bRenderShadows) uvria_CGfxShadow_RenderToTexture();
    uvria_CGfxPostProcess_SetDOFValues(uvria_GFXRENDER_pPostProcess,false,50.0f,0.05f,0.8f);
    uvria_CGfxPostProcess_SetBloomValues(uvria_GFXRENDER_pPostProcess,0.0f,0.8f);
    uvria_CGfxPostProcess_SetFogValues(uvria_GFXRENDER_pPostProcess,false,70.0f,250.0f,0.4f,0xffa0a0a0u);
    uvria_CGfxPostProcess_PreRender(uvria_GFXRENDER_pPostProcess);
}

/* _Z16GFXRENDER_Renderv @0036d3d8
*/
void uvria_GFXRENDER_Render(void)
{
    if(uvria_GFXRENDER_bEnableScissor){
        uvria_RetanguloRender r=uvria_GFXRENDER_tScissorRect;
        uvria_XGS2D_EnableScissorTesting(coord(r.x),coord(r.y),coord(r.largura),coord(r.altura));
    }
    uvria_CGfxPostProcess_Render(uvria_GFXRENDER_pPostProcess);
    if(uvria_GFXRENDER_bEnableScissor){uvria_XGS2D_DisableScissorTesting();uvria_GFXRENDER_bEnableScissor=0;}
    if(!uvria_CReplay_s_bRecordingXVID) uvria_CGraphicsHUD_Render();
    uvria_CGFXFX_Render2D();
}
