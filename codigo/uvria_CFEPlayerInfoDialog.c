/* Ficha do jogador e controle do modelo tridimensional. */
#include "uvria_CFEPlayerInfoDialog.h"

#include "uvria_CFE3DPlayer.h"

typedef struct {
    const uvria_CFEComponent_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    bool visivel;
} uvria_CFEComponent_ficha;
UVRIA_LAYOUT32(uvria_CFEComponent_ficha, visivel, 0x1c);

UVRIA_JOGO(_ZTV19CFEPlayerInfoDialog) extern const void *const uvria_vt_CFEPlayerInfoDialog[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este, uvria_CFEScroller *rolagem, uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12ms_p3DPlayerE) extern uvria_CFE3DPlayer *uvria_CFEPlayerInfoDialog_ms_p3DPlayer;
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer *este);
UVRIA_JOGO(_ZN11CFE3DPlayerC1Ev) extern uvria_CFE3DPlayer *uvria_CFE3DPlayer_cria(uvria_CFE3DPlayer *este);
UVRIA_JOGO(_ZN11CMatchSetup12SetMatchKitsEii) extern void uvria_CMatchSetup_SetMatchKits(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogD1Ev) extern uvria_CFEPlayerInfoDialog *uvria_CFEPlayerInfoDialog_destroi(uvria_CFEPlayerInfoDialog *este);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eTypeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eType;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog16ms_bTouchEnabledE) extern bool uvria_CFEPlayerInfoDialog_ms_bTouchEnabled;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18ms_bRender3DPlayerE) extern bool uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern void *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog22ms_Rendered3DThisFrameE) extern bool uvria_CFEPlayerInfoDialog_ms_Rendered3DThisFrame;
UVRIA_JOGO(_ZN11CFE3DPlayer17UpdatePlayerAtlasEP11TPlayerInfo) extern void uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFE3DPlayer *este, void *jogador);
UVRIA_JOGO(_ZN11CFE3DPlayer13Render3DPropsEv) extern void uvria_CFE3DPlayer_Render3DProps(uvria_CFE3DPlayer *este);

/* _ZN19CFEPlayerInfoDialogC2Ev @001fdde0
*/
uvria_CFEPlayerInfoDialog *uvria_CFEPlayerInfoDialog_cria(uvria_CFEPlayerInfoDialog *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEPlayerInfoDialog + 2);
    uvria_CFEComponent_SetScroller(&este->peca, NULL, NULL);
    if (uvria_CFEPlayerInfoDialog_ms_p3DPlayer)
        uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFEPlayerInfoDialog_ms_p3DPlayer));
    uvria_CFEPlayerInfoDialog_ms_p3DPlayer = uvria_CFE3DPlayer_cria(uvria_novo(sizeof(uvria_CFE3DPlayer), 0, 0));
    uvria_CMatchSetup_SetMatchKits(0, 1);
    return este;
}

/* _ZN19CFEPlayerInfoDialogD0Ev @001fdfe4 */
void uvria_CFEPlayerInfoDialog_destroi_e_apaga(uvria_CFEPlayerInfoDialog *este)
{
    uvria_CFEPlayerInfoDialog_destroi(este);
    uvria_apaga(este);
}

/* _ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect @001fdff4
*/
void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent_ficha *este, int32_t tipo, int32_t modo, uvria_TRect area)
{
    este->visivel = true;
    uvria_CFEPlayerInfoDialog_ms_eMode = modo;
    uvria_CFEPlayerInfoDialog_ms_eType = tipo;
    uvria_CFEPlayerInfoDialog_ms_bTouchEnabled = tipo != 1;
    uvria_CFEComponent_SetDrawDimensions((uvria_CFEComponent *)este, area.largura, area.altura);
    uvria_CFEComponent_SetTouchDimensions((uvria_CFEComponent *)este, area.largura, area.altura);
    uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer = true;
}

/* _ZN19CFEPlayerInfoDialog7SetModeE17EPlayerDialogMode @001fe088 */
void uvria_CFEPlayerInfoDialog_SetMode(uvria_CFEPlayerInfoDialog *este, int32_t modo)
{
    (void)este;
    uvria_CFEPlayerInfoDialog_ms_eMode = modo;
}

/* _ZN19CFEPlayerInfoDialog18UpdateAtlasTextureEv @001fe2e0 */
void uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(void)
{
    if (uvria_CFEPlayerInfoDialog_ms_p3DPlayer)
        uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFEPlayerInfoDialog_ms_p3DPlayer, uvria_CFEPlayerInfoDialog_jogador);
}

/* _ZN19CFEPlayerInfoDialog13Render3DPropsEv @001fe378 */
void uvria_CFEPlayerInfoDialog_Render3DProps(void)
{
    if (uvria_CFEPlayerInfoDialog_ms_Rendered3DThisFrame && uvria_CFEPlayerInfoDialog_ms_p3DPlayer)
        uvria_CFE3DPlayer_Render3DProps(uvria_CFEPlayerInfoDialog_ms_p3DPlayer);
}

/* _ZN19CFEPlayerInfoDialog12Show3DPlayerEv @001ff8ac */
void uvria_CFEPlayerInfoDialog_Show3DPlayer(void)
{
    uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer = true;
}

/* _ZN19CFEPlayerInfoDialog12Hide3DPlayerEv @001ff984 */
void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void)
{
    uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer = false;
}
