/* Liberação de programa gráfico e invalidação de constantes. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint32_t vertice,pixel,programa;
    int32_t uniforms_vertice[64],uniforms_pixel[80];
    uint32_t fvf,tamanho_vertice;
} uvria_ShaderGL_2;
UVRIA_TAMANHO_FIXO(uvria_ShaderGL_2,0x254);
UVRIA_JOGO(XGS_Shaders) extern uvria_ShaderGL_2 uvria_XGS_Shaders[416];
UVRIA_JOGO(g_iShaderHash) extern uint32_t uvria_g_iShaderHash[416];
UVRIA_JOGO(g_tShaderConstantFlags) extern uint32_t uvria_g_tShaderConstantFlags[416][4];
UVRIA_JOGO(glDeleteShader) extern void uvria_glDeleteShader(uint32_t);
UVRIA_JOGO(glDeleteProgram) extern void uvria_glDeleteProgram(uint32_t);
/* _Z13XGSFreeShaderi @0038c0a4
 * Limite derivado da própria tabela. Um mutante que permite o 417º
 * elemento pode ler zeros fora do objeto no emulador; ensaio Clang/ASan
 * complementar rejeita a leitura fora do vetor no índice 416.
*/
void uvria_XGSFreeShader(int indice)
{
    if((uint32_t)indice>=sizeof uvria_g_iShaderHash/sizeof *uvria_g_iShaderHash||!uvria_g_iShaderHash[indice])return;
    uvria_g_iShaderHash[indice]=0;
    uvria_ShaderGL_2 *s=&uvria_XGS_Shaders[indice];
    if(indice>=8&&s->programa){
        uvria_glDeleteShader(s->pixel);
        uvria_glDeleteShader(s->vertice);
        uvria_glDeleteProgram(s->programa);
    }
    s->programa=0;
    memset(uvria_g_tShaderConstantFlags[indice],0,sizeof uvria_g_tShaderConstantFlags[indice]);
}
