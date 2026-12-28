/* Fluxo do menu durante a partida. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint8_t inicio[4]; void *telas[16]; int32_t ids[16], sentido, destino; int32_t total, desconhecido_90; uint8_t transicao;
} uvria_ContextoIGM;
UVRIA_LAYOUT32(uvria_ContextoIGM,total,0x8c);
UVRIA_LAYOUT32(uvria_ContextoIGM,transicao,0x94);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoIGM *uvria_CContext_ms_pThis;
UVRIA_JOGO(SYSIGM_bStartScreenSet) extern uint8_t uvria_SYSIGM_bStartScreenSet;
UVRIA_JOGO(SYSIGM_iStartScreen) extern int uvria_SYSIGM_iStartScreen;
UVRIA_JOGO(_ZN9CGameLoop7UnPauseEv) extern void uvria_CGameLoop_UnPause(void);
UVRIA_JOGO(_ZN8CContext12ExitFrontendEv) extern void uvria_CContext_ExitFrontend(uvria_ContextoIGM *);
UVRIA_JOGO(_ZN8CContext7ProcessEfi) extern void uvria_CContext_Process(uvria_ContextoIGM *,float,int);
UVRIA_JOGO(_ZN8CContext10RenderCoreEv) extern void uvria_CContext_RenderCore(uvria_ContextoIGM *);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool,bool,bool);
UVRIA_JOGO(_ZN7CReplay8GetStateEv) extern int uvria_CReplay_GetState(void);
UVRIA_JOGO(_ZN8CContext20SetNextForwardScreenEib) extern void uvria_CContext_SetNextForwardScreen(uvria_ContextoIGM *,int,bool);
UVRIA_JOGO(_ZN10CFEEffects24StopVIPPurchaseAnimationEv) extern void uvria_CFEEffects_StopVIPPurchaseAnimation(void);
UVRIA_JOGO(_ZN10CFEEffects16StopAllParticlesEv) extern void uvria_CFEEffects_StopAllParticles(void);
UVRIA_JOGO(_ZN8CContext12InitFrontendEb) extern void uvria_CContext_InitFrontend(uvria_ContextoIGM *,bool);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int,float);

/* _Z15SYSIGM_ShutDownv @001a55d0 */
void uvria_SYSIGM_ShutDown(void)
{
    uvria_CGameLoop_UnPause();uvria_CContext_ExitFrontend(uvria_CContext_ms_pThis);
}

/* _Z14SYSIGM_Processf @001a55fc */
void uvria_SYSIGM_Process(float tempo)
{
    uvria_CContext_Process(uvria_CContext_ms_pThis,tempo,0);
}

/* _Z13SYSIGM_Renderv @001a5624 */
void uvria_SYSIGM_Render(void)
{
    uvria_CContext_RenderCore(uvria_CContext_ms_pThis);
}

/* _Z11SYSIGM_Backv @001a5644
*/
void uvria_SYSIGM_Back(void)
{
    if(uvria_CContext_ms_pThis->total<2){
        uvria_CGameLoop_UnPause();
        uvria_CContext_ExitFrontend(uvria_CContext_ms_pThis);
    }else uvria_FE_BackToScreen(true,false,true);
}

/* _Z11SYSIGM_Initv @001a54e8
*/
void uvria_SYSIGM_Init(void)
{
    bool partida=false;
    if(!uvria_SYSIGM_bStartScreenSet){
        partida=uvria_CReplay_GetState()!=2;uvria_SYSIGM_iStartScreen=partida?23:24;
    }
    uvria_CContext_ms_pThis->transicao=0;
    uvria_CContext_SetNextForwardScreen(uvria_CContext_ms_pThis,uvria_SYSIGM_iStartScreen,false);
    uvria_CFEEffects_StopVIPPurchaseAnimation();uvria_CFEEffects_StopAllParticles();
    uvria_CContext_InitFrontend(uvria_CContext_ms_pThis,partida);
    uvria_SNDFE_PlaySFX(7,1.0f);uvria_SYSIGM_bStartScreenSet=0;
}
