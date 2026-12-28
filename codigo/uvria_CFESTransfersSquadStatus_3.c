/* Interface de elenco no mercado: tabelas e rolagem. */
#include "uvria_CFESLineup_3.h"
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus8ms_pTeamE) extern uvria_CTeam *uvria_CFESTransfersSquadStatus_time;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus13ms_pTeamTableE) extern uvria_CFETeamTable_3 *uvria_CFESTransfersSquadStatus_tabela;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus15ms_iPlayerCountE) extern int32_t uvria_CFESTransfersSquadStatus_total_jogadores;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus22ms_tTableSelectionInfoE) extern uvria_Selecao_escalacao_3 uvria_CFESTransfersSquadStatus_selecao;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus18ms_bUpdateScrollerE) extern bool uvria_CFESTransfersSquadStatus_atualiza_rolagem;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetTeamIDEv) extern int32_t uvria_CTeamManagement_GetTeamID(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFETeamTableC2EP5CTeamjbb) extern uvria_CFETeamTable_3 *uvria_CFETeamTable_cria(uvria_CFETeamTable_3 *este,uvria_CTeam *time,uint32_t flags,bool a,bool b);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN12CFETeamTable17NewSelectionEventE16eFETeamTableTypeii) extern void uvria_CFETeamTable_NewSelectionEvent(uvria_CFETeamTable_3 *este,int32_t tipo,int32_t indice,int32_t outro);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable12SetTitleRectEffff) extern void uvria_CFETable_SetTitleRect(uvria_CFETable *este,float x,float y,float w,float h);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *texto);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 area,float velocidade);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t qual);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
static void remove_tabela(uvria_CFEPanelScreen *tela,uvria_CFETable **campo,int32_t c,int32_t l)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(tela,c,l);
    uvria_CFETable *t=*campo;
    uvria_CFEPanel_NullComponent(p,t?&t->peca:NULL);
    t=*campo;
    if(t)t->peca.vt->destroi_e_apaga(&t->peca);
    *campo=NULL;
}
static void remove_antigas(uvria_CFEPanelScreen *tela)
{
    if(!uvria_CFESTransfersSquadStatus_tabela)return;
    remove_tabela(tela,&uvria_CFESTransfersSquadStatus_tabela->principal,0,0);
    remove_tabela(tela,&uvria_CFESTransfersSquadStatus_tabela->reservas,3,0);
    if(uvria_CFESTransfersSquadStatus_tabela->suplementar)remove_tabela(tela,&uvria_CFESTransfersSquadStatus_tabela->suplementar,3,0);
    if(uvria_CFESTransfersSquadStatus_tabela)uvria_CFESTransfersSquadStatus_tabela->peca.vt->destroi_e_apaga(&uvria_CFESTransfersSquadStatus_tabela->peca);
    uvria_CFESTransfersSquadStatus_tabela=NULL;
}

static void cria_tabelas(bool reinicia)
{
    uvria_CTeamManagement *m=uvria_CTeam_GetTeamMan(uvria_CFESTransfersSquadStatus_time);
    (void)uvria_CTeamManagement_GetTeamID(m);
    uvria_CTeamLineup *escalacao=uvria_CTeamManagement_GetLineup(m);
    uvria_CFESTransfersSquadStatus_total_jogadores=uvria_CTeamLineup_GetNumPlayers(escalacao);
    uvria_CFETeamTable_3 *t=uvria_novo(sizeof *t,0,0);
    uint32_t flags=uvria_CFESTransfersSquadStatus_total_jogadores>18?0x167u:0x163u;
    uvria_CFESTransfersSquadStatus_tabela=uvria_CFETeamTable_cria(t,uvria_CFESTransfersSquadStatus_time,flags,false,true);
    int32_t tipo=0,indice=0;
    if(reinicia)uvria_CFETable_SetSelection(uvria_CFESTransfersSquadStatus_tabela->principal,0,0);
    else {
        tipo=uvria_CFESTransfersSquadStatus_selecao.tipo;
        indice=uvria_CFESTransfersSquadStatus_selecao.indice;
    }
    uvria_CFETeamTable_NewSelectionEvent(uvria_CFESTransfersSquadStatus_tabela,tipo,indice,0);
    uvria_CFESTransfersSquadStatus_atualiza_rolagem=true;
}
static void titulo_tabela(uvria_CFETable *t,uvria_CFEPanel *p,bool segundo)
{
    float x=uvria_CFEComponent_GetDrawX(&p->peca);
    float y=segundo?-1.0f:uvria_CFEComponent_GetDrawY(&p->peca);
    float w=uvria_CFEComponent_GetDrawW(&p->peca);
    uvria_CFETable_SetTitleRect(t,x+1.0f,y,w-1.0f,-1.0f);
}
static void monta_principal(uvria_CFEPanelScreen *tela)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(tela,0,0);
    uvria_CFEPanel_AddComponent(p,&uvria_CFESTransfersSquadStatus_tabela->principal->peca,0.0f,20.0f,0,true,false);
    titulo_tabela(uvria_CFESTransfersSquadStatus_tabela->principal,p,false);
    uvria_CFEComponent *c=&uvria_CFESTransfersSquadStatus_tabela->principal->peca;
    void (*altura)(uvria_CFEComponent*,float)=c->vt->SetH;
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    altura(c,(h-20.0f)-1.0f);
    const uvria_letra *titulo=uvria_FTSstring(0x255);
    uvria_CFEPanel_SetTitle(p,titulo);
}
static void rolagem_suplementar(uvria_CFEPanelScreen *tela)
{
    uvria_CFEScreen_Scroller_Init(&tela->tela,1);
    float x=uvria_CFEComponent_GetDrawX(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    float y=uvria_CFEComponent_GetDrawY(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    float w=uvria_CFEComponent_GetDrawW(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    float h=uvria_CFEComponent_GetDrawH(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    uvria_CFEScreen_Scroller_SetScrollableArea(&tela->tela,0,x,y,w,h+20.0f);
    x=uvria_CFEComponent_GetDrawX(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    y=uvria_CFEComponent_GetDrawY(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    w=uvria_CFEComponent_GetDrawW(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(tela,3,0);
    float topo=uvria_CFEComponent_GetDrawY(&p->peca);
    p=uvria_CFEPanelScreen_GetPanel(tela,3,0);
    h=uvria_CFEComponent_GetDrawH(&p->peca);
    float y2=uvria_CFEComponent_GetDrawY(&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca);
    uvria_CFEScreen_Scroller_SetTouchableArea(&tela->tela,0,x,y,w,((topo+h)-y2)-1.0f);
    uvria_CFEScreen_Scroller_SetStyle(&tela->tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
    uvria_CFEComponent *c=&uvria_CFESTransfersSquadStatus_tabela->suplementar->peca;
    uvria_CFEScroller *rolagem=uvria_CFEScreen_Scroller_Get(&tela->tela,0);
    uvria_CFEComponent_SetScroller(c,rolagem,&tela->tela);
}
static void monta_reservas(uvria_CFEPanelScreen *tela)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(tela,3,0);
    uvria_CFEPanel_AddComponent(p,&uvria_CFESTransfersSquadStatus_tabela->reservas->peca,0.0f,20.0f,0,true,false);
    titulo_tabela(uvria_CFESTransfersSquadStatus_tabela->reservas,p,false);
    const uvria_letra *titulo=uvria_FTSstring(0x28e);
    uvria_CFEPanel_SetTitle(p,titulo);
    uvria_CFETable *t=uvria_CFESTransfersSquadStatus_tabela->suplementar;
    if(t) {
        float h=uvria_CFEComponent_GetDrawH(&uvria_CFESTransfersSquadStatus_tabela->reservas->peca);
        uvria_CFEPanel_AddComponent(p,&t->peca,0.0f,h+20.0f,0,true,false);
        titulo_tabela(uvria_CFESTransfersSquadStatus_tabela->suplementar,p,true);
        if(uvria_CFESTransfersSquadStatus_tabela->suplementar)rolagem_suplementar(tela);
    }
}

/* _ZN24CFESTransfersSquadStatus11SetupTablesEP14CFEPanelScreenb @00263d20
*/
void uvria_CFESTransfersSquadStatus_SetupTables(uvria_CFEPanelScreen *tela,bool reinicia)
{
    uvria_CTeam *time=uvria_CFESTransfersSquadStatus_time;
    uvria_TPlayerInfo *jogadores=time->jogadores;
    int32_t id=uvria_CSeason_GetUserTeamID();
    uvria_CTeamManagement *m=uvria_CSeason_GetTeamManagement();
    uvria_CDataBase_ExpandTeam(time,jogadores,NULL,id,m,-1,false,0);
    remove_antigas(tela);
    cria_tabelas(reinicia);
    monta_principal(tela);
    monta_reservas(tela);
}
