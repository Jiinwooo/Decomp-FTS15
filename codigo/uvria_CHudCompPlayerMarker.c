/* Marcador do jogador em campo. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV20CHudCompPlayerMarker) extern const void *const uvria_vt_CHudCompPlayerMarker[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

/* _ZN20CHudCompPlayerMarkerC1Ev @002821d8 */
uvria_CHudComponent *uvria_CHudCompPlayerMarker_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPlayerMarker + 2);
    return este;
}

/* _ZN20CHudCompPlayerMarkerD1Ev @00282204 */
uvria_CHudComponent *uvria_CHudCompPlayerMarker_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN20CHudCompPlayerMarkerD0Ev @00282208 */
void uvria_CHudCompPlayerMarker_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN20CHudCompPlayerMarker4InitEi @00282218 */
void uvria_CHudCompPlayerMarker_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}
