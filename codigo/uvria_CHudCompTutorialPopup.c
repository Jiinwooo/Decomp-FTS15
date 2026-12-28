/* Base das dicas interativas e dos avisos de seleção e troca. */
#include "uvria_CHudCompTutorialPopup.h"

UVRIA_JOGO(_ZTV21CHudCompTutorialPopup) extern const void *const uvria_vt_CHudCompTutorialPopup[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN21CHudCompTutorialPopup25ms_bShownChooseMessageBoxE) extern bool uvria_CHudCompTutorialPopup_ms_bShownChooseMessageBox;
UVRIA_JOGO(_ZN21CHudCompTutorialPopup25ms_bShownSwitchMessageBoxE) extern bool uvria_CHudCompTutorialPopup_ms_bShownSwitchMessageBox;

static void encerra_ajuda(uvria_CHudCompTutorialPopup *este)
{
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompTutorialPopup + 2);
    uvria_CHudCompTutorialPopup_ms_bShownChooseMessageBox = false;
    uvria_CHudCompTutorialPopup_ms_bShownSwitchMessageBox = false;
    uvria_CHudComponent_destroi(&este->peca);
}

/* _ZN21CHudCompTutorialPopupC2Ev @00289d48 */
uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_cria(uvria_CHudCompTutorialPopup *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompTutorialPopup + 2);
    return este;
}

/* _ZN21CHudCompTutorialPopupD2Ev @00289d74 */
uvria_CHudCompTutorialPopup *uvria_CHudCompTutorialPopup_destroi(uvria_CHudCompTutorialPopup *este)
{
    encerra_ajuda(este);
    return este;
}

/* _ZN21CHudCompTutorialPopupD0Ev @00289dbc */
void uvria_CHudCompTutorialPopup_destroi_e_apaga(uvria_CHudCompTutorialPopup *este)
{
    encerra_ajuda(este);
    uvria_apaga(este);
}

/* _ZN21CHudCompTutorialPopup4InitEi @00289e10 */
void uvria_CHudCompTutorialPopup_Init(uvria_CHudCompTutorialPopup *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
