/* Alvo de render, ligações de cor/profundidade e viewport. */
#include "uvria_CXGSTexture.h"
typedef struct {
    int largura,altura,formato;uint32_t id_textura,id_buffer;
    bool renderbuffer;uint8_t desconhecido_15[3];uvria_CXGSTexture *textura;
} uvria_RenderBufferAlvo_2;
UVRIA_TAMANHO32(uvria_RenderBufferAlvo_2,0x1c);
UVRIA_LAYOUT32(uvria_RenderBufferAlvo_2,textura,0x18);
typedef struct {
    uvria_RenderBufferAlvo_2 *cor,*profundidade;
    int x,y,largura,altura;float aspecto;uint32_t framebuffer;
} uvria_RenderTarget_2;
UVRIA_TAMANHO32(uvria_RenderTarget_2,0x20);
UVRIA_LAYOUT32(uvria_RenderTarget_2,framebuffer,0x1c);
UVRIA_JOGO(_ZN16CXGSRenderTarget17ms_pCurrentTargetE) extern uvria_RenderTarget_2 *uvria_CXGSRenderTarget_ms_pCurrentTarget;
UVRIA_JOGO(glDeleteFramebuffers) extern void uvria_glDeleteFramebuffers(int,const uint32_t *);
UVRIA_JOGO(glGenFramebuffers) extern void uvria_glGenFramebuffers(int,uint32_t *);
UVRIA_JOGO(glDeleteRenderbuffers) extern void uvria_glDeleteRenderbuffers(int,const uint32_t *);
UVRIA_JOGO(glBindFramebuffer) extern void uvria_glBindFramebuffer(uint32_t,uint32_t);
UVRIA_JOGO(glFramebufferTexture2D) extern void uvria_glFramebufferTexture2D(uint32_t,uint32_t,uint32_t,uint32_t,int);
UVRIA_JOGO(glBindRenderbuffer) extern void uvria_glBindRenderbuffer(uint32_t,uint32_t);
UVRIA_JOGO(glFramebufferRenderbuffer) extern void uvria_glFramebufferRenderbuffer(uint32_t,uint32_t,uint32_t,uint32_t);
UVRIA_JOGO(glViewport) extern void uvria_glViewport(int,int,int,int);
UVRIA_JOGO(glScissor) extern void uvria_glScissor(int,int,int,int);
UVRIA_JOGO(_ZN10CXGSCamera11SetViewportEiif) extern void uvria_CXGSCamera_SetViewport(int,int,float);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Z33XGSGraphicsIsStencilBufferEnabledv) extern bool uvria_XGSGraphicsIsStencilBufferEnabled(void);

/* _ZN16CXGSRenderTargetD1Ev @0039ea24 */
uvria_RenderTarget_2 *uvria_CXGSRenderTarget_destroi(uvria_RenderTarget_2 *este)
{
    uvria_glDeleteFramebuffers(1,&este->framebuffer);return este;
}
/* _ZN16CXGSRenderTargetC2Ev @0039e9e0 */
uvria_RenderTarget_2 *uvria_CXGSRenderTarget_cria(uvria_RenderTarget_2 *este)
{
    este->cor=este->profundidade=NULL;este->x=este->y=este->largura=este->altura=0;este->aspecto=0;
    uvria_glGenFramebuffers(1,&este->framebuffer);return este;
}
static void atualiza_viewport(void)
{
    uvria_RenderTarget_2 *a=uvria_CXGSRenderTarget_ms_pCurrentTarget;
    int x=a->x,y=a->y;
    uvria_glViewport(x,y,a->largura,a->altura);
    a=uvria_CXGSRenderTarget_ms_pCurrentTarget;
    uvria_glScissor(x,y,a->largura,a->altura);
    a=uvria_CXGSRenderTarget_ms_pCurrentTarget;
    uvria_CXGSCamera_SetViewport(a->largura,a->altura,a->aspecto);
}
/* _ZN16CXGSRenderTarget13ResetViewportEv @0039ebc8
*/
void uvria_CXGSRenderTarget_ResetViewport(void)
{
    atualiza_viewport();
}
/* _ZN16CXGSRenderTarget19ExtractColourBufferEv @0039ec54 : a textura removida é zerada antes de destruir o invólucro; sem escrita concorrente, não pode chegar à segunda destruição da textura.
*/
uvria_CXGSTexture *uvria_CXGSRenderTarget_ExtractColourBuffer(uvria_RenderTarget_2 *este)
{
    uvria_CXGSTexture *tex=este->cor->textura;
    este->cor->textura=NULL;
    uvria_RenderBufferAlvo_2 *b=este->cor;
    if(b){
        if(b->renderbuffer)uvria_glDeleteRenderbuffers(1,&b->id_buffer);
        if(b->textura)uvria_apaga(uvria_CXGSTexture_destroi(b->textura));
        uvria_apaga(b);
    }
    este->cor=NULL;
    uvria_glBindFramebuffer(0x8d40,este->framebuffer);
    uvria_glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,0,0);
    return tex;
}
/* _ZN16CXGSRenderTarget8ActivateEv @0039ea40
*/
void uvria_CXGSRenderTarget_Activate(uvria_RenderTarget_2 *este)
{
    if(este==uvria_CXGSRenderTarget_ms_pCurrentTarget)return;
    uvria_CXGSRenderTarget_ms_pCurrentTarget=este;
    uvria_glBindFramebuffer(0x8d40,este->framebuffer);
    if(este->cor->renderbuffer){
        uvria_glBindRenderbuffer(0x8d41,este->cor->id_buffer);
        uvria_glFramebufferRenderbuffer(0x8d40,0x8ce0,0x8d41,este->cor->id_buffer);
        if(uvria_XGSGraphicsIsStencilBufferEnabled())
            uvria_glFramebufferRenderbuffer(0x8d40,0x8d20,0x8d41,este->profundidade->id_buffer);
    }else uvria_glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,este->cor->id_textura,0);
    if(este->profundidade){
        if(este->profundidade->renderbuffer){
            uvria_glBindRenderbuffer(0x8d41,este->profundidade->id_buffer);
            uvria_glFramebufferRenderbuffer(0x8d40,0x8d00,0x8d41,este->profundidade->id_buffer);
        }else uvria_glFramebufferTexture2D(0x8d40,0x8d00,0xde1,este->profundidade->id_textura,0);
    }
    atualiza_viewport();
}
