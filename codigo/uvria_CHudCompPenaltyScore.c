/* Placar das cobranças de pênalti. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV20CHudCompPenaltyScore) extern const void *const uvria_vt_CHudCompPenaltyScore[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN20CHudCompPenaltyScoreC1Ev @002810ec */
uvria_CHudComponent *uvria_CHudCompPenaltyScore_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPenaltyScore + 2);
    return este;
}

/* _ZN20CHudCompPenaltyScoreD2Ev @00281118 */
uvria_CHudComponent *uvria_CHudCompPenaltyScore_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN20CHudCompPenaltyScoreD0Ev @0028111c */
void uvria_CHudCompPenaltyScore_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN20CHudCompPenaltyScore4InitEi @0028112c */
void uvria_CHudCompPenaltyScore_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
