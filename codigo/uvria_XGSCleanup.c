/* Desativa o motor e desmonta os serviços na ordem original. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(bXGSInit) extern bool uvria_bXGSInit;
UVRIA_JOGO(_Z19XGS2D_BatchShutdownv) extern void uvria_XGS2D_BatchShutdown(void);
UVRIA_JOGO(_ZN10CXGSMatLib8ShutdownEv) extern void uvria_CXGSMatLib_Shutdown(void);
UVRIA_JOGO(_Z18XGSGraphicsCleanupv) extern void uvria_XGSGraphicsCleanup(void);
UVRIA_JOGO(_Z15XGSFILE_Cleanupv) extern void uvria_XGSFILE_Cleanup(void);
UVRIA_JOGO(_Z17XGSInput_Shutdownv) extern void uvria_XGSInput_Shutdown(void);
UVRIA_JOGO(_ZN10CXGSRandom8ShutdownEv) extern void uvria_CXGSRandom_Shutdown(void);
UVRIA_JOGO(_ZN20CXGSRandomThreadsafe8ShutdownEv) extern void uvria_CXGSRandomThreadsafe_Shutdown(void);
/* _Z10XGSCleanupv @003aafd4 */
void uvria_XGSCleanup(void)
{
    if(!uvria_bXGSInit)return;
    uvria_bXGSInit=false;
    uvria_XGS2D_BatchShutdown();
    uvria_CXGSMatLib_Shutdown();
    uvria_XGSGraphicsCleanup();
    uvria_XGSFILE_Cleanup();
    uvria_XGSInput_Shutdown();
    uvria_CXGSRandom_Shutdown();
    uvria_CXGSRandomThreadsafe_Shutdown();
}
