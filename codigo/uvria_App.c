/* Eventos do ciclo de vida, sem inicializar serviços fora do emulador. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t dados[36 + UVRIA_PONTEIROS(9)]; } uvria_Mutex_app;
typedef struct { uint8_t dados[1]; } uvria_Perfil_app;
typedef struct { uint8_t dados[0x8abe + UVRIA_PONTEIROS(93)], partida; } uvria_Game_app;
UVRIA_JOGO(tGame) extern uvria_Game_app uvria_tGame;
UVRIA_JOGO(g_bAppResignActive) extern bool uvria_g_bAppResignActive;
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uvria_Mutex_app uvria_CXGSAudio_mutex;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_app uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_Mutex_app *m);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_Mutex_app *m);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN9CGameLoop5PauseEi10EPauseTypeb) extern void uvria_CGameLoop_Pause(int indice,int tipo,bool forca);
UVRIA_JOGO(_Z20SNDFE_Music_Shutdownv) extern void uvria_SNDFE_Music_Shutdown(void);
UVRIA_JOGO(_Z22SNDGAME_Crowd_Shutdownv) extern void uvria_SNDGAME_Crowd_Shutdown(void);
UVRIA_JOGO(_ZN9CXGSAudio16PlatformShutdownEv) extern void uvria_CXGSAudio_PlatformShutdown(void);
UVRIA_JOGO(_ZN9CXGSAudio12PlatformInitEv) extern void uvria_CXGSAudio_PlatformInit(void);
UVRIA_JOGO(_Z18SNDFE_Music_ReInitv) extern void uvria_SNDFE_Music_ReInit(void);
UVRIA_JOGO(_Z19SNDFE_Music_UnPausev) extern void uvria_SNDFE_Music_UnPause(void);
UVRIA_JOGO(_Z12SNDGAME_Initv) extern void uvria_SNDGAME_Init(void);
UVRIA_JOGO(_Z18XCTRL_TouchResetHWv) extern void uvria_XCTRL_TouchResetHW(void);
UVRIA_JOGO(_Z17SYSSG_AppShutDownv) extern void uvria_SYSSG_AppShutDown(void);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_app *perfil);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_Z15Soccer_MainLoopv) extern void uvria_Soccer_MainLoop(void);
UVRIA_JOGO(dado_00843a80) extern uint8_t uvria_app_ja_iniciado;
UVRIA_JOGO(_ZN8CContext17ResolveScreenDimsEv) extern void uvria_CContext_ResolveScreenDims(void);
UVRIA_JOGO(_Z11Soccer_Initv) extern void uvria_Soccer_Init(void);
/* _Z20AppFinishedLaunchingPv @00371f2c
*/
int uvria_AppFinishedLaunching(void *contexto)
{
    (void)contexto;
    if(uvria_app_ja_iniciado==1)uvria_CContext_ResolveScreenDims();else {uvria_Soccer_Init();uvria_app_ja_iniciado=1;}
    uvria_g_bAppResignActive=false;return 1;
}
/* _Z30AppReceivedUrgentMemoryWarningPv @00371f98 */
int uvria_AppReceivedUrgentMemoryWarning(void *contexto)
{
    (void)contexto; return 1;
}
/* _Z15AppResignActivePv @00371fa0 */
int uvria_AppResignActive(void *contexto)
{
    (void)contexto;
    uvria_XGSMutex_Lock(&uvria_CXGSAudio_mutex);
    if (!uvria_CGameLoop_IsPaused() && uvria_tGame.partida) uvria_CGameLoop_Pause(-1,0,true);
    uvria_SNDFE_Music_Shutdown();uvria_SNDGAME_Crowd_Shutdown();uvria_CXGSAudio_PlatformShutdown();
    uvria_g_bAppResignActive=true;uvria_XGSMutex_Unlock(&uvria_CXGSAudio_mutex);return 1;
}
/* _Z15AppBecomeActivePv @00372034 */
int uvria_AppBecomeActive(void *contexto)
{
    (void)contexto;
    uvria_XGSMutex_Lock(&uvria_CXGSAudio_mutex);
    if (!uvria_CXGSAudio_iniciado) uvria_CXGSAudio_PlatformInit();
    uvria_SNDFE_Music_ReInit();uvria_SNDFE_Music_UnPause();
    if (uvria_tGame.partida) uvria_SNDGAME_Init();
    uvria_XCTRL_TouchResetHW();uvria_g_bAppResignActive=false;
    uvria_XGSMutex_Unlock(&uvria_CXGSAudio_mutex);return 1;
}
/* _Z21AppDidEnterBackgroundPv @003720f4 */
int uvria_AppDidEnterBackground(void *contexto)
{
    (void)contexto;uvria_CMyProfile_Save(&uvria_MP_cMyProfile);uvria_SYSSG_AppShutDown();uvria_CXGSTextureCache_EmptyCache();return 1;
}
/* _Z22AppWillEnterForegroundPv @00372124 */
int uvria_AppWillEnterForeground(void *contexto)
{
    (void)contexto;uvria_XCTRL_TouchResetHW();uvria_g_bAppResignActive=false;return 1;
}
/* _Z14AppRenderScenePv @00372154 */
int uvria_AppRenderScene(void *contexto)
{
    (void)contexto;uvria_Soccer_MainLoop();return 1;
}
