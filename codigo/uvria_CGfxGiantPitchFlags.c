#include "uvria_CXGSTextureManager.h"
typedef struct {uvria_EntradaTextura *entradas; int usados,capacidade;} uvria_TabelaBandeiras;
UVRIA_LAYOUT32(uvria_TabelaBandeiras,capacidade,8);
UVRIA_JOGO(XGS_pTex) extern uvria_TabelaBandeiras *uvria_XGS_pTex;
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags13ms_iHomeTexIDE) extern int uvria_bandeira_mandante;
UVRIA_JOGO(_ZN19CGfxGiantPitchFlags13ms_iAwayTexIDE) extern int uvria_bandeira_visitante;

/* _ZN19CGfxGiantPitchFlags24GiantPitchFlagMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv @0016c074
*/
void uvria_CGfxGiantPitchFlags_GiantPitchFlagMaterialCB(const void *lib,int material,uvria_CXGSTexture **textura,const bool *mandante)
{
    (void)lib; (void)material;
    int indice=*mandante ? uvria_bandeira_mandante : uvria_bandeira_visitante;
    *textura=indice>=0 && indice<uvria_XGS_pTex->capacidade ? uvria_XGS_pTex->entradas[indice].textura : NULL;
}


