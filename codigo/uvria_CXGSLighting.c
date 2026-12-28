#include "uvria_fts15_tipos.h"
typedef struct {float x,y,z,w;} uvria_ConstanteLuz;
UVRIA_JOGO(_ZN12CXGSLighting19ms_bLightingEnabledE) extern bool uvria_CXGSLighting_ms_bLightingEnabled;
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_ConstanteLuz *,unsigned);

/* _ZN12CXGSLighting6EnableEv @0037f708 */
void uvria_CXGSLighting_Enable(void)
{
    if(!uvria_CXGSLighting_ms_bLightingEnabled) uvria_CXGSLighting_ms_bLightingEnabled=true;
}

/* _ZN12CXGSLighting7DisableEv @0037f748 */
void uvria_CXGSLighting_Disable(void)
{
    if(uvria_CXGSLighting_ms_bLightingEnabled){
        uvria_CXGSLighting_ms_bLightingEnabled=false; uvria_ConstanteLuz neutra={-1.0f,0.0f,1.0f,0.0f}; uvria_XGSSetShaderConstant(5,&neutra,1);
    }
}


