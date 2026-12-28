#if __has_include(<OpenGLES/ES2/gl.h>)
#include <OpenGLES/ES2/gl.h>
#else
#include <GLES2/gl2.h>
#endif
#include <string.h>
#include "ponte.h"
static GLuint visor;
static uint32_t chamadas, errosGl, errosShader, seq;
void uvria_destino(unsigned fb){
    visor=fb;
    glBindFramebuffer(GL_FRAMEBUFFER,visor);
    glViewport(0,0,LARGURA,ALTURA);
    uvria_log("GL %s, %s",glGetString(GL_VERSION),glGetString(GL_RENDERER));
}
void uvria_glBindFramebuffer(GLenum alvo,GLuint fb){glBindFramebuffer(alvo,fb?fb:visor);}
void uvria_video_inicio(void){chamadas=0;}
void uvria_video_fim(void){
    GLenum falha=glGetError();
    if(falha && ++errosGl<=20)uvria_log("GL 0x%x no quadro %u",falha,seq+1);
    if(++seq<=3||seq%300==0)uvria_log("Vídeo %u • desenhos %u • erros GL %u • shaders rejeitados %u",seq,chamadas,errosGl,errosShader);
}
void uvria_glDrawElements(GLenum a,GLsizei n,GLenum t,const void *indices){
    ++chamadas;glDrawElements(a,n,t,indices);
}
void uvria_glDrawArrays(GLenum a,GLint inicio,GLsizei n){
    ++chamadas;glDrawArrays(a,inicio,n);
}
void uvria_glCompileShader(GLuint id){
    glCompileShader(id);
    GLint sucesso;glGetShaderiv(id,GL_COMPILE_STATUS,&sucesso);
    if(!sucesso){char msg[1024]={0};glGetShaderInfoLog(id,sizeof msg,NULL,msg);errosShader++;uvria_log("Shader %u: %s",id,msg);}
}
void uvria_glLinkProgram(GLuint id){
    glLinkProgram(id);
    GLint sucesso;glGetProgramiv(id,GL_LINK_STATUS,&sucesso);
    if(!sucesso){char msg[1024]={0};glGetProgramInfoLog(id,sizeof msg,NULL,msg);errosShader++;uvria_log("Programa %u: %s",id,msg);}
}
void uvria_metricas(uint32_t *saida){
    saida[0]=seq;saida[1]=chamadas;saida[2]=errosGl;saida[3]=errosShader;
}
