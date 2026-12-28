#include "uvria_CXGSBatchModelBin.h"
UVRIA_JOGO(_ZN13CXGSIndexListD1Ev) extern uvria_CXGSIndexList *uvria_CXGSIndexList_destroi(uvria_CXGSIndexList *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN17CXGSBatchModelBin20SetMaterialConstantsEiPKjPK14CXGSVector32x4 @0037d1a4
*/
void uvria_CXGSBatchModelBin_SetMaterialConstants(uvria_LoteConstantes *este,int total,const unsigned *chaves,const uvria_VetorConstante *valores)
{
    este->constantes=total>3 ? 3:total;
    for(int i=0;i<este->constantes;i++){este->chaves[i]=chaves[i]; este->valores[i]=valores[i];}
}

/* _ZN17CXGSBatchModelBinD2Ev @0037cd40 */
uvria_LoteConstantes *uvria_CXGSBatchModelBin_destroi(uvria_LoteConstantes *este)
{
    for(unsigned i=0;i<3;i++){ if(este->indices[i]) uvria_apaga(uvria_CXGSIndexList_destroi(este->indices[i])); este->indices[i]=NULL; este->destinos[i]=NULL; }
    return este;
}

