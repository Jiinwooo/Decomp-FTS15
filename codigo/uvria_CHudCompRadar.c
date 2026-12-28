/* Radar da partida. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV13CHudCompRadar) extern const void *const uvria_vt_CHudCompRadar[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN13CHudCompRadarC2Ev @00284320 */
uvria_CHudComponent *uvria_CHudCompRadar_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompRadar + 2);
    return este;
}

/* _ZN13CHudCompRadarD2Ev @0028434c */
uvria_CHudComponent *uvria_CHudCompRadar_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN13CHudCompRadarD0Ev @00284350 */
void uvria_CHudCompRadar_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN13CHudCompRadar4InitEi @00284360 */
void uvria_CHudCompRadar_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
