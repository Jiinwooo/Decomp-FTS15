/* Transição entre menu e partida, e processamento normal do contexto. */
#include "uvria_CMatchSetup.h"
typedef struct {
    uint8_t desconhecido_0[0x8ab0 + UVRIA_PONTEIROS(93)];
    int32_t modo_contexto;
    uint8_t desconhecido_8ab4[0x9513-0x8ab4 + UVRIA_PONTEIROS(15)];
    uint8_t simula_fim;
} uvria_GameContext_2;
UVRIA_LAYOUT32(uvria_GameContext_2,modo_contexto,0x8ab0);
UVRIA_LAYOUT32(uvria_GameContext_2,simula_fim,0x9513);
typedef struct {
    uint32_t desconhecido_0;
    void *telas[16];
    int32_t ids[18];
    int32_t total;
    uint8_t desconhecido_90[0xac-0x90 + UVRIA_PONTEIROS(1)];
} uvria_CContext_2;
UVRIA_LAYOUT32(uvria_CContext_2,telas,4);
UVRIA_TAMANHO32(uvria_CContext_2,0xac);
UVRIA_JOGO(tGame) extern uvria_GameContext_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(NISTEST_bActive) extern bool uvria_NISTEST_bActive;
UVRIA_JOGO(g_bDeleteScreenStack) extern bool uvria_g_bDeleteScreenStack;
UVRIA_JOGO(Context_NextContext) extern int32_t uvria_Context_NextContext;
UVRIA_JOGO(g_bDontRenderOrProcessContext) extern bool uvria_g_bDontRenderOrProcessContext;
UVRIA_JOGO(g_tContext) extern uvria_CContext_2 uvria_g_tContext;
UVRIA_JOGO(_ZN8CContext17m_iCurrentContextE) extern int32_t uvria_CContext_m_iCurrentContext;
UVRIA_JOGO(_Z24CM_LoadCurrentMatchStateb) extern bool uvria_CM_LoadCurrentMatchState(bool reinicia);
UVRIA_JOGO(_Z31CM_ApplySavedMatchStateCallbackv) extern void uvria_CM_ApplySavedMatchStateCallback(void);
UVRIA_JOGO(_ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchInitMatchCallBack(void (*fn)(void));
UVRIA_JOGO(_ZN11CMatchSetup10SetResumedEb) extern void uvria_CMatchSetup_SetResumed(bool retomada);
UVRIA_JOGO(_ZN14CLoadingScreen4InitEf) extern void uvria_CLoadingScreen_Init(float tempo);
UVRIA_JOGO(_Z25SYSSG_SimulateAppShutdownv) extern void uvria_SYSSG_SimulateAppShutdown(void);
UVRIA_JOGO(_Z24GFXRENDER_SetForceRenderb) extern void uvria_GFXRENDER_SetForceRender(bool render);
UVRIA_JOGO(_ZN8CContext10ExitInGameEv) extern void uvria_CContext_ExitInGame(uvria_CContext_2 *este);
UVRIA_JOGO(_ZN8CContext12ExitFrontendEv) extern void uvria_CContext_ExitFrontend(uvria_CContext_2 *este);
UVRIA_JOGO(_ZN8CContext10InitInGameEv) extern void uvria_CContext_InitInGame(uvria_CContext_2 *este);
UVRIA_JOGO(_ZN8CContext12InitFrontendEb) extern void uvria_CContext_InitFrontend(uvria_CContext_2 *este,bool com_menu);
UVRIA_JOGO(_ZN8CContext7ProcessEfi) extern bool uvria_CContext_Process(uvria_CContext_2 *este,float tempo,int controle);

/* _Z16Context_SwitchToib @0019f0fc
*/
void uvria_Context_SwitchTo(int contexto,bool apaga)
{
    if(contexto==1){
        if(uvria_CMatchSetup_ms_tInfo.retomada){
            uvria_CM_LoadCurrentMatchState(false);
            uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_CM_ApplySavedMatchStateCallback);
            uvria_CMatchSetup_SetResumed(true);
        }
        if(uvria_CMatchSetup_ms_tInfo.modo==7||uvria_tGame.modo_contexto==2||uvria_MR_bReplayViewer||uvria_CMatchSetup_ms_tInfo.retomada||uvria_NISTEST_bActive)
            uvria_CLoadingScreen_Init(10.0f);
    }
    uvria_g_bDeleteScreenStack=apaga;
    uvria_Context_NextContext=contexto;
}

/* _Z15Context_Processf @0019ef08
*/
bool uvria_Context_Process(float tempo)
{
    if(!uvria_g_bDontRenderOrProcessContext){
        if(uvria_tGame.simula_fim)uvria_SYSSG_SimulateAppShutdown();
        do{
            if(uvria_Context_NextContext!=-1){
                uvria_GFXRENDER_SetForceRender(true);
                if(uvria_CContext_m_iCurrentContext>=0){
                    if(uvria_CContext_m_iCurrentContext==0)uvria_CContext_ExitFrontend(&uvria_g_tContext);
                    else uvria_CContext_ExitInGame(&uvria_g_tContext);
                }
                uvria_CContext_m_iCurrentContext=uvria_Context_NextContext;
                if(uvria_Context_NextContext==1)uvria_CContext_InitInGame(&uvria_g_tContext);
                else if(uvria_Context_NextContext==0)uvria_CContext_InitFrontend(&uvria_g_tContext,true);
                uvria_Context_NextContext=-1;
            }
        }while(uvria_CContext_Process(&uvria_g_tContext,tempo,-1));
    }
    return true;
}
