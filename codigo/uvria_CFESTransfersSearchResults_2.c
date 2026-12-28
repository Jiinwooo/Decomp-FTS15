/* Apresentação e propostas da lista de transferências. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
#include "uvria_TPlayerInfo.h"

UVRIA_JOGO(_ZN26CFESTransfersSearchResults9ms_pTableE) extern uvria_CFETable *uvria_CFESTransfersSearchResults_ms_pTable;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerInfoDialogE) extern uvria_CFEComponent *uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults14ms_bSetupTableE) extern bool uvria_CFESTransfersSearchResults_ms_bSetupTable;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alpha);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);

/* _ZN26CFESTransfersSearchResults6RenderEv @002636fc
*/
void uvria_CFESTransfersSearchResults_Render(uvria_CFEPanelScreen *este)
{
    (void)uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    (void)uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    if(uvria_CFESTransfersSearchResults_ms_pTable) {
        uvria_CFEScroller *r=uvria_CFEScreen_Scroller_Get(&este->tela,0);
        uvria_CFEComponent_SetScroller(&uvria_CFESTransfersSearchResults_ms_pTable->peca,r,&este->tela);
    }
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,2,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
    uvria_CFEComponent *d=uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
    d->vt->SetW(d,r.largura);
    d->vt->SetH(d,r.altura);
    uvria_CFEPanelScreen_Render(este,!uvria_CFESTransfersSearchResults_ms_bSetupTable,false,NULL,NULL);
}

typedef struct { int32_t tipo; } uvria_SearchCriteria_2;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults17m_tSelectedPlayerE) extern uvria_TPlayerInfo uvria_CFESTransfersSearchResults_m_tSelectedPlayer;
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_SearchCriteria_2 uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador,int32_t a,bool b);
UVRIA_JOGO(_ZN12CCompFinance14GetDesiredWageEP11TPlayerInfoi) extern int32_t uvria_CCompFinance_GetDesiredWage(uvria_TPlayerInfo *jogador,int32_t tipo);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8SetOfferEi) extern void uvria_CFEPlayerOfferDialog_SetOffer(int32_t valor);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog19SetPlayerInfoDialogEP19CFEPlayerInfoDialog17EPlayerDialogMode) extern void uvria_CFEPlayerOfferDialog_SetPlayerInfoDialog(uvria_CFEComponent *dialogo,int32_t modo);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9SetPlayerE11TPlayerInfob) extern void uvria_CFEPlayerOfferDialog_SetPlayer(uvria_TPlayerInfo jogador,bool liga);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults29PlayerBuyOfferConfirmCallbackEiPv) extern bool uvria_CFESTransfersSearchResults_PlayerBuyOfferConfirmCallback(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults30PlayerLoanOfferConfirmCallbackEiPv) extern bool uvria_CFESTransfersSearchResults_PlayerLoanOfferConfirmCallback(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog4InitEP11CMessageBox) extern void uvria_CFEPlayerOfferDialog_Init(void *caixa);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ShutdownEv) extern void uvria_CFEPlayerOfferDialog_Shutdown(void);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog6RenderEPv) extern void uvria_CFEPlayerOfferDialog_Render(void *dados);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog7ProcessEv) extern int32_t uvria_CFEPlayerOfferDialog_Process(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*resposta)(int32_t,void *),void *dados,void (*init)(void *),void (*shutdown)(void),void (*render)(void *),int32_t (*process)(void),const uvria_letra *titulo,int32_t tipo,bool modal);

/* _ZN26CFESTransfersSearchResults19CurrentPlayerBuyBidEPv @00262d04
*/
void uvria_CFESTransfersSearchResults_CurrentPlayerBuyBid(void *dados)
{
    if(uvria_CFESTransfersSearchResults_ms_pTable->selecao.y==-1) return;
    int32_t valor=uvria_CCompFinance_GetPlayerValue(&uvria_CFESTransfersSearchResults_m_tSelectedPlayer,-1,true);
    uvria_CFEPlayerOfferDialog_SetOffer(valor);
    uvria_CFEPlayerOfferDialog_SetPlayerInfoDialog(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog,2);
    uvria_CFEPlayerOfferDialog_SetPlayer(uvria_CFESTransfersSearchResults_m_tSelectedPlayer,uvria_CTransfers_ms_tSearchCriteria.tipo==1);
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSearchResults_PlayerBuyOfferConfirmCallback,dados,uvria_CFEPlayerOfferDialog_Init,uvria_CFEPlayerOfferDialog_Shutdown,uvria_CFEPlayerOfferDialog_Render,uvria_CFEPlayerOfferDialog_Process,NULL,1,false);
}

/* _ZN26CFESTransfersSearchResults20CurrentPlayerLoanBidEPv @00262e28
*/
void uvria_CFESTransfersSearchResults_CurrentPlayerLoanBid(void *dados)
{
    if(uvria_CFESTransfersSearchResults_ms_pTable->selecao.y==-1) return;
    int32_t valor=uvria_CCompFinance_GetDesiredWage(&uvria_CFESTransfersSearchResults_m_tSelectedPlayer,1);
    uvria_CFEPlayerOfferDialog_SetOffer(valor);
    uvria_CFEPlayerOfferDialog_SetPlayerInfoDialog(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog,3);
    uvria_CFEPlayerOfferDialog_SetPlayer(uvria_CFESTransfersSearchResults_m_tSelectedPlayer,false);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESTransfersSearchResults_PlayerLoanOfferConfirmCallback,dados,uvria_CFEPlayerOfferDialog_Init,uvria_CFEPlayerOfferDialog_Shutdown,uvria_CFEPlayerOfferDialog_Render,uvria_CFEPlayerOfferDialog_Process,NULL,1,false);
}

typedef struct {
    uvria_CFEPanelScreen tela;
    bool flag;
    uint8_t desconhecido_ed[3];
    void *dados;
} uvria_CFESTransfersSearchResults_2;
UVRIA_LAYOUT32(uvria_CFESTransfersSearchResults_2,dados,0xf0);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoBusca_2;
typedef struct { int32_t id,time; uint8_t desconhecido_8[0x34-8]; } uvria_ResultadoBusca_2;
typedef struct { uvria_ResultadoBusca_2 *resultados; int32_t modo; } uvria_PlayerSearchInfo_2;
typedef struct { uint8_t desconhecido_0[0x24]; uvria_letra nome[16]; } uvria_NomeBusca_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoBusca_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CGfxKits13BeginBuildKitEi) extern void uvria_CGfxKits_BeginBuildKit(int32_t time);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogC2Ev) extern uvria_CFEComponent *uvria_CFEPlayerInfoDialog_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t quantidade,float peso);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t quantos);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults10SetupTableEb) extern void uvria_CFESTransfersSearchResults_SetupTable(uvria_CFESTransfersSearchResults_2 *este,bool primeiro);
void uvria_CFESTransfersSearchResults_SetupPlayer(uvria_CFESTransfersSearchResults_2 *este);

/* _ZN26CFESTransfersSearchResults4InitEPvS0_ @00261684
*/
void uvria_CFESTransfersSearchResults_Init(uvria_CFESTransfersSearchResults_2 *este,void *dados,void *ignorado)
{
    (void)ignorado;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    este->dados=dados;
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxKits_BeginBuildKit(0);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x684,-1);
    uvria_CFESTransfersSearchResults_ms_pTable=NULL;
    if(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog) {
        uvria_CFEComponent *d=uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
        d->vt->destroi_e_apaga(d);
    }
    uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog=uvria_CFEPlayerInfoDialog_cria(uvria_novo(sizeof(uvria_CFEComponent),0,0));
    este->flag=false;
    uvria_CFEPanelScreen_AddPanel(&este->tela,3,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,12,1,1.0f);
    uvria_CFEScreen_Scroller_Init(&este->tela.tela,1);
    uvria_CFESTransfersSearchResults_SetupTable(este,true);
    uvria_CFESTransfersSearchResults_SetupPlayer(este);
}

UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerSearchInfoE) extern uvria_PlayerSearchInfo_2 *uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect) extern void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent *este,int32_t tipo,int32_t modo,uvria_TRect r);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,void *texturas,void *stats,int32_t qual,int32_t modo);

/* _ZN26CFESTransfersSearchResults11SetupPlayerEv @00261e4c
*/
void uvria_CFESTransfersSearchResults_SetupPlayer(uvria_CFESTransfersSearchResults_2 *este)
{
    uvria_ResultadoBusca_2 *r=&uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->resultados[uvria_CFESTransfersSearchResults_ms_pTable->selecao.y];
    int32_t time=r->time;
    if(!uvria_CDataBase_GetPlayerInfo(&uvria_CFESTransfersSearchResults_m_tSelectedPlayer,r->id,time,true,NULL,-1)) return;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    const uvria_NomeBusca_2 *nome=(const uvria_NomeBusca_2 *)&uvria_CFESTransfersSearchResults_m_tSelectedPlayer;
    uvria_CFEPanel_SetTitle(p,nome->nome);
    if(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog) {
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
        uvria_CFEPanel_NullComponent(p,uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog);
        if(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog) {
            uvria_CFEComponent *d=uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
            d->vt->destroi_e_apaga(d);
        }
        uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog=NULL;
    }
    uvria_CFEComponent *d=uvria_novo(sizeof(uvria_CFEComponent),0,0);
    uvria_CFEPlayerInfoDialog_cria(d);
    uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog=d;
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    uvria_TRect area=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
    uvria_CFEPlayerInfoDialog_Init(d,0,0,area);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    uvria_CFEPanel_AddComponent(p,d,0,0,0,true,true);
    uvria_CFEPlayerInfoDialog_SetupPlayer(d,time,&uvria_CFESTransfersSearchResults_m_tSelectedPlayer,0,NULL,NULL,-1,0);
}

UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_b3DPlayerRenderedE) extern bool uvria_CFESTransfersSearchResults_ms_b3DPlayerRendered;
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(void);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *,int32_t,bool);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9GetActiveEv) extern bool uvria_CFEPlayerOfferDialog_GetActive(void);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog15Get3DPlayerRectEv) extern uvria_TRect uvria_CFEPlayerOfferDialog_Get3DPlayerRect(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *,uvria_TRect *);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *);

