/* Montagem visual da tabela dos resultados fornecidos pela busca existente. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
typedef struct { uvria_CFETable tabela; uint8_t restante[8]; } uvria_TabelaBusca_3;
UVRIA_TAMANHO32(uvria_TabelaBusca_3,0x118);
typedef struct { uint8_t registro[0x34]; } uvria_RegistroBusca_3;
typedef struct {
    uvria_RegistroBusca_3 *registros;
    int32_t estado,total;
    uint8_t restante[8];
} uvria_ResultadoBusca_3;
UVRIA_LAYOUT32(uvria_ResultadoBusca_3,total,8);
UVRIA_TAMANHO32(uvria_ResultadoBusca_3,0x14);
typedef struct {uint8_t anterior[0x8be4 + UVRIA_PONTEIROS(6)]; int32_t moeda;} uvria_PerfilBusca_3;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilBusca_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults9ms_pTableE) extern uvria_TabelaBusca_3 *uvria_CFESTransfersSearchResults_ms_pTable;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerSearchInfoE) extern uvria_ResultadoBusca_3 *uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
UVRIA_JOGO(_ZN10CTransfers25ms_tAsyncPlayerSearchInfoE) extern uvria_ResultadoBusca_3 uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *,uvria_CFEComponent *);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFETable16SetHighlightTypeE10EGroupType) extern void uvria_CFETable_SetHighlightType(uvria_CFETable *,int32_t);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *,int32_t,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *,int32_t,int32_t,const uvria_letra *,bool,int32_t);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable *,int32_t,int32_t,int32_t,int32_t,float,uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN8CFETable22SetCustomRowRenderDataEiPvi) extern void uvria_CFETable_SetCustomRowRenderData(uvria_CFETable *,int32_t,void *,int32_t);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *,int32_t,int32_t);
UVRIA_JOGO(_ZN10CTransfers9GetSortedEv) extern int32_t uvria_CTransfers_GetSorted(void);
UVRIA_JOGO(_ZN8CFETable15SetSortedColumnEib) extern void uvria_CFETable_SetSortedColumn(uvria_CFETable *,int32_t,bool);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *,uint32_t,int32_t,int32_t,uvria_CXGSVector32x2,float);
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *,int32_t,float);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *,uvria_CFEScroller *,uvria_CFEScreen *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);

static uvria_CFETable *tabela(void){return &uvria_CFESTransfersSearchResults_ms_pTable->tabela;}
static int32_t remove_tabela(uvria_CFEPanelScreen *este)
{
    if(!uvria_CFESTransfersSearchResults_ms_pTable)return -1;
    int32_t selecao=tabela()->selecao.x;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,0,0);
    uvria_CFEPanel_NullComponent(p,&tabela()->peca);
    if(selecao<0)selecao=-1;
    if(uvria_CFESTransfersSearchResults_ms_pTable)tabela()->peca.vt->destroi_e_apaga(&tabela()->peca);
    uvria_CFESTransfersSearchResults_ms_pTable=NULL;
    uvria_CGfxPlayer_FreeKits();
    return selecao;
}
static void monta_tabela(void)
{
    uvria_TabelaBusca_3 *mem=uvria_novo(sizeof *mem,0,0);
    uvria_CFESTransfersSearchResults_ms_pTable=(uvria_TabelaBusca_3 *)uvria_CFETable_cria(&mem->tabela,uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->total,5,2,0,NULL);
    uvria_CFETable_SetHighlightType(tabela(),2);
    static const float larguras[2][5]={{88.0f,60.0f,26.0f,26.0f,36.0f},{98.0f,64.0f,36.0f,48.0f,32.0f}};
    for(int32_t i=0;i<5;i++)uvria_CFETable_SetColWidth(tabela(),i,larguras[uvria_MP_cMyProfile.moeda==5][i]);
    uvria_CFETable_SetRowHeight(tabela(),-2,uvria_CContext_s_fViewportHeight*0.0625f);
    static const int32_t colunas[]={0,1,2,4,3};
    static const int32_t rotulos[]={0x236,0xb1,0x1ac,0x244,0x1ab};
    for(int32_t i=0;i<5;i++){
        uvria_CFETable *t=tabela();
        const uvria_letra *texto=uvria_FTSstring(rotulos[i]);
        uvria_CFETable_SetCellLabel(t,colunas[i],-1,texto,true,0);
    }
    static const int32_t ordem_atributos[]={0,1,3,2,4};
    for(int32_t i=0;i<5;i++){
        int32_t c=ordem_atributos[i];
        uvria_CFETable_SetCellTextAttr(tabela(),c,-2,0,1,1.0f,c==2?0xff242424u:UINT32_MAX,0,-1.0f);
    }
    for(int32_t i=0;i<uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->total;i++)
        uvria_CFETable_SetCustomRowRenderData(tabela(),i,&uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->registros[i],1);
}
static void monta_rolagem(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,0,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela,0,r.x,r.y+20.0f,r.largura,(r.altura-2.0f)-20.0f);
    if(uvria_CFEComponent_GetDrawH(&tabela()->peca)>r.altura-20.0f){
        float h=uvria_CFEComponent_GetDrawH(&tabela()->peca);
        uvria_CFEScreen_Scroller_SetScrollableArea(&este->tela,0,r.x,r.y,r.largura,(h+20.0f)-20.0f);
        uvria_CFEScreen_Scroller_SetStyle(&este->tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
        uvria_CFEScreen_Scroller_SetOffset(&este->tela,0,0.0f);
        uvria_CFETable *t=tabela();
        uvria_CFEScroller *s=uvria_CFEScreen_Scroller_Get(&este->tela,0);
        uvria_CFEComponent_SetScroller(&t->peca,s,&este->tela);
    }
}
/* _ZN26CFESTransfersSearchResults10SetupTableEb @00261790
*/
void uvria_CFESTransfersSearchResults_SetupTable(uvria_CFEPanelScreen *este,bool manter_ordem)
{
    uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo=&uvria_CTransfers_ms_tAsyncPlayerSearchInfo;
    int32_t selecao=remove_tabela(este);
    if(!uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->total)return;
    monta_tabela();
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,0,0);
    uvria_CFEPanel_AddComponent(p,&tabela()->peca,0,0,0,true,false);
    p=uvria_CFEPanelScreen_GetPanel(este,2,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca),temporario;
    uvria_XMATH_SetupRect(&temporario,r.x,r.y+16.0f,r.largura,r.altura-32.0f);
    uvria_CFETable_SetSelection(tabela(),0,0);
    int32_t ordem=uvria_CTransfers_GetSorted();
    if(manter_ordem)uvria_CFETable_SetSortedColumn(tabela(),selecao,ordem!=-1);
    monta_rolagem(este);
}
