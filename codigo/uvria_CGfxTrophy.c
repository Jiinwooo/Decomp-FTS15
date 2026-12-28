#include "uvria_CGfxNIS.h"
UVRIA_JOGO(_ZTV10CGfxTrophy) extern const void *const uvria_vt_CGfxTrophy[];
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN8CGfxPropD2Ev) extern uvria_GfxPropPlacar *uvria_CGfxProp_destroi(uvria_GfxPropPlacar *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static uvria_TrofeuCena *encerrar(uvria_TrofeuCena *este){
    este->base.vt=(const uvria_GfxPropPlacarVT *)(uvria_vt_CGfxTrophy+2);
    if(este->base.modelo){uvria_CModelManager_FreeModel(este->base.modelo); este->base.modelo=NULL;}
    return (uvria_TrofeuCena *)uvria_CGfxProp_destroi(&este->base);
}

/* _ZN10CGfxTrophyD1Ev @0018cd80 */
uvria_TrofeuCena *uvria_CGfxTrophy_destroi(uvria_TrofeuCena *este)
{ return encerrar(este); }
/* _ZN10CGfxTrophyD0Ev @0018cdcc */
void uvria_CGfxTrophy_destroi_e_apaga(uvria_TrofeuCena *este)
{ encerrar(este); uvria_apaga(este); }

