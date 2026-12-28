/* Dica para cobranças de bola parada. */
#include "uvria_CHudCompSetPieceHelp.h"

UVRIA_JOGO(_ZTV20CHudCompSetPieceHelp) extern const void *const uvria_vt_CHudCompSetPieceHelp[];
UVRIA_JOGO(_ZN21CHudCompTutorialPopupC2Ev) extern uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_cria(uvria_CHudCompTutorialPopup *este);
UVRIA_JOGO(_ZN21CHudCompTutorialPopupD2Ev) extern uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_destroi(uvria_CHudCompTutorialPopup *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;

/* _ZN20CHudCompSetPieceHelpC2Ev @00285db8 */
uvria_CHudCompSetPieceHelp *uvria_CHudCompSetPieceHelp_cria(uvria_CHudCompSetPieceHelp *este)
{
    uvria_CHudCompTutorialPopup_cria(&este->ajuda);
    este->ajuda.peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompSetPieceHelp + 2);
    return este;
}

/* _ZN20CHudCompSetPieceHelpD1Ev @00285de4 */
uvria_CHudCompSetPieceHelp *uvria_CHudCompSetPieceHelp_destroi(uvria_CHudCompSetPieceHelp *este)
{
    uvria_CHudCompTutorialPopup_destroi(&este->ajuda);
    return este;
}

/* _ZN20CHudCompSetPieceHelpD0Ev @00285de8 */
void uvria_CHudCompSetPieceHelp_destroi_e_apaga(uvria_CHudCompSetPieceHelp *este)
{
    uvria_CHudCompTutorialPopup_destroi(&este->ajuda);
    uvria_apaga(este);
}

/* _ZN20CHudCompSetPieceHelp4InitEi @00285df8 */
void uvria_CHudCompSetPieceHelp_Init(uvria_CHudCompSetPieceHelp *este, int32_t jogador)
{
    (void)jogador;
    uvria_XMATH_SetupRect(&este->ajuda.area, uvria_CContext_s_fViewportWidth - 32.0f,
                          uvria_CContext_s_fViewportHeight - 32.0f, 32.0f, 32.0f);
    este->quadros = 0;
}
