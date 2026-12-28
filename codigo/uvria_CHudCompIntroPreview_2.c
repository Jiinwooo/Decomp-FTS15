/* Prévia de introdução da partida. */
#include "uvria_CHudComponent.h"
typedef struct { uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)]; int16_t quadro; uint8_t desconhecido_a[0xb8-0xa + UVRIA_PONTEIROS(37)]; uint16_t tipo_a,tipo_b; } uvria_NISScenePreview_2;
typedef struct { uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)]; void *ato; } uvria_NISInterfacePreview_2;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z22NIS_GetCurrentSequencev) extern int32_t uvria_NIS_GetCurrentSequence(void);
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_NISInterfacePreview_2 *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN7CNISAct15GetCurrentSceneEv) extern uvria_NISScenePreview_2 *uvria_CNISAct_GetCurrentScene(void *ato);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);

/* _ZN20CHudCompIntroPreview7ProcessEi @0027eff8
*/
void uvria_CHudCompIntroPreview_Process(uvria_CHudComponent *este,int32_t jogador)
{
    (void)jogador;
    if(uvria_CGameLoop_IsPaused() || (!uvria_NIS_Active(true) && uvria_NIS_QueueCount()<1)) {
        este->vt->SetState(este,0,-1);
        return;
    }
    if(uvria_NIS_GetCurrentSequence()!=0) este->vt->SetState(este,0,-1);
    else {
        void *ato=uvria_CNISInterface_GetInstance()->ato;
        if(!ato) return;
        uvria_NISScenePreview_2 *s=uvria_CNISAct_GetCurrentScene(ato);
        if(!s) return;
        if(s->tipo_a==2 || s->tipo_b==2) {
            if(este->estado==0 && s->quadro<140) este->vt->SetState(este,1,140);
        } else este->vt->SetState(este,0,-1);
    }
    uvria_CHudComponent_UpdateTransitionState(este);
}
