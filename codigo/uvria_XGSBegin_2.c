#include "uvria_fts15_tipos.h"
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(g_viewFramebuffer) extern uint32_t uvria_framebuffer_tela;
UVRIA_JOGO(dado_00890808) extern int32_t uvria_tela_largura;
UVRIA_JOGO(dado_0089080c) extern int32_t uvria_tela_altura;
UVRIA_JOGO(_ZN16CXGSRenderTarget8ActivateEv) extern void uvria_CXGSRenderTarget_Activate(void *);
UVRIA_JOGO(glBindFramebuffer) extern void uvria_glBindFramebuffer(uint32_t,uint32_t);
UVRIA_JOGO(glViewport) extern void uvria_glViewport(int,int,int,int);
UVRIA_JOGO(glCheckFramebufferStatus) extern uint32_t uvria_glCheckFramebufferStatus(uint32_t);
UVRIA_JOGO(_Z21XGSShaderOnBeginScenev) extern void uvria_XGSShaderOnBeginScene(void);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int,int,float);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);

/* _Z13XGSBeginSceneP16CXGSRenderTarget @0039db18 */
bool uvria_XGSBeginScene(void *alvo)
{
    if(alvo){
        uvria_CXGSRenderTarget_Activate(alvo);
        uvria_XGS_eGraphicsState=5;
    }else{
        uvria_glBindFramebuffer(0x8d40,uvria_framebuffer_tela);
        uvria_glViewport(0,0,uvria_tela_largura,uvria_tela_altura);
        uvria_glCheckFramebufferStatus(0x8d40);
        uvria_XGSShaderOnBeginScene();
        uvria_XGS_eGraphicsState=3;
        uvria_CXGSCamera_SetViewport(uvria_tela_largura,uvria_tela_altura,0.0f);
        uvria_glEnable(0xb71);
        uvria_glDepthFunc(0x203);
        uvria_glDepthMask(1);
    }
    return true;
}
