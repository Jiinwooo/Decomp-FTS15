/* Aviso de substituição na cena de troca de jogadores. */
#include "uvria_CHudComponent.h"

UVRIA_JOGO(_ZTV20CHudCompSubstitution) extern const void *const uvria_vt_CHudCompSubstitution[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z22NIS_GetCurrentSequencev) extern int32_t uvria_NIS_GetCurrentSequence(void);

/* _ZN20CHudCompSubstitutionC2Ev @00287a00 */
uvria_CHudComponent *uvria_CHudCompSubstitution_cria(uvria_CHudComponent *este)
{
    uvria_CHudComponent_cria(este);
    este->vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompSubstitution + 2);
    return este;
}

/* _ZN20CHudCompSubstitutionD1Ev @00287a2c */
uvria_CHudComponent *uvria_CHudCompSubstitution_destroi(uvria_CHudComponent *este)
{
    return uvria_CHudComponent_destroi(este);
}

/* _ZN20CHudCompSubstitutionD0Ev @00287a30 */
void uvria_CHudCompSubstitution_destroi_e_apaga(uvria_CHudComponent *este)
{
    uvria_CHudComponent_destroi(este);
    uvria_apaga(este);
}

/* _ZN20CHudCompSubstitution4InitEi @00287a40 */
void uvria_CHudCompSubstitution_Init(uvria_CHudComponent *este, int32_t jogador)
{
    (void)este;
    (void)jogador;
}

/* _ZN20CHudCompSubstitution7ProcessEi @00287a44
*/
void uvria_CHudCompSubstitution_Process(uvria_CHudComponent *este, int32_t jogador)
{
    (void)jogador;
    if (!uvria_CReplay_Playing() && (uvria_NIS_Active(true) || uvria_NIS_QueueCount() > 0) &&
        uvria_NIS_GetCurrentSequence() == 6) {
        if (este->estado == UVRIA_HUD_ESCONDIDO)
            este->vt->SetState(este, UVRIA_HUD_ENTRANDO, 120);
    } else {
        este->vt->SetState(este, UVRIA_HUD_ESCONDIDO, -1);
    }
    uvria_CHudComponent_UpdateTransitionState(este);
}
