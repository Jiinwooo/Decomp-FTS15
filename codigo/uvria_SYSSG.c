/* Aviso de encerramento do aplicativo. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z21SYSDEBUG_OutputPrintfPKcz) extern void uvria_SYSDEBUG_OutputPrintf(const char *,...);

/* _Z17SYSSG_AppShutDownv @00157164 */
void uvria_SYSSG_AppShutDown(void)
{uvria_SYSDEBUG_OutputPrintf("App Shutdown unexpectedly!\n");}

/* _Z25SYSSG_SimulateAppShutdownv @00157188 */
void uvria_SYSSG_SimulateAppShutdown(void)
{uvria_SYSDEBUG_OutputPrintf("App Shutdown unexpectedly!\n");}
