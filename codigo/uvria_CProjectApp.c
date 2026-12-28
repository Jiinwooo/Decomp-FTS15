/* Ciclo da aplicação. O primeiro resultado de mensagens precisa ser exatamente 1. */
#include "uvria_CProjectApp.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(g_bAppQuit) extern uint8_t uvria_app_sair;
UVRIA_JOGO(_Z15Soccer_MainLoopv) extern void uvria_Soccer_MainLoop(void);
UVRIA_JOGO(_Z16XGSFont_Shutdownv) extern void uvria_XGSFont_Shutdown(void);
UVRIA_JOGO(_Z10XGSCleanupv) extern void uvria_XGSCleanup(void);

/* _ZN11CProjectApp5StartEj @003723e8 */
void uvria_CProjectApp_Start(uvria_CProjectApp *este,unsigned modo)
{
    (void)modo; este->iniciada=true;
}

/* _ZN11CProjectApp21HandleWindowsMessagesEv @003723f4 */
bool uvria_CProjectApp_HandleWindowsMessages(uvria_CProjectApp *este)
{
    (void)este; return !uvria_app_sair;
}

/* _ZN11CProjectApp7ProcessEv @00372470
*/
void uvria_CProjectApp_Process(uvria_CProjectApp *este)
{
    if(!este->iniciada || este->vt->mensagens(este)!=1) return;
    do { uvria_Soccer_MainLoop(); } while(este->vt->mensagens(este)!=0);
}

/* _ZN11CProjectApp3EndEv @003724bc */
void uvria_CProjectApp_End(uvria_CProjectApp *este)
{
    if(este->iniciada){ uvria_XGSFont_Shutdown(); uvria_XGSCleanup(); este->iniciada=false; }
}
/* _ZN11CProjectAppD1Ev @003723e0 */
uvria_CProjectApp *uvria_CProjectApp_destroi(uvria_CProjectApp *este){ return este; }
/* _ZN11CProjectAppD0Ev @003723e4 */
void uvria_CProjectApp_destroi_e_apaga(uvria_CProjectApp *este){ uvria_apaga(este); }

