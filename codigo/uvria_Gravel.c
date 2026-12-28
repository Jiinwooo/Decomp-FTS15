/* Textura para a unidade secundária do material da pista. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Textura_pista uvria_Textura_pista;
UVRIA_JOGO(GFXPITCH_pPatternTex) extern uvria_Textura_pista *uvria_GFXPITCH_pPatternTex;
/* _Z16GravelMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv @0016eda4
*/
void uvria_GravelMaterialCB(const void *material,int unidade,uvria_Textura_pista **destino,void *dados)
{
    (void)material;(void)dados;if(unidade==1)*destino=uvria_GFXPITCH_pPatternTex;
}
