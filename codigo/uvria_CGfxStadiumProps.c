#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN10CGfxPodium7ProcessEv) extern void uvria_CGfxPodium_Process(void);
UVRIA_JOGO(_ZN10CGfxPlinth7ProcessEv) extern void uvria_CGfxPlinth_Process(void);

/* _ZN16CGfxStadiumProps7ProcessEv @0018b39c */
void uvria_CGfxStadiumProps_Process(void)
{
    uvria_CGfxPodium_Process(); uvria_CGfxPlinth_Process();
}


