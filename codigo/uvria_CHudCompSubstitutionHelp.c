/* Dica para a substituição de jogadores. */
#include "uvria_CHudCompTutorialPopup.h"

UVRIA_JOGO(_ZTV24CHudCompSubstitutionHelp) extern const void *const uvria_vt_CHudCompSubstitutionHelp[];
UVRIA_JOGO(_ZN21CHudCompTutorialPopupC2Ev) extern uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_cria(uvria_CHudCompTutorialPopup *este);
UVRIA_JOGO(_ZN21CHudCompTutorialPopupD2Ev) extern uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_destroi(uvria_CHudCompTutorialPopup *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;

/* _ZN24CHudCompSubstitutionHelpC1Ev @00288680 */
uvria_CHudCompTutorialPopup *uvria_CHudCompSubstitutionHelp_cria(uvria_CHudCompTutorialPopup *este)
{
    uvria_CHudCompTutorialPopup_cria(este);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompSubstitutionHelp + 2);
    return este;
}

/* _ZN24CHudCompSubstitutionHelpD2Ev @002886ac */
uvria_CHudCompTutorialPopup *uvria_CHudCompSubstitutionHelp_destroi(uvria_CHudCompTutorialPopup *este)
{
    return uvria_CHudCompTutorialPopup_destroi(este);
}

/* _ZN24CHudCompSubstitutionHelpD0Ev @002886b0 */
void uvria_CHudCompSubstitutionHelp_destroi_e_apaga(uvria_CHudCompTutorialPopup *este)
{
    uvria_CHudCompTutorialPopup_destroi(este);
    uvria_apaga(este);
}

/* _ZN24CHudCompSubstitutionHelp4InitEi @002886c0 */
void uvria_CHudCompSubstitutionHelp_Init(uvria_CHudCompTutorialPopup *este, int32_t jogador)
{
    (void)jogador;
    uvria_XMATH_SetupRect(&este->area, uvria_CContext_s_fViewportWidth - 32.0f,
                          uvria_CContext_s_fViewportHeight - 32.0f, 32.0f, 32.0f);
}
