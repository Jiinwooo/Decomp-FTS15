/* Botão de pausa da partida. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV13CHudCompPause) extern const void *const uvria_vt_CHudCompPause[];
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);

/* _ZN13CHudCompPauseC1Ev @002805c4 */
uvria_CHudComponent *uvria_CHudCompPause_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompPause + 2);
    return este;
}

/* _ZN13CHudCompPauseD2Ev @002805f0 */
uvria_CHudComponent *uvria_CHudCompPause_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN13CHudCompPauseD0Ev @002805f4 */
void uvria_CHudCompPause_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN13CHudCompPause4InitEi @00280604 */
void uvria_CHudCompPause_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN13CHudCompPause7ProcessEi @00280608 : só aparece com o jogo rolando, sem replay e sem cena
*/
void uvria_CHudCompPause_Process(uvria_CHudComponent *este, int32_t jogador)
{
    bool parado = uvria_CGameLoop_IsPaused();
    (void)jogador;
    if (uvria_MR_bReplayViewer || parado || uvria_CReplay_Playing() || uvria_NIS_Active(true) || uvria_NIS_QueueCount() > 0)
        este->vt->SetState(este, UVRIA_HUD_ESCONDIDO, -1);
    else
        este->vt->SetState(este, UVRIA_HUD_VISIVEL, -1);
}
