/* Placa de substituição: camisas, acréscimos, modelo e callback de material. */
#include "uvria_CGfxSubBoard.h"
UVRIA_JOGO(_ZTV12CGfxSubBoard) extern const void *const uvria_vt_CGfxSubBoard[];
UVRIA_JOGO(_ZN8CGfxPropC1Ev) extern uvria_GfxPropPlacar *uvria_CGfxProp_cria(uvria_GfxPropPlacar *);
UVRIA_JOGO(_ZN8CGfxPropD2Ev) extern uvria_GfxPropPlacar *uvria_CGfxProp_destroi(uvria_GfxPropPlacar *);
UVRIA_JOGO(_ZN8CGfxProp6RenderEb) extern void uvria_CGfxProp_Render(uvria_GfxPropPlacar *,bool);
UVRIA_JOGO(_ZN13CModelManager9LoadModelEPKcS1_15EModelLoadFlagsbb) extern void *uvria_CModelManager_LoadModel(const char *,const char *,int,bool,bool);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN12CGfxSubBoard13ms_iAddedTimeE) extern int uvria_placar_acrescimo;
UVRIA_JOGO(_ZN12CGfxSubBoard15ms_iSubOnNumberE) extern int uvria_placar_entra;
UVRIA_JOGO(_ZN12CGfxSubBoard16ms_iSubOffNumberE) extern int uvria_placar_sai;
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_JogadoresPlacar uvria_placar_jogadores;
UVRIA_JOGO(tGame) extern uvria_JogoPlacar uvria_tGame;
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *,int);
UVRIA_JOGO(_ZN12CGfxSubBoard12LoadTexturesEv) extern void uvria_CGfxSubBoard_LoadTextures(void);
UVRIA_JOGO(_ZN12CGfxSubBoard25PreRenderMaterialCallbackEPK12CXGSMatLibIDiRP11CXGSTexturePv) extern void uvria_CGfxSubBoard_PreRenderMaterialCallback(const void *,int,void **,void *);
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const void *,int,void **,void *),void *,void *,void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static uvria_GfxPropPlacar *encerrar(uvria_CGfxSubBoard *este){
    este->base.vt=(const uvria_GfxPropPlacarVT *)(uvria_vt_CGfxSubBoard+2);
    if(este->base.modelo){ uvria_CModelManager_FreeModel(este->base.modelo); este->base.modelo=NULL; }
    return uvria_CGfxProp_destroi(&este->base);
}
static unsigned camisa(const uvria_TPlayerInfo *j){
    /* O cabeçalho compartilhado da ficha ainda agrupa os bytes 0x54..0x67. */
    enum { INDICE_CAMISA=1 }; return j->desconhecido_54[INDICE_CAMISA];
}

/* _ZN12CGfxSubBoard19SetPlayerSubPlayersEiii @0018c5bc
*/
void uvria_CGfxSubBoard_SetPlayerSubPlayers(int equipe,int entra,int sai)
{
    const uvria_CTeam *time=&uvria_tGame.times[equipe];
    const uvria_TPlayerInfo *a=uvria_CTeam_GetPlayerInfoByID(time,entra);
    const uvria_TPlayerInfo *b=uvria_CTeam_GetPlayerInfoByID(time,sai);
    uvria_placar_entra=camisa(a); uvria_placar_sai=camisa(b); uvria_placar_acrescimo=-1;
    uvria_CGfxSubBoard_LoadTextures();
}

/* _ZN12CGfxSubBoard6RenderEb @0018c7c0 */
void uvria_CGfxSubBoard_Render(uvria_CGfxSubBoard *este,bool modo)
{
    (void)modo;
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxSubBoard_PreRenderMaterialCallback,NULL,NULL,este);
    uvria_CGfxProp_Render(&este->base,false); uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,este);
}
/* _ZN12CGfxSubBoardC1Ev @0018c138 */
uvria_CGfxSubBoard *uvria_CGfxSubBoard_cria(uvria_CGfxSubBoard *este){
    uvria_CGfxProp_cria(&este->base); este->base.vt=(const uvria_GfxPropPlacarVT *)(uvria_vt_CGfxSubBoard+2);
    este->base.modelo=uvria_CModelManager_LoadModel("PKG:/Data/models/subsboard/subsboard.xgm","PKG:/Data/models/subsboard",0,false,false);
    este->base.jogador=uvria_placar_jogadores.jogadores[22]; uvria_placar_sai=0; uvria_placar_entra=0; return este;
}
/* _ZN12CGfxSubBoardD1Ev @0018c1d8 */
uvria_CGfxSubBoard *uvria_CGfxSubBoard_destroi(uvria_CGfxSubBoard *este){ return (uvria_CGfxSubBoard *)encerrar(este); }
/* _ZN12CGfxSubBoardD0Ev @0018c224 */
void uvria_CGfxSubBoard_destroi_e_apaga(uvria_CGfxSubBoard *este){ encerrar(este); uvria_apaga(este); }


/* _ZN12CGfxSubBoard12SetAddedTimeEi @0018c278 */
void uvria_CGfxSubBoard_SetAddedTime(int minutos)
{
    uvria_placar_acrescimo=minutos; uvria_CGfxSubBoard_LoadTextures();
}


