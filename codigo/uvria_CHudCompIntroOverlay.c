/* Sobreposição da apresentação da partida. */
#include "uvria_CHudCompIntroOverlay.h"

UVRIA_JOGO(_ZTV20CHudCompIntroOverlay) extern const void *const uvria_vt_CHudCompIntroOverlay[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN20CHudCompIntroOverlayC2Ev @0027e294 */
uvria_CHudCompIntroOverlay *uvria_CHudCompIntroOverlay_cria(uvria_CHudCompIntroOverlay *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompIntroOverlay + 2);
    return este;
}

/* _ZN20CHudCompIntroOverlayD1Ev @0027e2c0 */
uvria_CHudCompIntroOverlay *uvria_CHudCompIntroOverlay_destroi(uvria_CHudCompIntroOverlay *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN20CHudCompIntroOverlayD0Ev @0027e2c4 */
void uvria_CHudCompIntroOverlay_destroi_e_apaga(uvria_CHudCompIntroOverlay *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN20CHudCompIntroOverlay4InitEi @0027e2d4 */
void uvria_CHudCompIntroOverlay_Init(uvria_CHudCompIntroOverlay *este, int32_t jogador)
{
    (void)jogador;
    este->ativo = false;
    este->etapa = 0;
    memset(este->exibido, 0, sizeof este->exibido);
}
