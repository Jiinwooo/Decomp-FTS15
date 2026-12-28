/* Constante RGBA do shader de sombras. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t dados[32],iluminada;} uvria_Sombreado_cfg;
typedef struct {float r,g,b,a;} uvria_Registro_sombra;
UVRIA_JOGO(GFXSPEC_pSpecification) extern const uvria_Sombreado_cfg *uvria_GFXSPEC_pSpecification;
/* _Z16ShadowConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @00177c2c
*/
void uvria_ShadowConstantCB(const void *material,const void *textura,uvria_Registro_sombra *registro,void *dados)
{
    (void)material;(void)textura;(void)dados;
    if(uvria_GFXSPEC_pSpecification->iluminada)*registro=(uvria_Registro_sombra){1,1,1,1};else *registro=(uvria_Registro_sombra){0,0,0,0.15f};
}
