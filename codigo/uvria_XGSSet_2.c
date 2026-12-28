/* Estado dos programas OpenGL; nenhuma chamada gráfica real
 * é efetuada pela prova diferencial. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint32_t vertice,pixel,programa;
    int32_t uniforms_vertice[64],uniforms_pixel[80];
    uint32_t fvf,tamanho_vertice;
} uvria_ShaderGL_2;
UVRIA_TAMANHO_FIXO(uvria_ShaderGL_2,0x254);
UVRIA_JOGO(XGS_Shaders) extern uvria_ShaderGL_2 uvria_XGS_Shaders[416];
UVRIA_JOGO(g_iCurrentVertexShader) extern int32_t uvria_g_iCurrentVertexShader;
UVRIA_JOGO(glUseProgram) extern void uvria_glUseProgram(uint32_t);
UVRIA_JOGO(_Z32XGSShader_DirtyConstantRegistersv) extern void uvria_XGSShader_DirtyConstantRegisters(void);
/* _Z18XGSSetVertexShaderii @0038bf40
*/
void uvria_XGSSetVertexShader(int indice,int ignorado)
{
    (void)ignorado;
    if(uvria_g_iCurrentVertexShader==indice)return;
    uvria_g_iCurrentVertexShader=indice;
    if(indice==-1)return;
    if(uvria_XGS_Shaders[indice].programa){
        uvria_glUseProgram(uvria_XGS_Shaders[indice].programa);
        uvria_XGSShader_DirtyConstantRegisters();
    }
}
