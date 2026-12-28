/* Troféu e placa de substituição nas cenas pré-programadas. */
#include "uvria_CGfxNIS.h"
UVRIA_JOGO(_ZN7CGfxNIS10ms_bActiveE) extern uvria_MarcasCena uvria_CGfxNIS_ms_bActive;
UVRIA_JOGO(_ZN7CGfxNIS18ms_bUseWorldMatrixE) extern uvria_MarcasCena uvria_CGfxNIS_ms_bUseWorldMatrix;
UVRIA_JOGO(_ZN7CGfxNIS8ms_pPropE) extern uvria_AcessoriosCena uvria_CGfxNIS_ms_pProp;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN10CGfxTrophyC2Ev) extern uvria_TrofeuCena *uvria_CGfxTrophy_cria(uvria_TrofeuCena *);
UVRIA_JOGO(_ZN12CGfxSubBoardC1Ev) extern uvria_CGfxSubBoard *uvria_CGfxSubBoard_cria(uvria_CGfxSubBoard *);

/* _ZN7CGfxNIS4InitEv @00186a18
*/
void uvria_CGfxNIS_Init(void)
{
    uvria_CGfxNIS_ms_bActive.item[0]=false; uvria_CGfxNIS_ms_bActive.item[1]=false;
    uvria_CGfxNIS_ms_pProp.item[0]=(uvria_GfxPropPlacar *)uvria_CGfxTrophy_cria(uvria_novo(sizeof(uvria_TrofeuCena),0,0));
    uvria_CGfxNIS_ms_pProp.item[1]=(uvria_GfxPropPlacar *)uvria_CGfxSubBoard_cria(uvria_novo(sizeof(uvria_CGfxSubBoard),0,0));
}

/* _ZN7CGfxNIS8ShutdownEv @00186a7c */
void uvria_CGfxNIS_Shutdown(void)
{
    for(unsigned i=0;i<2;i++){ uvria_GfxPropPlacar *prop=uvria_CGfxNIS_ms_pProp.item[i];
        if(prop){ prop->vt->apaga(prop); uvria_CGfxNIS_ms_pProp.item[i]=NULL; }
    }
}

/* _ZN7CGfxNIS9SetActiveENS_8ENISPropEb @00186c20
*/
void uvria_CGfxNIS_SetActive(int tipo,bool ativo)
{
    uvria_CGfxNIS_ms_bActive.item[tipo]=ativo; uvria_CGfxNIS_ms_bUseWorldMatrix.item[tipo]=false;
}

/* _ZN7CGfxNIS14SetWorldMatrixENS_8ENISPropE12CXGSMatrix32 @00186c54
*/
void uvria_CGfxNIS_SetWorldMatrix(int tipo,uvria_CXGSMatrix32 matriz)
{
    uvria_GfxPropPlacar *prop=uvria_CGfxNIS_ms_pProp.item[tipo];
    if(prop){ prop->matriz=matriz; uvria_CGfxNIS_ms_bUseWorldMatrix.item[tipo]=true; }
}


