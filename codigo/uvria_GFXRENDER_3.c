/* Desenho da cena da partida, na ordem em que as partes entram na tela. */
#include "uvria_GFXRENDER.h"
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"
UVRIA_JOGO(GFXRENDER_bRenderSky) extern uint8_t uvria_GFXRENDER_bRenderSky;
UVRIA_JOGO(GFXRENDER_bRenderPitch) extern uint8_t uvria_GFXRENDER_bRenderPitch;
UVRIA_JOGO(GFXRENDER_bRenderStadium) extern uint8_t uvria_GFXRENDER_bRenderStadium;
UVRIA_JOGO(GFXRENDER_bRenderEnv) extern uint8_t uvria_GFXRENDER_bRenderEnv;
UVRIA_JOGO(GFXRENDER_bRenderCameraFlashes) extern uint8_t uvria_GFXRENDER_bRenderCameraFlashes;
UVRIA_JOGO(GFXRENDER_bRenderCornerFlags) extern uint8_t uvria_GFXRENDER_bRenderCornerFlags;
UVRIA_JOGO(GFXRENDER_bRenderStadiumProps) extern uint8_t uvria_GFXRENDER_bRenderStadiumProps;
UVRIA_JOGO(GFXRENDER_bRenderBall) extern uint8_t uvria_GFXRENDER_bRenderBall;
UVRIA_JOGO(GFXRENDER_bRenderPlayerMarkers) extern uint8_t uvria_GFXRENDER_bRenderPlayerMarkers;
UVRIA_JOGO(GFXRENDER_bRenderGoals) extern uint8_t uvria_GFXRENDER_bRenderGoals;
UVRIA_JOGO(GFXRENDER_bRenderOffsideLine) extern uint8_t uvria_GFXRENDER_bRenderOffsideLine;
UVRIA_JOGO(GFXRENDER_bRenderEffects) extern uint8_t uvria_GFXRENDER_bRenderEffects;
UVRIA_JOGO(GFXRENDER_bRenderWeather) extern uint8_t uvria_GFXRENDER_bRenderWeather;
UVRIA_JOGO(GFXRENDER_bRenderLensFlare) extern uint8_t uvria_GFXRENDER_bRenderLensFlare;
UVRIA_JOGO(GFXRENDER_bRenderOther) extern uint8_t uvria_GFXRENDER_bRenderOther;
UVRIA_JOGO(GFXRENDER_bRenderShadows) extern uint8_t uvria_GFXRENDER_bRenderShadows;
UVRIA_JOGO(GFXRENDER_bRenderPlayers) extern uint8_t uvria_GFXRENDER_bRenderPlayers;
UVRIA_JOGO(GFXRENDER_bIsDepthPass) extern uint8_t uvria_GFXRENDER_bIsDepthPass;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecificacaoRender *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(XGS_eGraphicsState) extern int uvria_XGS_eGraphicsState;
UVRIA_JOGO(XGSInternalIdentity) extern uvria_CXGSMatrix32 uvria_XGSInternalIdentity;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool atualiza);
UVRIA_JOGO(_Z24XGSMatrix_SetWorldMatrixRK12CXGSMatrix32) extern void uvria_XGSMatrix_SetWorldMatrix(const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_Z29GFXCAMERA_ApplyIngameSettingsff) extern void uvria_GFXCAMERA_ApplyIngameSettings(float,float);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t recurso);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t recurso);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t teste);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t escreve);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t sentido);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t conta);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t origem, uint32_t destino);
UVRIA_JOGO(glStencilFunc) extern void uvria_glStencilFunc(uint32_t teste, int32_t valor, uint32_t mascara);
UVRIA_JOGO(glStencilMask) extern void uvria_glStencilMask(uint32_t mascara);
UVRIA_JOGO(glStencilOp) extern void uvria_glStencilOp(uint32_t falha, uint32_t falha_fundo, uint32_t passa);
UVRIA_JOGO(_ZN7CGfxSky6RenderEv) extern void uvria_CGfxSky_Render(void);
UVRIA_JOGO(_ZN9CGfxPitch6RenderEv) extern void uvria_CGfxPitch_Render(void);
UVRIA_JOGO(_ZN10CGfxShadow20RenderStencilShadowsEv) extern void uvria_CGfxShadow_RenderStencilShadows(void);
UVRIA_JOGO(_ZN10CGfxShadow16RenderAllShadowsEv) extern void uvria_CGfxShadow_RenderAllShadows(void);
UVRIA_JOGO(_ZN7CGfxEnv6RenderEb) extern void uvria_CGfxEnv_Render(bool transparente);
UVRIA_JOGO(_ZN10CGfxGravel6RenderEv) extern void uvria_CGfxGravel_Render(void);
UVRIA_JOGO(_ZN9CGfxCrowd6RenderEv) extern void uvria_CGfxCrowd_Render(void);
UVRIA_JOGO(_ZN19CGfxGiantCrowdFlags6RenderEv) extern void uvria_CGfxGiantCrowdFlags_Render(void);
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags6RenderEv) extern void uvria_CGfxGiantPitchFlags_Render(void);
UVRIA_JOGO(_ZN15CGfxFloodLights6RenderEv) extern void uvria_CGfxFloodLights_Render(void);
UVRIA_JOGO(_ZN11CGfxAdboard6RenderEv) extern void uvria_CGfxAdboard_Render(void);
UVRIA_JOGO(_ZN17CGfxCameraFlashes6RenderEv) extern void uvria_CGfxCameraFlashes_Render(void);
UVRIA_JOGO(_ZN14CGfxCornerFlag6RenderEv) extern void uvria_CGfxCornerFlag_Render(void);
UVRIA_JOGO(_ZN16CGfxStadiumProps6RenderEv) extern void uvria_CGfxStadiumProps_Render(void);
UVRIA_JOGO(_ZN10CGfxPlayer13RenderPlayersEv) extern void uvria_CGfxPlayer_RenderPlayers(void);
UVRIA_JOGO(_Z14GFXBALL_Renderv) extern void uvria_GFXBALL_Render(void);
UVRIA_JOGO(_Z34GFXAID_PlayerDirectionMarkerRenderv) extern void uvria_GFXAID_PlayerDirectionMarkerRender(void);
UVRIA_JOGO(_Z26GFXAID_MoveIndicatorRenderv) extern void uvria_GFXAID_MoveIndicatorRender(void);
UVRIA_JOGO(_Z22GFXNET_GoalFrameRenderi) extern void uvria_GFXNET_GoalFrameRender(int lado);
UVRIA_JOGO(_Z13GFXNET_Renderv) extern void uvria_GFXNET_Render(void);
UVRIA_JOGO(_Z24GFXAID_OffsideLineRenderv) extern void uvria_GFXAID_OffsideLineRender(void);
UVRIA_JOGO(_ZN7CGfxNIS6RenderEv) extern void uvria_CGfxNIS_Render(void);
UVRIA_JOGO(_ZN6CGFXFX6RenderEv) extern void uvria_CGFXFX_Render(void);
UVRIA_JOGO(_ZN17CGFXPrecipitation6RenderEv) extern void uvria_CGFXPrecipitation_Render(void);
UVRIA_JOGO(_ZN13CGFXLensFlare6RenderEv) extern void uvria_CGFXLensFlare_Render(void);
UVRIA_JOGO(_Z22GFXUTIL_RenderLightDirv) extern void uvria_GFXUTIL_RenderLightDir(void);

static void estado_inicial(void)
{
    uvria_glEnable(0xb71);                  /* profundidade */
    uvria_glDepthFunc(0x203);
    uvria_glDepthMask(1);
    uvria_glEnable(0xb44);                  /* recorte das faces de trás; o reflexo inverte o sentido */
    uvria_glFrontFace(uvria_XGS_eGraphicsState == 5 ? 0x901 : 0x900);
    uvria_glEnable(0xbe2);                  /* transparência */
    uvria_glBlendEquation(0x8006);
    uvria_glBlendFunc(0x302, 0x303);
    uvria_XGSMatrix_SetWorldMatrix(&uvria_XGSInternalIdentity);
}
static void sombras(void)
{
    if (uvria_GFXSPEC_pSpecification->sombras && uvria_GFXRENDER_bRenderShadows && !uvria_GFXRENDER_bIsDepthPass) uvria_CGfxShadow_RenderStencilShadows();
    if (!uvria_GFXRENDER_bRenderShadows || uvria_GFXRENDER_bIsDepthPass || uvria_GFXSPEC_pSpecification->sombras) return;
    uvria_glStencilFunc(0x204, 1, 0xff);    /* cada ponto do gramado escurece uma vez só */
    uvria_glEnable(0xb90);
    uvria_glStencilMask(1);
    uvria_glStencilOp(0x1e00, 0x1e00, 0x1e01);
    uvria_CGfxShadow_RenderAllShadows();
    uvria_glDisable(0xb90);
    uvria_glStencilMask(0);
    uvria_GFXCAMERA_ApplyIngameSettings(-1.0f, -1.0f);
}
static void estadio(int32_t modo)
{
    if (!uvria_GFXRENDER_bRenderStadium) return;
    uvria_CGfxEnv_Render(false);
    if (!uvria_GFXRENDER_bRenderStadium) return;
    uvria_CGfxGravel_Render();
    if (modo != UVRIA_MODO_TREINO && uvria_GFXRENDER_bRenderStadium) {
        uvria_CGfxCrowd_Render();
        uvria_CGfxGiantCrowdFlags_Render();
        uvria_CGfxGiantPitchFlags_Render();
    }
    if (uvria_GFXRENDER_bRenderStadium && !uvria_GFXRENDER_bIsDepthPass) uvria_CGfxFloodLights_Render();
}

/* _Z21GFXRENDER_RenderScenev @0036ccd4
*/
void uvria_GFXRENDER_RenderScene(void)
{
    int32_t modo = uvria_CMatchSetup_ms_tInfo.modo;
    bool parado = uvria_CGameLoop_IsPaused(), parado_efeitos = uvria_CGameLoop_IsPaused();
    uvria_GFXSCENE_Apply(true);
    estado_inicial();
    uvria_GFXCAMERA_ApplyIngameSettings(800.0f, -1.0f);
    if (uvria_GFXRENDER_bRenderSky) uvria_CGfxSky_Render();
    uvria_GFXCAMERA_ApplyIngameSettings(-1.0f, -1.0f);
    if (uvria_GFXRENDER_bRenderPitch) uvria_CGfxPitch_Render();
    sombras();
    estadio(modo);
    if (uvria_GFXRENDER_bRenderEnv) uvria_CGfxAdboard_Render();
    if (!uvria_GFXRENDER_bIsDepthPass && uvria_GFXRENDER_bRenderCameraFlashes && !parado) uvria_CGfxCameraFlashes_Render();
    if (uvria_GFXRENDER_bRenderCornerFlags) uvria_CGfxCornerFlag_Render();
    if (uvria_GFXRENDER_bRenderStadiumProps) uvria_CGfxStadiumProps_Render();
    if (uvria_GFXRENDER_bRenderPlayers) uvria_CGfxPlayer_RenderPlayers();
    if (uvria_GFXRENDER_bRenderBall) uvria_GFXBALL_Render();
    if (uvria_GFXRENDER_bRenderPlayerMarkers) {
        uvria_GFXAID_PlayerDirectionMarkerRender();
        uvria_GFXAID_MoveIndicatorRender();
    }
    if (uvria_GFXRENDER_bRenderGoals) {
        uvria_GFXNET_GoalFrameRender(0);
        uvria_GFXNET_GoalFrameRender(1);
        if (!uvria_GFXRENDER_bIsDepthPass) uvria_GFXNET_Render();
    }
    if (uvria_GFXRENDER_bRenderOffsideLine && !uvria_GFXRENDER_bIsDepthPass) uvria_GFXAID_OffsideLineRender();
    if (uvria_GFXRENDER_bRenderPlayers) uvria_CGfxNIS_Render();
    if (!uvria_GFXRENDER_bIsDepthPass && uvria_GFXRENDER_bRenderEffects && !parado_efeitos) uvria_CGFXFX_Render();
    if (uvria_GFXRENDER_bRenderWeather && !uvria_GFXRENDER_bIsDepthPass) uvria_CGFXPrecipitation_Render();
    if (uvria_GFXRENDER_bRenderLensFlare && !uvria_GFXRENDER_bIsDepthPass) uvria_CGFXLensFlare_Render();
    if (uvria_GFXRENDER_bRenderOther && !uvria_GFXRENDER_bIsDepthPass) uvria_GFXUTIL_RenderLightDir();
}
