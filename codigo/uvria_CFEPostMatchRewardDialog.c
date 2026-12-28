/* Resumo das recompensas: temporização das linhas e limpeza ao fechar. */
#include "uvria_CFEPostMatchRewardDialog.h"
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog14ms_iStartFrameE) extern int32_t uvria_CFEPostMatchRewardDialog_inicio;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_iFrameCounterE) extern int32_t uvria_CFEPostMatchRewardDialog_quadro;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog19ms_tCreditAwardInfoE) extern uvria_RecompensaPartida uvria_CFEPostMatchRewardDialog_linhas[UVRIA_RECOMPENSAS_FIM];
/* _ZN24CFEPostMatchRewardDialog22InitRewardStructTimersEv @00204c48
*/
void uvria_CFEPostMatchRewardDialog_InitRewardStructTimers(void)
{
    uvria_CFEPostMatchRewardDialog_inicio=0;uvria_CFEPostMatchRewardDialog_quadro=0;
    int32_t seguinte=0;
    for(int32_t i=0;i<UVRIA_RECOMPENSAS_FIM;++i){
        uvria_RecompensaPartida *r=&uvria_CFEPostMatchRewardDialog_linhas[i];
        if(r->creditos || r->xp || r->mostrar){
            r->inicio=seguinte;seguinte+=UVRIA_INTERVALO_RECOMPENSA;
        }
    }
}
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_pContinueButtonE) extern uvria_CFEComponent *uvria_CFEPostMatchRewardDialog_continuar;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog30ms_pShareTwitterOrGoogleButtonE) extern uvria_CFEComponent *uvria_CFEPostMatchRewardDialog_rede;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog23ms_pShareFacebookButtonE) extern uvria_CFEComponent *uvria_CFEPostMatchRewardDialog_facebook;
UVRIA_JOGO(_ZN10CFEEffects20StopTwinkleAnimationEP18TStaticTwinkleAnim) extern void uvria_CFEEffects_StopTwinkleAnimation(void *brilho);
UVRIA_JOGO(FE_bRewardDialogFromFrontend) extern bool uvria_FE_bRewardDialogFromFrontend;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_Turno_recompensas uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo21ResetObjectiveAmountsEv) extern void uvria_CSeasonPerTurnInfo_ResetObjectiveAmounts(uvria_Turno_recompensas *turno);
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_recompensas uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_Perfil_recompensas *perfil);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog18ms_bAwardCreditsXPE) extern bool uvria_CFEPostMatchRewardDialog_dar;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog10ms_bActiveE) extern bool uvria_CFEPostMatchRewardDialog_ativo;
static void libera_botao(uvria_CFEComponent **slot)
{
    uvria_CFEComponent *b=*slot;
    if(b){b->vt->destroi_e_apaga(b);*slot=NULL;}
}
/* _ZN24CFEPostMatchRewardDialog8ShutdownEv @00204ec0
*/
void uvria_CFEPostMatchRewardDialog_Shutdown(void)
{
    libera_botao(&uvria_CFEPostMatchRewardDialog_continuar);
    libera_botao(&uvria_CFEPostMatchRewardDialog_rede);
    libera_botao(&uvria_CFEPostMatchRewardDialog_facebook);
    for(int32_t i=0;i<UVRIA_RECOMPENSAS_FIM;++i){
        uvria_RecompensaPartida *r=&uvria_CFEPostMatchRewardDialog_linhas[i];
        uvria_CFEEffects_StopTwinkleAnimation(r->brilho);r->brilho=NULL;
    }
    uvria_FE_bRewardDialogFromFrontend=false;
    uvria_CSeasonPerTurnInfo_ResetObjectiveAmounts(&uvria_MC_tPerTurnInfo);
    uvria_MP_cMyProfile.pendentes[0]=0;uvria_MP_cMyProfile.pendentes[1]=0;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    uvria_CFEPostMatchRewardDialog_dar=true;uvria_CFEPostMatchRewardDialog_ativo=false;
}
