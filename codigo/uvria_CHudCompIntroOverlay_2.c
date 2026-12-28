/* Estados da introdução; comandos de som mantidos como chamadas ao motor. */
#include "uvria_CHudComponent.h"
typedef struct { uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)]; int16_t quadro,duracao; uint8_t desconhecido_c[0xb8-0xc + UVRIA_PONTEIROS(37)]; int16_t tipo_a,tipo_b; } uvria_NISSceneOverlay_2;
typedef struct { uint8_t desconhecido_0[8 + UVRIA_PONTEIROS(1)]; void *ato; } uvria_NISInterfaceOverlay_2;
typedef struct {
    uvria_CHudComponent peca;
    bool sinal;
    uint8_t desconhecido_15[3];
    int32_t segunda_parte;
    bool comentario_198,comentario_200,comentario_199;
} uvria_CHudCompIntroOverlay_2;
UVRIA_LAYOUT32(uvria_CHudCompIntroOverlay_2,sinal,0x14);
UVRIA_LAYOUT32(uvria_CHudCompIntroOverlay_2,segunda_parte,0x18);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z22NIS_GetCurrentSequencev) extern int32_t uvria_NIS_GetCurrentSequence(void);
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_NISInterfaceOverlay_2 *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN7CNISAct15GetCurrentSceneEv) extern uvria_NISSceneOverlay_2 *uvria_CNISAct_GetCurrentScene(void *ato);
UVRIA_JOGO(_ZN13CHudComponent21UpdateTransitionStateEv) extern void uvria_CHudComponent_UpdateTransitionState(uvria_CHudComponent *este);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int32_t tipo,int32_t prioridade,int32_t jogador,bool flag);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int32_t id,bool flag);

static void comenta(uvria_CHudCompIntroOverlay_2 *este,uvria_NISSceneOverlay_2 *s,int16_t tipo)
{
    if(tipo==3 && s->quadro>s->duracao/4 && !este->comentario_198) {
        uvria_COMM_PlayCommentary(198,64,-1,false);este->comentario_198=true;
    } else if(tipo==4) {
        if(!este->comentario_200) {
            uvria_COMM_PlayCommentary(200,64,-1,false);este->comentario_200=true;
        } else if(s->quadro>s->duracao/2 && !este->comentario_199) {
            uvria_COMM_PlayCommentary(199,64,-1,false);este->comentario_199=true;
        }
    }
}
static uvria_NISSceneOverlay_2 *cena_atual(void)
{
    void *ato=uvria_CNISInterface_GetInstance()->ato;
    return ato?uvria_CNISAct_GetCurrentScene(ato):NULL;
}

/* _ZN20CHudCompIntroOverlay7ProcessEi @0027e2ec
*/
void uvria_CHudCompIntroOverlay_Process(uvria_CHudCompIntroOverlay_2 *este,int32_t jogador)
{
    (void)jogador;
    uvria_CHudComponent *h=&este->peca;
    if(uvria_CGameLoop_IsPaused() || (!uvria_NIS_Active(true) && uvria_NIS_QueueCount()<1)) {
        h->vt->SetState(h,0,-1);
    } else {
        if(uvria_NIS_GetCurrentSequence()!=0) h->vt->SetState(h,0,-1);
        else {
            uvria_NISSceneOverlay_2 *s=cena_atual();
            if(!s) return;
            bool esconde=true,reinicia=false,entra=false;
            if(s->tipo_a==1) {
                if(h->estado==0) entra=true;
                else if(s->quadro>s->duracao/2 && este->segunda_parte==0) reinicia=true;
                else esconde=false;
            } else comenta(este,s,s->tipo_a);
            if(s->tipo_b==1) {
                if(h->estado==0) entra=true;
                else if(s->quadro>s->duracao/2 && este->segunda_parte==0) reinicia=true;
                else esconde=false;
            } else comenta(este,s,s->tipo_b);
            if(entra) h->vt->SetState(h,1,140);
            else if(reinicia) {
                este->segunda_parte=1;
                h->vt->SetState(h,1,140);
            } else if(esconde) h->vt->SetState(h,0,-1);
        }
        uvria_CHudComponent_UpdateTransitionState(h);
    }
    uvria_NISSceneOverlay_2 *s=cena_atual();
    if(!s || (s->tipo_a!=1 && s->tipo_b!=1)) return;
    int32_t trecho=s->quadro/(s->duracao/12);
    if(trecho==1 || trecho==6) {
        if(!este->sinal) {
            uvria_SNDGAME_PlaySFX(9,false);
            este->sinal=true;
        }
    } else este->sinal=false;
}
