/* Saída da tela de emparelhamento. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool historico,bool imediato,bool atualiza);
UVRIA_JOGO(_Z13XNET_Shutdownv) extern void uvria_XNET_Shutdown(void);
/* _Z15MatchMakingExitiPv @00360c84 */
int uvria_MatchMakingExit(int botao,void *contexto)
{
    (void)botao;(void)contexto;uvria_FE_BackToScreen(true,false,true);uvria_XNET_Shutdown();return 0;
}
