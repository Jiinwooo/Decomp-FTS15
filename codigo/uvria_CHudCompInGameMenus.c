/* Menu de pausa exibido por cima da partida. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV19CHudCompInGameMenus) extern const void *const uvria_vt_CHudCompInGameMenus[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z13SYSIGM_Renderv) extern void uvria_SYSIGM_Render(void);

/* _ZN19CHudCompInGameMenusC2Ev @0027e210 */
uvria_CHudComponent *uvria_CHudCompInGameMenus_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompInGameMenus + 2);
    return este;
}

/* _ZN19CHudCompInGameMenusD1Ev @0027e23c */
uvria_CHudComponent *uvria_CHudCompInGameMenus_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN19CHudCompInGameMenusD0Ev @0027e240 */
void uvria_CHudCompInGameMenus_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN19CHudCompInGameMenus4InitEi @0027e250 */
void uvria_CHudCompInGameMenus_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN19CHudCompInGameMenus7ProcessEi @0027e254
*/
void uvria_CHudCompInGameMenus_Process(uvria_CHudComponent *este, int32_t jogador)
{
    (void)jogador;
    int32_t estado = uvria_CGameLoop_IsPaused() ? UVRIA_HUD_VISIVEL : UVRIA_HUD_ESCONDIDO;
    este->vt->SetState(este, estado, -1);
}

/* _ZN19CHudCompInGameMenus6RenderEv @0027e284
*/
void uvria_CHudCompInGameMenus_Render(uvria_CHudComponent *este)
{
    if (este->estado == UVRIA_HUD_VISIVEL) uvria_SYSIGM_Render();
}
