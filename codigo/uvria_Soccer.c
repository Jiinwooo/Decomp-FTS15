/* Inicialização e atualização de recursos da partida. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN22CXGSFileSystem_Android23InitExpansionFilesystemEv) extern void uvria_CXGSFileSystem_Android_InitExpansionFilesystem(void);
UVRIA_JOGO(_Z12SNDGEN_InitBv) extern void uvria_SNDGEN_InitB(void);
UVRIA_JOGO(_ZN13CGfxCharacter4InitEv) extern void uvria_CGfxCharacter_Init(void);
UVRIA_JOGO(_ZN10CGfxShadow4InitEv) extern void uvria_CGfxShadow_Init(void);
UVRIA_JOGO(_ZN9CGfxPitch8InitBaseEv) extern void uvria_CGfxPitch_InitBase(void);
UVRIA_JOGO(_Z26GFXAID_BounceIndicatorInitv) extern void uvria_GFXAID_BounceIndicatorInit(void);
UVRIA_JOGO(_Z24GFXAID_MoveIndicatorInitv) extern void uvria_GFXAID_MoveIndicatorInit(void);
UVRIA_JOGO(_Z22GFXAID_OffsideLineInitv) extern void uvria_GFXAID_OffsideLineInit(void);
UVRIA_JOGO(_Z32GFXAID_PlayerDirectionMarkerInitv) extern void uvria_GFXAID_PlayerDirectionMarkerInit(void);
UVRIA_JOGO(_Z20GFXNET_GoalFrameInitv) extern void uvria_GFXNET_GoalFrameInit(void);
UVRIA_JOGO(_Z31ProjectApp_GetExpansionRequiredv) extern uint8_t uvria_ProjectApp_GetExpansionRequired(void);
UVRIA_JOGO(_ZN23CXGSDisplayAchievements4InitEj) extern void uvria_CXGSDisplayAchievements_Init(unsigned cor);
UVRIA_JOGO(_ZN16CGfxGlareManager11GetInstanceEv) extern void *uvria_CGfxGlareManager_GetInstance(void);
/* _Z29Soccer_Init_DownloadDependentv @00199d44
*/
void uvria_Soccer_Init_DownloadDependent(void)
{
    if(uvria_ProjectApp_GetExpansionRequired()==1)uvria_CXGSFileSystem_Android_InitExpansionFilesystem();
    uvria_CXGSDisplayAchievements_Init(0xc8dcdcdcu);
    uvria_SNDGEN_InitB();
    uvria_CGfxCharacter_Init();
    uvria_CGfxShadow_Init();
    uvria_CGfxPitch_InitBase();
    uvria_GFXAID_BounceIndicatorInit();
    uvria_GFXAID_MoveIndicatorInit();
    uvria_GFXAID_OffsideLineInit();
    uvria_GFXAID_PlayerDirectionMarkerInit();
    uvria_GFXNET_GoalFrameInit();
    (void)uvria_CGfxGlareManager_GetInstance();
}
/* _Z22Soccer_Platform_Updatev @00372294 */
void uvria_Soccer_Platform_Update(void)
{
}
typedef struct uvria_Aplicacao_loop uvria_Aplicacao_loop;
UVRIA_JOGO(g_pApplication) extern uvria_Aplicacao_loop *uvria_aplicacao;
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager13s_bKeySharingE) extern uint8_t uvria_compartilha_controles;
UVRIA_JOGO(_ZN11CProjectApp21HandleWindowsMessagesEv) extern bool uvria_CProjectApp_HandleWindowsMessages(uvria_Aplicacao_loop *aplicacao);
UVRIA_JOGO(_Z16XGSInput_Processv) extern void uvria_XGSInput_Process(void);
UVRIA_JOGO(_Z15XCTRL_ProcessHWv) extern void uvria_XCTRL_ProcessHW(void);
UVRIA_JOGO(_Z12XNET_Processb) extern int uvria_XNET_Process(bool atualizar);
UVRIA_JOGO(_Z19XCTRL_SetHWToDevicev) extern void uvria_XCTRL_SetHWToDevice(void);
UVRIA_JOGO(_Z15Context_Processf) extern void uvria_Context_Process(float passo);
UVRIA_JOGO(_Z26GFXRENDER_ProcessFrameTimev) extern bool uvria_GFXRENDER_ProcessFrameTime(void);
UVRIA_JOGO(_ZN8CXGSTime12UpdateTimersEv) extern void uvria_CXGSTime_UpdateTimers(void);
UVRIA_JOGO(_Z18XGSNet_GetConnTypev) extern int uvria_XGSNet_GetConnType(void);
UVRIA_JOGO(_Z14Context_Renderv) extern void uvria_Context_Render(void);
/* _Z15Soccer_MainLoopv @00199f7c
*/
void uvria_Soccer_MainLoop(void)
{
    while(uvria_CProjectApp_HandleWindowsMessages(uvria_aplicacao)==1){
        uvria_Soccer_Platform_Update();uvria_XGSInput_Process();uvria_XCTRL_ProcessHW();
        int pronto=uvria_XNET_Process(true);if(!uvria_compartilha_controles)uvria_XCTRL_SetHWToDevice();
        if(pronto==1){uvria_Context_Process(0.033334f);if(uvria_GFXRENDER_ProcessFrameTime()==1){
            uvria_Context_Render();(void)uvria_XGSNet_GetConnType();return;
        }}else uvria_CXGSTime_UpdateTimers();
        if(uvria_XGSNet_GetConnType()!=-1)return;
    }
}
