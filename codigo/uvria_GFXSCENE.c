/* Instala a biblioteca de materiais compartilhada pelas cenas. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(dado_006c369c) extern const char *uvria_categoriasMateriaisCena[4];
UVRIA_JOGO(_ZN10CXGSMatLib10LoadMatLibEPKciPS1_S1_Pb) extern void uvria_CXGSMatLib_LoadMatLib(const char *,int,const char **,const char *,bool *);
/* _Z13GFXSCENE_Initv @0018a178 */
void uvria_GFXSCENE_Init(void)
{
    uvria_CXGSMatLib_LoadMatLib("Data/shaders.xmat",4,uvria_categoriasMateriaisCena,"Data",NULL);
}
