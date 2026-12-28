/* Modo Editar: o jogador em 3D que gira na tela vestindo o uniforme. */
#include "uvria_CFEComponent.h"
#include "uvria_CGfxCharacter.h"
#include "uvria_CPlayer.h"
#include "uvria_CXGSRenderToTexture.h"
#include "uvria_CXGSTextureManager.h"
#include "uvria_CXGSMaterialManager.h"
#include "uvria_XGS2D.h"

typedef struct { uvria_CFEComponent peca; } uvria_CFEEditKit;
enum { VISTA_GIRANDO, VISTA_DE_COSTAS };                                    /* s_eViewMode */
enum { UVRIA_GL_DEPTH_TEST = 0xb71, UVRIA_GL_LEQUAL = 0x203 };
#define UM_QUARTO 1.5707964f
#define TRES_QUARTOS 4.712389f
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x, float y, float largura, float altura, uint32_t cor, float angulo, float cx, float cy);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_Z15XMATH_WrapFloatfff) extern float uvria_XMATH_WrapFloat(float v, float inicio, float fim);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *destino, const uvria_CXGSMatrix32 *a, const uvria_CXGSMatrix32 *b);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTextureP16CXGS2D_TextureUVt) extern void uvria_XGS2D_SetTexture_uv(uvria_CXGSTexture *textura, uvria_UV2D *recorte, uint16_t opcoes);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float x, float y, float z);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_ZN10CXGSCamera11SetPositionERK12CXGSVector32) extern void uvria_CXGSCamera_SetPosition(const uvria_CXGSVector32 *posicao);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int32_t largura, int32_t altura, float aspecto);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN10CXGSCamera19SetNearAndFarPlanesEff) extern void uvria_CXGSCamera_SetNearAndFarPlanes(float perto, float longe);
UVRIA_JOGO(_ZN10CXGSCamera6LookAtERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_LookAt(const uvria_CXGSVector32 *alvo, const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera6SetFOVEf) extern void uvria_CXGSCamera_SetFOV(float abertura);
UVRIA_JOGO(_ZN13CGfxCharacter10SkinModelsEv) extern void uvria_CGfxCharacter_SkinModels(uvria_CGfxCharacter *este);
UVRIA_JOGO(_ZN13CGfxCharacter14UpdateMatricesEP12CXGSMatrix32) extern void uvria_CGfxCharacter_UpdateMatrices(uvria_CGfxCharacter *este, uvria_CXGSMatrix32 *matriz);
UVRIA_JOGO(_ZN13CGfxCharacter15UpdateAnimationEb) extern bool uvria_CGfxCharacter_UpdateAnimation(uvria_CGfxCharacter *este, bool anima);
UVRIA_JOGO(_ZN13CGfxCharacter6RenderER12CXGSMatrix32i) extern void uvria_CGfxCharacter_Render(uvria_CGfxCharacter *este, const uvria_CXGSMatrix32 *camera, int32_t passada);
UVRIA_JOGO(_ZN13CGfxCharacterD1Ev) extern uvria_CGfxCharacter *uvria_CGfxCharacter_destroi(uvria_CGfxCharacter *este);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *gerente, int32_t indice, bool imediato);
UVRIA_JOGO(_ZN19CXGSRenderToTextureD1Ev) extern uvria_AlvoTextura *uvria_CXGSRenderToTexture_destroi(uvria_AlvoTextura *este);
UVRIA_JOGO(_ZN7CPlayer8UpdateFEEv) extern void uvria_CPlayer_UpdateFE(uvria_CPlayer *este);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(XGS_pMtlL) extern uvria_CXGSMaterialManager *uvria_XGS_pMtlL;
UVRIA_JOGO(_ZN19CXGSMaterialManager19SetMaterialCallbackEPFjtP12CXGSMaterialPvES2_PFvtS1_S2_ES2_) extern void uvria_CXGSMaterialManager_SetMaterialCallback(uvria_CXGSMaterialManager *este, uvria_MatPreparar preparar, void *a, uvria_MatNotificar restaurar, void *b);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t recurso);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t funcao);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t escreve);
UVRIA_JOGO(_ZTV10CFEEditKit) extern const void *const uvria_vt_CFEEditKit[];
UVRIA_JOGO(_ZN10CFEEditKit9s_bActiveE) extern bool uvria_CFEEditKit_s_bActive;
UVRIA_JOGO(_ZN10CFEEditKit12s_pCharacterE) extern uvria_CGfxCharacter *uvria_CFEEditKit_s_pCharacter;
UVRIA_JOGO(_ZN10CFEEditKit9s_pPlayerE) extern uvria_CPlayer *uvria_CFEEditKit_s_pPlayer;
UVRIA_JOGO(_ZN10CFEEditKit14s_ePlayerStateE) extern int32_t uvria_CFEEditKit_s_ePlayerState;
UVRIA_JOGO(_ZN10CFEEditKit22s_p3DModelRenderTargetE) extern uvria_AlvoTextura *uvria_CFEEditKit_s_p3DModelRenderTarget[2];
UVRIA_JOGO(_ZN10CFEEditKit17s_p3DModelTextureE) extern uvria_CXGSTexture *uvria_CFEEditKit_s_p3DModelTexture[2];    /* casa e fora */
UVRIA_JOGO(_ZN10CFEEditKit12s_iKitTexIDsE) extern int32_t uvria_CFEEditKit_s_iKitTexIDs[2];
UVRIA_JOGO(_ZN10CFEEditKit7s_bHomeE) extern bool uvria_CFEEditKit_s_bHome;
UVRIA_JOGO(_ZN10CFEEditKit4s_fWE) extern float uvria_CFEEditKit_s_fW;
UVRIA_JOGO(_ZN10CFEEditKit4s_fHE) extern float uvria_CFEEditKit_s_fH;
UVRIA_JOGO(_ZN10CFEEditKit8s_fScaleE) extern float uvria_CFEEditKit_s_fScale;
UVRIA_JOGO(_ZN10CFEEditKit7s_fYRotE) extern float uvria_CFEEditKit_s_fYRot;
UVRIA_JOGO(_ZN10CFEEditKit11s_eViewModeE) extern int32_t uvria_CFEEditKit_s_eViewMode;
UVRIA_JOGO(_ZN10CFEEditKit9s_mMatrixE) extern uvria_CXGSMatrix32 uvria_CFEEditKit_s_mMatrix;

static void solta_uniforme(int32_t *textura)
{
    if (*textura != -1) uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex, *textura, false);
    *textura = -1;
}

/* _ZN10CFEEditKitD1Ev @001e0e60 : defeito da original: s_pCharacter continua apontando para o personagem já apagado, e o jogador só é esquecido, não apagado
*/
uvria_CFEEditKit *uvria_CFEEditKit_destroi(uvria_CFEEditKit *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEEditKit + 2);
    uvria_CFEEditKit_s_bActive = false;
    if (uvria_CFEEditKit_s_pCharacter) uvria_apaga(uvria_CGfxCharacter_destroi(uvria_CFEEditKit_s_pCharacter));
    if (uvria_CFEEditKit_s_pPlayer) uvria_CFEEditKit_s_pPlayer = NULL;
    for (int i = 0; i < 2; ++i) {
        if (!uvria_CFEEditKit_s_p3DModelRenderTarget[i]) continue;
        uvria_apaga(uvria_CXGSRenderToTexture_destroi(uvria_CFEEditKit_s_p3DModelRenderTarget[i]));
        uvria_CFEEditKit_s_p3DModelRenderTarget[i] = NULL;
    }
    solta_uniforme(&uvria_CFEEditKit_s_iKitTexIDs[0]);
    solta_uniforme(&uvria_CFEEditKit_s_iKitTexIDs[1]);
    uvria_CFEComponent_destroi(&este->peca);
    return este;
}

/* _ZN10CFEEditKitD0Ev @001e1020 */
void uvria_CFEEditKit_destroi_e_apaga(uvria_CFEEditKit *este)
{
    uvria_apaga(uvria_CFEEditKit_destroi(este));
}

void uvria_CFEEditKit_RenderPlayer(bool primeiro, bool na_textura);

/* _ZN10CFEEditKit6RenderEv @001e1030 : com a tela parada desenha o modelo; durante a troca de tela, a imagem dele já pronta
*/
void uvria_CFEEditKit_Render(uvria_CFEEditKit *este)
{
    if (!uvria_CFEComponent_IsOnScreen(&este->peca)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    float alfa = uvria_CFEComponent_s_fAlpha_General;
    if (uvria_CGfxCharacter_UpdateAnimation(uvria_CFEEditKit_s_pCharacter, true))
        uvria_CGfxCharacter_UpdateMatrices(uvria_CFEEditKit_s_pCharacter, &uvria_CFEEditKit_s_mMatrix);
    if (uvria_CFEComponent_s_fTransitionTime == 0.0f) {
        uvria_CFEEditKit_RenderPlayer(false, false);
        return;
    }
    uvria_UV2D recorte = { 0.0f, 0.0f, uvria_CFEEditKit_s_fW, uvria_CFEEditKit_s_fH };
    uvria_CXGSTexture *textura = uvria_CFEEditKit_s_p3DModelTexture[!uvria_CFEEditKit_s_bHome];
    if (!textura) return;
    uint32_t cor = (uint32_t)(int32_t)(alfa * 255.0f) << 24 | 0xffffff;
    uvria_XGS2D_SetTexture_uv(textura, &recorte, 0);
    float x = uvria_CFEComponent_GetDrawX(&este->peca);
    float y = uvria_CFEComponent_GetDrawY(&este->peca);
    float largura = uvria_CFEComponent_GetDrawW(&este->peca);
    float altura = uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_XGS2D_DrawTexturedRect(x, y, largura, altura, cor, 0.0f, -999999.0f, -999999.0f);
}

/* girando dá voltas sem parar; de costas, chega aos poucos em três quartos de volta pelo lado mais perto */
static void gira(void)
{
    float angulo = uvria_CFEEditKit_s_fYRot;
    if (uvria_CFEEditKit_s_eViewMode == VISTA_DE_COSTAS) {
        if (angulo <= UM_QUARTO || angulo > TRES_QUARTOS)
            uvria_CFEEditKit_s_fYRot = (angulo + UM_QUARTO - TRES_QUARTOS) * 15.0f * 0.0625f + TRES_QUARTOS - UM_QUARTO;
        else
            uvria_CFEEditKit_s_fYRot = angulo + (TRES_QUARTOS - angulo) * 0.0625f;
    } else if (uvria_CFEEditKit_s_eViewMode == VISTA_GIRANDO) {
        uvria_CFEEditKit_s_fYRot = uvria_XMATH_WrapFloat(angulo + 0.01f, 0.0f, 6.2831855f);
    }
}

/* _ZN10CFEEditKit12RenderPlayerEbb @001e1240 : na_textura põe o jogador no meio da imagem que vai ser guardada; o primeiro parâmetro não é usado
*/
void uvria_CFEEditKit_RenderPlayer(bool primeiro, bool na_textura)
{
    (void)primeiro;
    if (na_textura) uvria_CXGSCamera_SetViewport((int32_t)uvria_CFEEditKit_s_fW, (int32_t)uvria_CFEEditKit_s_fH, 0.0f);
    else uvria_CXGSCamera_SetViewport((int32_t)uvria_CContext_s_fViewportWidth, (int32_t)uvria_CContext_s_fViewportHeight, 0.0f);
    float escala = uvria_CFEEditKit_s_fScale;
    uvria_glEnable(UVRIA_GL_DEPTH_TEST);
    uvria_glDepthFunc(UVRIA_GL_LEQUAL);
    uvria_glDepthMask(1);
    uvria_CFEEditKit_s_mMatrix = uvria_MakeYRotationMatrix32(uvria_CFEEditKit_s_fYRot);
    uvria_CXGSMatrix32 tamanho = uvria_MakeScaleMatrix32_eixos(escala, escala, escala);
    uvria_MatrixMultiply32(&uvria_CFEEditKit_s_mMatrix, &uvria_CFEEditKit_s_mMatrix, &tamanho);
    gira();
    uvria_CFEEditKit_s_mMatrix.m[3][0] = na_textura ? uvria_CFEEditKit_s_fW * 0.5f : 0.0f;
    uvria_CFEEditKit_s_mMatrix.m[3][1] = na_textura ? uvria_CFEEditKit_s_fH : -82.0f;
    uvria_CFEEditKit_s_mMatrix.m[3][2] = 0.0f;
    uvria_CXGSVector32 posicao = { 3.7154681e-5f, 0.0f, 425.0f }, alvo = { 0.0f, 0.0f, 0.0f }, cima = { 0.0f, 1.0f, 0.0f };
    uvria_CXGSCamera_SetPosition(&posicao);
    uvria_CXGSCamera_LookAt(&alvo, &cima);
    uvria_CXGSCamera_SetFOV(0.7853982f);
    uvria_CXGSCamera_SetNearAndFarPlanes(1.0f, 500.0f);
    uvria_CXGSCamera_ApplyCameraSettings();
    uvria_CGfxCharacter_SkinModels(uvria_CFEEditKit_s_pCharacter);
    uvria_CGfxCharacter_Render(uvria_CFEEditKit_s_pCharacter, &uvria_matriz_identidade, 0);
    uvria_CXGSMaterialManager_SetMaterialCallback(uvria_XGS_pMtlL, NULL, NULL, NULL, NULL);
}

/* _ZN10CFEEditKit7ProcessEv @001e15b8 : anima o jogador em dobro
*/
void uvria_CFEEditKit_Process(uvria_CFEEditKit *este)
{
    uvria_CPlayer_UpdateFE(uvria_CFEEditKit_s_pPlayer);
    uvria_CPlayer_UpdateFE(uvria_CFEEditKit_s_pPlayer);
    if (uvria_CFEEditKit_s_pPlayer->estado == 0 && uvria_CFEEditKit_s_pPlayer->animacao == 0x29) uvria_CFEEditKit_s_ePlayerState = 0;
    uvria_CFEComponent_Scroller_Process_Component(&este->peca);
}
