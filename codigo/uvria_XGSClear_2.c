/* Limpeza dos buffers gráficos; as chamadas GL são emuladas na prova. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(dado_00890800) extern uint8_t uvria_tem_stencil;
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
UVRIA_JOGO(glClearColor) extern void uvria_glClearColor(float,float,float,float);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t);
UVRIA_JOGO(glClearStencil) extern void uvria_glClearStencil(int);
UVRIA_JOGO(glStencilMask) extern void uvria_glStencilMask(uint32_t);
UVRIA_JOGO(glClear) extern void uvria_glClear(uint32_t);

/* _Z8XGSClearbjbbi @0039da18
*/
void uvria_XGSClear(bool limpar_cor,uint32_t cor,bool limpar_profundidade,bool limpar_stencil,int stencil)
{
    if(!limpar_cor&&!limpar_profundidade&&!limpar_stencil)return;
    uint32_t mask=0;
    bool tem_stencil=uvria_tem_stencil!=0;
    if(limpar_profundidade){uvria_glDepthMask(1);mask=0x100;}
    if(limpar_cor){
        uvria_glClearColor((float)((cor>>16)&255)/255.0f,(float)((cor>>8)&255)/255.0f,(float)(cor&255)/255.0f,(float)(cor>>24)/255.0f);
        mask|=0x4000;
    }
    uvria_glDisable(0xb90);
    if(tem_stencil&&limpar_stencil){
        uvria_glClearStencil(stencil);
        uvria_glStencilMask(UINT32_MAX);
        mask|=0x400;
    }
    uvria_glClear(mask);
    uvria_glStencilMask(0);
}
