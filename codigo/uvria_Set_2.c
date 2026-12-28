/* Encaminhamento dos tipos de uniform de shader ao OpenGL. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(glUniformMatrix4fv) extern void uvria_glUniformMatrix4fv(int local,int quantidade,uint8_t transposta,const float *dados);
UVRIA_JOGO(glUniformMatrix3fv) extern void uvria_glUniformMatrix3fv(int local,int quantidade,uint8_t transposta,const float *dados);
UVRIA_JOGO(glUniformMatrix2fv) extern void uvria_glUniformMatrix2fv(int local,int quantidade,uint8_t transposta,const float *dados);
UVRIA_JOGO(glUniform1i) extern void uvria_glUniform1i(int local,int valor);
UVRIA_JOGO(glUniform1f) extern void uvria_glUniform1f(int local,float valor);
UVRIA_JOGO(glUniform3f) extern void uvria_glUniform3f(int local,float x,float y,float z);
UVRIA_JOGO(glUniform4f) extern void uvria_glUniform4f(int local,float x,float y,float z,float w);

/* _Z10SetUniformtiPv @0038c8f8
*/
void uvria_SetUniform(uint16_t tipo,int local,void *dados)
{
    if(local==-1)return;
    const float *v=dados;
    switch(tipo){
    case 0x1000:uvria_glUniformMatrix4fv(local,1,0,v);break;
    case 0x1404:uvria_glUniform1i(local,*(const int32_t *)dados);break;
    case 0x1406:uvria_glUniform1f(local,v[0]);break;
    case 0x8b51:uvria_glUniform3f(local,v[0],v[1],v[2]);break;
    case 0x8b52:uvria_glUniform4f(local,v[0],v[1],v[2],v[3]);break;
    case 0x8b5a:uvria_glUniformMatrix2fv(local,1,1,v);break;
    case 0x8b5b:uvria_glUniformMatrix3fv(local,1,1,v);break;
    case 0x8b5c:uvria_glUniformMatrix4fv(local,1,1,v);break;
    default:break;
    }
}
