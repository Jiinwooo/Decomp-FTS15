/* Termina a cena, sincroniza os programas e libera o alvo de renderização. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(XGS_eGraphicsState) extern int uvria_XGS_eGraphicsState;
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int,int);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int);
UVRIA_JOGO(_Z23XGSApplyShaderConstantsb) extern void uvria_XGSApplyShaderConstants(bool);
UVRIA_JOGO(_Z14XGSFont_IsInitv) extern uint8_t uvria_XGSFont_IsInit(void);
UVRIA_JOGO(_Z13XGSFont_Resetv) extern void uvria_XGSFont_Reset(void);
UVRIA_JOGO(_ZN16CXGSRenderTarget10DeactivateEv) extern void uvria_CXGSRenderTarget_Deactivate(void);
/* _Z11XGSEndScenev @0039dc1c
*/
void uvria_XGSEndScene(void)
{
    if(uvria_XGS_eGraphicsState==3){uvria_XGSSetVertexShader(0,4);uvria_XGSSetPixelShader(0);
        uvria_XGSApplyShaderConstants(false);uvria_XGS_eGraphicsState=4;}
    if(uvria_XGSFont_IsInit()==1)uvria_XGSFont_Reset();
    uvria_CXGSRenderTarget_Deactivate();uvria_XGS_eGraphicsState=6;
}
