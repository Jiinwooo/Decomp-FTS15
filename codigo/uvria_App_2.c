/* Inicialização gráfica e registro dos callbacks de ciclo de vida. */
#include "uvria_fts15_tipos.h"

typedef struct {
    uint32_t tamanho;
    char nome[16];
    uint8_t flags[4];
    uint32_t desconhecido_18;
} uvria_HeapSettings_App_2;
UVRIA_TAMANHO32(uvria_HeapSettings_App_2,0x1c);
UVRIA_JOGO(dado_0062c0a4) extern const uvria_HeapSettings_App_2 uvria_AppHeapSettings[2];

typedef int (*uvria_CallbackApp_2)(void *contexto);
typedef void (*uvria_CallbackTerminaApp_2)(void *contexto);
UVRIA_JOGO(_Z30XGSGraphicsEnableStencilBufferb) extern void uvria_XGSGraphicsEnableStencilBuffer(bool ativo);
UVRIA_JOGO(_ZN7CXGSMem10InitialiseEiPK20CXGSMem_HeapSettings) extern void uvria_CXGSMem_Initialise(int n,const uvria_HeapSettings_App_2 *conf);
UVRIA_JOGO(_ZN8CContext17ResolveScreenDimsEv) extern void uvria_CContext_ResolveScreenDims(void);

UVRIA_JOGO(_Z15AppResignActivePv) extern int uvria_AppResignActive(void *contexto);
UVRIA_JOGO(_Z20AppFinishedLaunchingPv) extern int uvria_AppFinishedLaunching(void *contexto);
UVRIA_JOGO(_Z30AppReceivedUrgentMemoryWarningPv) extern int uvria_AppReceivedUrgentMemoryWarning(void *contexto);
UVRIA_JOGO(_Z15AppBecomeActivePv) extern int uvria_AppBecomeActive(void *contexto);
UVRIA_JOGO(_Z22AppWillEnterForegroundPv) extern int uvria_AppWillEnterForeground(void *contexto);
UVRIA_JOGO(_Z16AppWillTerminatePv) extern void uvria_AppWillTerminate(void *contexto);
UVRIA_JOGO(_Z21AppDidEnterBackgroundPv) extern int uvria_AppDidEnterBackground(void *contexto);
UVRIA_JOGO(_Z14AppRenderScenePv) extern int uvria_AppRenderScene(void *contexto);
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface14m_ResignActiveE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_ResignActive;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface19m_FinishedLaunchingE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_FinishedLaunching;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface26m_ReceivedUrgentMemWarningE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_ReceivedUrgentMemWarning;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface14m_BecomeActiveE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_BecomeActive;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface21m_WillEnterForegroundE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_WillEnterForeground;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface15m_WillTerminateE) extern uvria_CallbackTerminaApp_2 uvria_CXGSAndroidAppCInterface_m_WillTerminate;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface20m_DidEnterBackgroundE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_DidEnterBackground;
UVRIA_JOGO(_ZN24CXGSAndroidAppCInterface13m_RenderSceneE) extern uvria_CallbackApp_2 uvria_CXGSAndroidAppCInterface_m_RenderScene;

/* _Z8AppStartv @00372164 */
int uvria_AppStart(void)
{
    uvria_XGSGraphicsEnableStencilBuffer(true);
    uvria_CXGSMem_Initialise(2,uvria_AppHeapSettings);
    uvria_CContext_ResolveScreenDims();
    uvria_CXGSAndroidAppCInterface_m_ResignActive=uvria_AppResignActive;
    uvria_CXGSAndroidAppCInterface_m_FinishedLaunching=uvria_AppFinishedLaunching;
    uvria_CXGSAndroidAppCInterface_m_ReceivedUrgentMemWarning=uvria_AppReceivedUrgentMemoryWarning;
    uvria_CXGSAndroidAppCInterface_m_BecomeActive=uvria_AppBecomeActive;
    uvria_CXGSAndroidAppCInterface_m_WillEnterForeground=uvria_AppWillEnterForeground;
    uvria_CXGSAndroidAppCInterface_m_WillTerminate=uvria_AppWillTerminate;
    uvria_CXGSAndroidAppCInterface_m_DidEnterBackground=uvria_AppDidEnterBackground;
    uvria_CXGSAndroidAppCInterface_m_RenderScene=uvria_AppRenderScene;
    return 0;
}
