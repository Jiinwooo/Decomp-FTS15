// Mesmo framebuffer para o app de teste e o ensaio com EGL. Só o drawable é específico do sistema.
#include "visor.h"
#if __has_include(<OpenGLES/ES2/gl.h>)
#include <OpenGLES/ES2/gl.h>
#else
#include <GLES2/gl2.h>
#endif
static struct { GLuint fb,cor,z; void *camada; UvriaOperacao apresentar; } tela;
void uvria_visor_liberar(void){
    if(tela.fb)glDeleteFramebuffers(1,&tela.fb);
    if(tela.z)glDeleteRenderbuffers(1,&tela.z);
    if(tela.cor)glDeleteRenderbuffers(1,&tela.cor);
    tela.fb=tela.cor=tela.z=0;tela.camada=0;tela.apresentar=0;
}
int uvria_visor_criar(void *camada,UvriaOperacao alocar,UvriaOperacao apresentar,unsigned *fb){
    int r=20;
    if(!alocar||!apresentar||!fb||tela.fb)return r;
    *fb=0;
    glGenFramebuffers(1,&tela.fb);glBindFramebuffer(GL_FRAMEBUFFER,tela.fb);
    glGenRenderbuffers(1,&tela.cor);glBindRenderbuffer(GL_RENDERBUFFER,tela.cor);
    if(!alocar(camada)){r=21;goto erro;}
    GLint w=0,h=0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER,GL_RENDERBUFFER_WIDTH,&w);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER,GL_RENDERBUFFER_HEIGHT,&h);
    if(w!=LARGURA||h!=ALTURA){r=22;goto erro;}
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,tela.cor);
    glGenRenderbuffers(1,&tela.z);glBindRenderbuffer(GL_RENDERBUFFER,tela.z);
    glRenderbufferStorage(GL_RENDERBUFFER,0x88F0 /* DEPTH24_STENCIL8_OES */,w,h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,tela.z);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_STENCIL_ATTACHMENT,GL_RENDERBUFFER,tela.z);
    glBindRenderbuffer(GL_RENDERBUFFER,tela.cor);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE||glGetError()!=GL_NO_ERROR){r=23;goto erro;}
    tela.camada=camada;tela.apresentar=apresentar;*fb=tela.fb;return 0;
erro:
    uvria_visor_liberar();return r;
}
int uvria_visor_desenhar(void){
    if(!tela.fb||!tela.apresentar)return 0;
    glBindFramebuffer(GL_FRAMEBUFFER,tela.fb);
    uvria_quadro();
    glBindRenderbuffer(GL_RENDERBUFFER,tela.cor);
    return tela.apresentar(tela.camada);
}
