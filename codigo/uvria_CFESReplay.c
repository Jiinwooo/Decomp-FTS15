/* Tela cheia do replay e alternância dos controles durante sua exibição. */
#include "uvria_CFESReplay.h"
#include "uvria_CFEKeyboard.h"
UVRIA_JOGO(MR_eReplayUploadMode) extern int32_t uvria_MR_eReplayUploadMode;
UVRIA_JOGO(_ZN7CReplay16SaveReplayToXVIDEv) extern void uvria_CReplay_SaveReplayToXVID(void);
UVRIA_JOGO(_ZN10CFESReplay21ms_bHideReplayButtonsE) extern bool uvria_CFESReplay_oculta_botoes;
UVRIA_JOGO(_ZN10CFESReplay12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESReplay_teclado;
UVRIA_JOGO(_ZN9CFEScreenD2Ev) extern uvria_CFEScreen *uvria_CFEScreen_destroi(uvria_CFEScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN10CFESReplay28ReplaySaveFTSAccountCallbackEiPv @0023ab40 */
bool uvria_CFESReplay_ReplaySaveFTSAccountCallback(int32_t opcao,void *dados)
{
    (void)dados;
    if(!opcao){uvria_MR_eReplayUploadMode=7;uvria_CReplay_SaveReplayToXVID();}
    return false;
}
/* _ZN10CFESReplay4ExitEv @0023cf3c
*/
void uvria_CFESReplay_Exit(uvria_CFESReplay *este)
{
    (void)este;uvria_CFESReplay_oculta_botoes=false;
    if(uvria_CFESReplay_teclado){
        uvria_CFEComponent *teclado=&uvria_CFESReplay_teclado->peca;
        teclado->vt->destroi_e_apaga(teclado);
        uvria_CFESReplay_teclado=NULL;
    }
}
/* _ZN10CFESReplayD0Ev @0023cfbc */
void uvria_CFESReplay_destroi_e_apaga(uvria_CFESReplay *este){uvria_CFEScreen_destroi(&este->tela);uvria_apaga(este);}
/* _ZN10CFESReplay12InitHelpTextEv @0023cfcc */
void uvria_CFESReplay_InitHelpText(uvria_CFESReplay *este){(void)este;}
/* _ZN10CFESReplay12IsFullscreenEv @0023cfd0 */
bool uvria_CFESReplay_IsFullscreen(const uvria_CFESReplay *este){(void)este;return true;}
typedef struct {uint8_t antes_estado[0x84 + UVRIA_PONTEIROS(16)];int32_t estado;} uvria_Contexto_replay;
typedef struct {uint8_t antes_modo[12];int32_t modo;} uvria_Partida_replay;
UVRIA_LAYOUT32(uvria_Contexto_replay,estado,0x84);
UVRIA_LAYOUT32(uvria_Partida_replay,modo,12);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_replay *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_replay uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CFEScreen25StopMusicPlayerTransitionEv) extern void uvria_CFEScreen_StopMusicPlayerTransition(void);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
UVRIA_JOGO(_ZN8CFETitle6EnableEb) extern void uvria_CFETitle_Enable(uvria_CFETitle *este,bool ligado);
UVRIA_JOGO(_ZN7CReplay7SetTypeE11EReplayType) extern void uvria_CReplay_SetType(int32_t tipo);
UVRIA_JOGO(g_bReplayButtonsVisible) extern uint8_t uvria_g_bReplayButtonsVisible[9];
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN7CReplay21s_bSkipToActualReplayE) extern bool uvria_CReplay_pula_para_replay;
UVRIA_JOGO(_ZN7CReplay4PlayEv) extern void uvria_CReplay_Play(void);
/* _ZN10CFESReplay4InitEPvS0_ @0023ab9c
*/
void uvria_CFESReplay_Init(uvria_CFESReplay *este,void *a,void *b)
{
    (void)a;(void)b;
    uvria_CFEScreen_StopMusicPlayerTransition();
    if(uvria_CContext_ms_pThis->estado==2)return;
    uvria_CXGSBannerAds_RemoveBanner();
    uvria_CFETitle_Enable(este->tela.titulo,false);uvria_MR_eReplayUploadMode=0;
    uvria_CReplay_SetType(1);
    este->total_botoes=9;este->controles_prontos=true;
    memset(uvria_g_bReplayButtonsVisible,255,sizeof uvria_g_bReplayButtonsVisible);
    if(uvria_XNET_bAreLinked||uvria_MR_bReplayViewer||uvria_CMatchSetup_ms_tInfo.modo==7)uvria_g_bReplayButtonsVisible[7]=0;
    uvria_CFESReplay_teclado=NULL;este->editando=false;
    bool pula=uvria_CReplay_pula_para_replay;
    uvria_CFESReplay_oculta_botoes=false;uvria_CReplay_pula_para_replay=false;
    uvria_CReplay_Play();uvria_CReplay_pula_para_replay=pula;
    este->iniciou=true;este->selecao=-1;
}
