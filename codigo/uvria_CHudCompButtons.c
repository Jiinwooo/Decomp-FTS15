/* Botões de comando da partida. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV15CHudCompButtons) extern const void *const uvria_vt_CHudCompButtons[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN15CHudCompButtonsC1Ev @0027d6e0 */
uvria_CHudComponent *uvria_CHudCompButtons_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompButtons + 2);
    return este;
}

/* _ZN15CHudCompButtonsD1Ev @0027d70c */
uvria_CHudComponent *uvria_CHudCompButtons_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN15CHudCompButtonsD0Ev @0027d710 */
void uvria_CHudCompButtons_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN15CHudCompButtons4InitEi @0027d720 */
void uvria_CHudCompButtons_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
