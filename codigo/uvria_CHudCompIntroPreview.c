/* Prévia da partida na apresentação. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV20CHudCompIntroPreview) extern const void *const uvria_vt_CHudCompIntroPreview[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN20CHudCompIntroPreviewC1Ev @0027efb4 */
uvria_CHudComponent *uvria_CHudCompIntroPreview_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompIntroPreview + 2);
    return este;
}

/* _ZN20CHudCompIntroPreviewD2Ev @0027efe0 */
uvria_CHudComponent *uvria_CHudCompIntroPreview_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN20CHudCompIntroPreviewD0Ev @0027efe4 */
void uvria_CHudCompIntroPreview_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN20CHudCompIntroPreview4InitEi @0027eff4 */
void uvria_CHudCompIntroPreview_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
