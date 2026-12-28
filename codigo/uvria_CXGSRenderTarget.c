/* Desvincula o alvo de renderização atual. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN16CXGSRenderTarget17ms_pCurrentTargetE) extern void *uvria_CXGSRenderTarget_ms_pCurrentTarget;
/* _ZN16CXGSRenderTarget10DeactivateEv @0039ec30 */
void uvria_CXGSRenderTarget_Deactivate(void)
{
    uvria_CXGSRenderTarget_ms_pCurrentTarget=NULL;
}
