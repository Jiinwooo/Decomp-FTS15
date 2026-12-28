/* Barra de força do chute. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV16CHudCompPowerBar) extern const void *const uvria_vt_CHudCompPowerBar[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN16CHudCompPowerBarC2Ev @00284090 */
uvria_CHudComponent *uvria_CHudCompPowerBar_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPowerBar + 2);
    return este;
}

/* _ZN16CHudCompPowerBarD1Ev @002840bc */
uvria_CHudComponent *uvria_CHudCompPowerBar_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN16CHudCompPowerBarD0Ev @002840c0 */
void uvria_CHudCompPowerBar_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN16CHudCompPowerBar4InitEi @002840d0 */
void uvria_CHudCompPowerBar_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
