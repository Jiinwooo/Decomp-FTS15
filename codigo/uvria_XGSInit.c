/* Zera os caches dos programas e constrói o índice dos registradores. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(g_fConstUserCache) extern float uvria_g_fConstUserCache[384];
UVRIA_JOGO(g_tConstShadowVSCache) extern uint32_t uvria_g_tConstShadowVSCache[256];
UVRIA_JOGO(g_tConstShadowPSCache) extern uint32_t uvria_g_tConstShadowPSCache[320];
UVRIA_JOGO(dado_0084e100) extern uint32_t uvria_sombraVSAlterada[2];
UVRIA_JOGO(g_uDirtyPSShadowConsts) extern uint32_t uvria_g_uDirtyPSShadowConsts[3];
UVRIA_JOGO(g_uShaderCacheOffset) extern uint32_t uvria_g_uShaderCacheOffset[39];
UVRIA_JOGO(g_uRegisterSize) extern const uint32_t uvria_g_uRegisterSize[39];
/* _Z22XGSInitShaderConstantsv @003871b0 */
void uvria_XGSInitShaderConstants(void)
{
    __builtin_memset(uvria_g_fConstUserCache,0,sizeof uvria_g_fConstUserCache);
    __builtin_memset(uvria_g_tConstShadowVSCache,0,sizeof uvria_g_tConstShadowVSCache);
    uvria_sombraVSAlterada[0]=uvria_sombraVSAlterada[1]=UINT32_MAX;
    __builtin_memset(uvria_g_tConstShadowPSCache,0,sizeof uvria_g_tConstShadowPSCache);
    uvria_g_uDirtyPSShadowConsts[0]=uvria_g_uDirtyPSShadowConsts[1]=uvria_g_uDirtyPSShadowConsts[2]=UINT32_MAX;
    uint32_t passo=0;for(unsigned i=0;i<39;i++){uvria_g_uShaderCacheOffset[i]=passo;passo+=4*uvria_g_uRegisterSize[i];}
    float *reg=uvria_g_fConstUserCache+uvria_g_uShaderCacheOffset[32];reg[0]=reg[1]=1;reg[2]=reg[3]=0;
}
