/* Desmonta o gerenciador de fragmentos e invalida as chaves dos programas. */
#include "uvria_CFragmentManager.h"
UVRIA_JOGO(g_bShadersInit) extern bool uvria_g_bShadersInit;
UVRIA_JOGO(g_pFragmentManager) extern uvria_GestorFragmentos *uvria_g_pFragmentManager;
UVRIA_JOGO(g_iShaderHash) extern uint32_t uvria_g_iShaderHash[416];
UVRIA_JOGO(_ZN16CFragmentManagerD1Ev) extern uvria_GestorFragmentos *uvria_CFragmentManager_destroi(uvria_GestorFragmentos *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z27XGSShaders_PlatformShutdownv) extern void uvria_XGSShaders_PlatformShutdown(void);
/* _Z14XGSFreeShadersv @00387f10 */
void uvria_XGSFreeShaders(void)
{
    if(!uvria_g_bShadersInit)return;
    if(uvria_g_pFragmentManager)uvria_apaga(uvria_CFragmentManager_destroi(uvria_g_pFragmentManager));
    uvria_g_pFragmentManager=NULL;uvria_XGSShaders_PlatformShutdown();__builtin_memset(uvria_g_iShaderHash,0,sizeof uvria_g_iShaderHash);
    uvria_g_bShadersInit=false;
}
