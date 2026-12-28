/* Base de todas as telas: título, rodapé de ajuda, áreas de rolagem e tocador de música. */
#include "uvria_CFEScreen.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4];
    int32_t transicao;                  /* 0xa8, -1 = parada */
} uvria_CFEMusicPlayer_tela;
UVRIA_LAYOUT32(uvria_CFEMusicPlayer_tela, transicao, 0xa8);
UVRIA_TAMANHO32(uvria_CFEMusicPlayer_tela, 0xac);

UVRIA_JOGO(_ZTV9CFEScreen) extern const void *const uvria_vt_CFEScreen[];
UVRIA_JOGO(_ZN9CFEScreen14m_pMusicPlayerE) extern uvria_CFEMusicPlayer_tela *uvria_CFEScreen_m_pMusicPlayer;
UVRIA_JOGO(_ZN9CFEScreen15m_pTesthookMenuE) extern uvria_CFEComponent *uvria_CFEScreen_m_pTesthookMenu;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN18CFEHelpTextManagerC2Ev) extern uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_cria(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CFEHelpTextManagerD2Ev) extern void uvria_CFEHelpTextManager_destroi(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9GetActiveEi) extern bool uvria_CFEHelpTextManager_GetActive(uvria_CFEHelpTextManager *este, int32_t botao);
UVRIA_JOGO(_ZN8CFETitleC2Ev) extern uvria_CFETitle *uvria_CFETitle_cria(uvria_CFETitle *este);
UVRIA_JOGO(_ZN14CFECompControl5ClearEv) extern void uvria_CFECompControl_Clear(void);
UVRIA_JOGO(_ZN9CFEScreen23Scroller_Process_ScreenEv) extern void uvria_CFEScreen_Scroller_Process_Screen(uvria_CFEScreen *este);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int32_t largura, int32_t altura, float x);
UVRIA_JOGO(_ZN10CXGSCamera15SetOrthographicEffb) extern void uvria_CXGSCamera_SetOrthographic(float perto, float longe, bool virar);
UVRIA_JOGO(_ZN10CXGSCamera12SetDirectionERK12CXGSVector32PS1_) extern void uvria_CXGSCamera_SetDirection(const uvria_CXGSVector32 *frente, const uvria_CXGSVector32 *cima);
UVRIA_JOGO(_ZN10CXGSCamera19ApplyCameraSettingsEv) extern void uvria_CXGSCamera_ApplyCameraSettings(void);
UVRIA_JOGO(_ZN14CFEMusicPlayerC1Ev) extern uvria_CFEMusicPlayer_tela *uvria_CFEMusicPlayer_cria(uvria_CFEMusicPlayer_tela *este);

/* _ZN9CFEScreenC2Ev @00206e9c
*/
uvria_CFEScreen *uvria_CFEScreen_cria(uvria_CFEScreen *este)
{
    este->vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFEScreen + 2);
    este->desconhecido_28 = 0;
    este->rolagens = NULL;
    este->desconhecido_18 = 0;
    este->total_rolagens = 0;
    este->ajuda = uvria_CFEHelpTextManager_cria(uvria_novo(sizeof *este->ajuda, 0, 0));
    este->titulo = uvria_CFETitle_cria(uvria_novo(sizeof *este->titulo, 0, 0));
    este->desconhecido_c = 0;
    uvria_CFECompControl_Clear();
    este->rolagem_ligada = true;
    este->desconhecido_10 = 0;
    return este;
}

/* _ZN9CFEScreen11SetScreenIDEi @00206f24 */
void uvria_CFEScreen_SetScreenID(uvria_CFEScreen *este, int32_t id)
{
    este->id = id;
}

/* _ZN9CFEScreen15Scroller_DeleteEv @00206fb8 */
void uvria_CFEScreen_Scroller_Delete(uvria_CFEScreen *este)
{
    if (este->rolagens) {
        uvria_apaga_vetor(este->rolagens);
        este->rolagens = NULL;
    }
    este->total_rolagens = 0;
}

static void uvria_solta_titulo_e_ajuda(uvria_CFEScreen *este)
{
    este->vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFEScreen + 2);
    if (este->titulo) {
        este->titulo->peca.vt->destroi_e_apaga(&este->titulo->peca);
        este->titulo = NULL;
    }
    if (este->ajuda) {
        uvria_CFEHelpTextManager_destroi(este->ajuda);
        uvria_apaga(este->ajuda);
        este->ajuda = NULL;
    }
}

/* _ZN9CFEScreenD2Ev @00206f2c */
uvria_CFEScreen *uvria_CFEScreen_destroi(uvria_CFEScreen *este)
{
    uvria_solta_titulo_e_ajuda(este);
    if (este->rolagens) {
        uvria_apaga_vetor(este->rolagens);
        este->rolagens = NULL;
    }
    este->total_rolagens = 0;
    return este;
}

/* _ZN9CFEScreenD0Ev @00206fe4 */
void uvria_CFEScreen_destroi_e_apaga(uvria_CFEScreen *este)
{
    uvria_solta_titulo_e_ajuda(este);
    if (este->rolagens) uvria_apaga_vetor(este->rolagens);
    uvria_apaga(este);
}

/* _ZN9CFEScreen15Scroller_EnableEib @00207064
*/
void uvria_CFEScreen_Scroller_Enable_uma(uvria_CFEScreen *este, int32_t qual, bool liga)
{
    este->rolagens[qual].ligada = liga;
}

/* _ZN9CFEScreen18Scroller_SetOffsetEif @002070a0
*/
void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este, int32_t qual, float y)
{
    uvria_CFEScroller *r = &este->rolagens[qual];
    r->desvio_y = y;
    r->desvio_y = uvria_XMATH_ClampFloat(y, -(r->rolavel.altura - r->tocavel.altura), 0.0f);
    uvria_CFEScreen_Scroller_Process_Screen(este);
}

/* _ZN9CFEScreen12Scroller_GetEj @00207424
*/
uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este, uint32_t qual)
{
    return este->rolagens && (int32_t)qual < este->total_rolagens ? &este->rolagens[qual] : NULL;
}

/* _ZN9CFEScreen26Scroller_SetScrollableAreaEjffff @0020744c
*/
void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este, uint32_t qual, float x, float y, float largura, float altura)
{
    if (este->rolagens && (int32_t)qual < este->total_rolagens) uvria_XMATH_SetupRect(&este->rolagens[qual].rolavel, x, y, largura, altura);
}

/* _ZN9CFEScreen25Scroller_SetTouchableAreaEjffff @002074a0
*/
void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este, uint32_t qual, float x, float y, float largura, float altura)
{
    if (este->rolagens && (int32_t)qual < este->total_rolagens) uvria_XMATH_SetupRect(&este->rolagens[qual].tocavel, x, y, largura, altura);
}

/* _ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf @002074f4 : o passo é inteiro e nunca menor que 1
*/
void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este, uint32_t qual, int32_t estilo, int32_t direcao, uvria_CXGSVector32x2 passo, float atrito)
{
    uvria_CFEScroller *r;
    if (!este->rolagens || (int32_t)qual >= este->total_rolagens) return;
    r = &este->rolagens[qual];
    r->estilo = estilo;
    r->direcao = direcao;
    r->passo_x = (float)uvria_XMATH_Clamp((int32_t)passo.x, 1, (int32_t)passo.x);
    r->passo_y = (float)uvria_XMATH_Clamp((int32_t)passo.y, 1, (int32_t)passo.y);
    r->atrito = atrito;
}

/* _ZN9CFEScreen15Scroller_EnableEb @00207690 */
void uvria_CFEScreen_Scroller_Enable(uvria_CFEScreen *este, bool liga)
{
    este->rolagem_ligada = liga;
}

/* _ZN9CFEScreen15InitCompControlEv @002082e4 */
void uvria_CFEScreen_InitCompControl(uvria_CFEScreen *este)
{
    (void)este;
}

/* _ZN9CFEScreen16SetupMusicPlayerEv @002084e4
*/
void uvria_CFEScreen_SetupMusicPlayer(void)
{
    if (!uvria_CFEScreen_m_pMusicPlayer)
        uvria_CFEScreen_m_pMusicPlayer = uvria_CFEMusicPlayer_cria(uvria_novo(sizeof *uvria_CFEScreen_m_pMusicPlayer, 0, 0));
}

/* _ZN9CFEScreen17RenderMusicPlayerEv @00208538 */
void uvria_CFEScreen_RenderMusicPlayer(void)
{
    uvria_CFEComponent *p = &uvria_CFEScreen_m_pMusicPlayer->peca;
    if (p) p->vt->Render(p);
}

/* _ZN9CFEScreen18ProcessMusicPlayerEv @00208568 */
void uvria_CFEScreen_ProcessMusicPlayer(void)
{
    uvria_CFEComponent *p = &uvria_CFEScreen_m_pMusicPlayer->peca;
    if (p) p->vt->Process(p);
}

/* _ZN9CFEScreen25StopMusicPlayerTransitionEv @00208598 */
void uvria_CFEScreen_StopMusicPlayerTransition(void)
{
    if (uvria_CFEScreen_m_pMusicPlayer) uvria_CFEScreen_m_pMusicPlayer->transicao = -1;
}

/* _ZN9CFEScreen14ShutdownStaticEv @00208638 */
void uvria_CFEScreen_ShutdownStatic(void)
{
    if (uvria_CFEScreen_m_pMusicPlayer) {
        uvria_CFEScreen_m_pMusicPlayer->peca.vt->destroi_e_apaga(&uvria_CFEScreen_m_pMusicPlayer->peca);
        uvria_CFEScreen_m_pMusicPlayer = NULL;
    }
    if (uvria_CFEScreen_m_pTesthookMenu) {
        uvria_CFEScreen_m_pTesthookMenu->vt->destroi_e_apaga(uvria_CFEScreen_m_pTesthookMenu);
        uvria_CFEScreen_m_pTesthookMenu = NULL;
    }
}

/* _ZN9CFEScreen23SetupDefaultOrthoCameraEv @002086d0 */
void uvria_CFEScreen_SetupDefaultOrthoCamera(void)
{
    const uvria_CXGSVector32 frente = {0.0f, 0.0f, -1.0f}, cima = {0.0f, 1.0f, 0.0f};
    uvria_CXGSCamera_SetViewport((int32_t)uvria_CContext_s_fViewportWidth, (int32_t)uvria_CContext_s_fViewportHeight, 0.0f);
    uvria_CXGSCamera_SetOrthographic(-100.0f, 5000.0f, true);
    uvria_CXGSCamera_SetDirection(&frente, &cima);
    uvria_CXGSCamera_ApplyCameraSettings();
}

/* _ZN9CFEScreen11HasHelpTextE15EHelpTextButton @00208770 */
bool uvria_CFEScreen_HasHelpText(const uvria_CFEScreen *este, int32_t botao)
{
    return este->ajuda && uvria_CFEHelpTextManager_GetActive(este->ajuda, botao);
}

/* _ZN9CFEScreen12RenderOver3DEv @00208790 */
void uvria_CFEScreen_RenderOver3D(uvria_CFEScreen *este)
{
    (void)este;
}

/* _ZN9CFEScreen8Render3DEv @00208794 */
void uvria_CFEScreen_Render3D(uvria_CFEScreen *este)
{
    (void)este;
}

/* _ZN9CFEScreen4ExitEv @00208798 */
void uvria_CFEScreen_Exit(uvria_CFEScreen *este)
{
    (void)este;
}
