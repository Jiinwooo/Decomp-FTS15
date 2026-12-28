/* Indicador de reprodução de replay. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV14CHudCompReplay) extern const void *const uvria_vt_CHudCompReplay[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);

/* _ZN14CHudCompReplayC2Ev @00284fb0 */
uvria_CHudComponent *uvria_CHudCompReplay_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompReplay + 2);
    return este;
}

/* _ZN14CHudCompReplayD1Ev @00284fdc */
uvria_CHudComponent *uvria_CHudCompReplay_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN14CHudCompReplayD0Ev @00284fe0 */
void uvria_CHudCompReplay_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN14CHudCompReplay4InitEi @00284ff0 */
void uvria_CHudCompReplay_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN14CHudCompReplay7ProcessEi @00284ff4 : a original consulta Playing duas vezes quando o replay está rodando fora do visualizador.
*/
void uvria_CHudCompReplay_Process(uvria_CHudComponent *este, int32_t jogador)
{
    (void)jogador;
    bool mostrar = (uvria_MR_bReplayViewer || uvria_CReplay_Playing()) && uvria_CReplay_Playing();
    este->vt->SetState(este, mostrar ? UVRIA_HUD_VISIVEL : UVRIA_HUD_ESCONDIDO, -1);
}
