/* Resposta da caixa de conexão multijogador ao sair da tentativa de ingresso. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z18XGSNet_GetConnTypev) extern int32_t uvria_XGSNet_GetConnType(void);
UVRIA_JOGO(_Z17FE_ReturnToScreenib) extern void uvria_FE_ReturnToScreen(int32_t tela,bool animar);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool a,bool b);
UVRIA_JOGO(_Z13XNET_Shutdownv) extern void uvria_XNET_Shutdown(void);
/* _Z29FESMultiJoinMessageBoxHandleriPv @0026a430
*/
int32_t uvria_FESMultiJoinMessageBoxHandler(int32_t resposta,void *dados)
{
    (void)resposta;(void)dados;
    if(uvria_XGSNet_GetConnType()==2||uvria_XGSNet_GetConnType()==3)uvria_FE_ReturnToScreen(1,true);
    else uvria_FE_BackToScreen(true,false,true);
    uvria_XNET_Shutdown();return 0;
}
