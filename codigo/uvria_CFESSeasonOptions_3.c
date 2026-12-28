/* Inicialização das páginas de consulta da temporada. */
#include "uvria_CFESSeasonOptions_3.h"
#include "uvria_CSeasonSchedule.h"
typedef struct {uint8_t dados[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_Contexto_temporada_3;
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_temporada_3 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN17CFESSeasonOptions13m_eTournIndexE) extern int32_t uvria_CFESSeasonOptions_torneio;
UVRIA_JOGO(_ZN17CFESSeasonOptions12m_eMatchTypeE) extern int32_t uvria_CFESSeasonOptions_partida;
UVRIA_JOGO(_ZN17CFESSeasonOptions14m_bHaveResultsE) extern bool uvria_CFESSeasonOptions_tem_resultados;
UVRIA_JOGO(_ZN17CFESSeasonOptions16m_bPrevMatchTypeE) extern bool uvria_CFESSeasonOptions_tem_anterior;
UVRIA_JOGO(_ZN17CFESSeasonOptions16m_ePrevMatchTypeE) extern int32_t uvria_CFESSeasonOptions_partida_anterior;
UVRIA_JOGO(_ZN17CFESSeasonOptions17m_ePrevTournIndexE) extern int32_t uvria_CFESSeasonOptions_torneio_anterior;
UVRIA_JOGO(_ZN17CFESSeasonOptions21m_bPlayedMatchOfTournE) extern bool uvria_CFESSeasonOptions_jogou;
UVRIA_JOGO(_ZN17CFESSeasonOptions25m_bPlayedMatchOfPrevTournE) extern bool uvria_CFESSeasonOptions_jogou_anterior;
UVRIA_JOGO(iSeasonMenuOptions) extern int32_t uvria_iSeasonMenuOptions[5];
UVRIA_JOGO(_ZN17CFESSeasonOptions7m_pMenuE) extern uvria_Menu_temporada_3 *uvria_CFESSeasonOptions_menu;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_temporada_3 *uvria_CFEPanelMenu_cria(uvria_Menu_temporada_3 *este,uvria_CFEPanel **paineis,const int32_t *titulos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t indice);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
UVRIA_JOGO(_ZN11CTournament6IsOverEv) extern bool uvria_CTournament_IsOver(uvria_CTournament *este);
UVRIA_JOGO(_Z16MCU_GetMatchType16ETournamentIndex) extern int32_t uvria_MCU_GetMatchType(int32_t indice);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason38GetSpecificTournamentPrevTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi) extern void uvria_CSeason_GetSpecificTournamentPrevTurnMatchInfo(int32_t indice,uvria_TTurnInfo *info,int32_t *turno);
UVRIA_JOGO(_ZN7CSeason7GetTurnEv) extern int32_t uvria_CSeason_GetTurn(void);
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_TTurnInfo *info,int32_t turno);
UVRIA_JOGO(_Z17MCU_GetIsCupMatch18EScheduleMatchType) extern bool uvria_MCU_GetIsCupMatch(int32_t partida);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(uvria_CTournament *este,int32_t time);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV16CFESeasonResults) extern const void *const uvria_vt_CFESeasonResults[];
UVRIA_JOGO(_ZTV17CFESeasonFixtures) extern const void *const uvria_vt_CFESeasonFixtures[];
UVRIA_JOGO(_ZN16CFESeasonResults4InitEP8CFEPanel) extern void uvria_CFESeasonResults_Init(uvria_CFESeasonResults *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN17CFESeasonFixtures4InitEP8CFEPanel) extern void uvria_CFESeasonFixtures_Init(uvria_CFESeasonFixtures *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 area,float velocidade);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t qual);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);

static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static void desativa_opcao(int32_t i)
{
    uvria_Menu_temporada_3 *m=uvria_CFESSeasonOptions_menu;
    m->opcoes[i].desconhecido_8[1]=1;
    m->paineis[i]->desconhecido_155[0]=1;
}
static void inicializa_menu(uvria_CFESSeasonOptions_3 *este)
{
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,5,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);
    (void)uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_Paineis_temporada_3 *p=uvria_novo_vetor(sizeof *p,0,0);
    memset(p,0,sizeof *p);
    for(int32_t i=0;i<5;i++)p->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,i);
    uvria_CFESSeasonOptions_torneio=uvria_CSeason_GetDisplayTournamentIndex();
    uvria_iSeasonMenuOptions[2]=uvria_CFESSeasonOptions_torneio==0?0x849:0x914;
    uvria_Menu_temporada_3 *m=uvria_novo(sizeof *m,0,0);
    uvria_CFESSeasonOptions_menu=uvria_CFEPanelMenu_cria(m,p->itens,uvria_iSeasonMenuOptions,5,90,true,-1);
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    uvria_CTournament *t=uvria_CSeason_GetSpecificTournament(uvria_CFESSeasonOptions_torneio);
    const uvria_letra *nome=uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(t),false);
    uvria_CFETitle_Setup_texto(titulo,nome,-1);
    if(uvria_CTournament_IsOver(uvria_CSeason_GetSpecificTournament(uvria_CFESSeasonOptions_torneio)))desativa_opcao(1);
}
static void tipo_anterior(void)
{
    switch(uvria_CFESSeasonOptions_partida){
        case 0x10:uvria_CFESSeasonOptions_tem_anterior=true;uvria_CFESSeasonOptions_partida_anterior=4;uvria_CFESSeasonOptions_torneio_anterior=1;break;
        case 0x20:uvria_CFESSeasonOptions_tem_anterior=true;uvria_CFESSeasonOptions_partida_anterior=8;uvria_CFESSeasonOptions_torneio_anterior=2;break;
        case 0x400:uvria_CFESSeasonOptions_tem_anterior=true;uvria_CFESSeasonOptions_partida_anterior=1;uvria_CFESSeasonOptions_torneio_anterior=0;break;
        case 0x800:uvria_CFESSeasonOptions_tem_anterior=true;uvria_CFESSeasonOptions_partida_anterior=0x400;uvria_CFESSeasonOptions_torneio_anterior=11;break;
        default:uvria_CFESSeasonOptions_tem_anterior=false;break;
    }
}
static void atualiza_opcoes(void)
{
    uvria_CFESSeasonOptions_partida=uvria_MCU_GetMatchType(uvria_CFESSeasonOptions_torneio);
    int32_t rodada=uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(uvria_CFESSeasonOptions_torneio));
    uvria_CFESSeasonOptions_tem_resultados=true;
    if(!rodada) {
        int32_t turno=-1;
        uvria_TTurnInfo info={UINT32_MAX,-1,-1,UINT32_MAX};
        uvria_CSeason_GetSpecificTournamentPrevTurnMatchInfo(uvria_CFESSeasonOptions_torneio,&info,&turno);
        uvria_CFESSeasonOptions_tem_resultados=info.desconhecido_4==1;
    }
    tipo_anterior();
    uvria_CFESSeasonOptions_jogou=false;
    uvria_CFESSeasonOptions_jogou_anterior=false;
    for(int32_t i=0;i<uvria_CSeason_GetTurn();i++){
        uvria_TTurnInfo info={UINT32_MAX,-1,-1,UINT32_MAX};
        uvria_CSeason_GetTurnMatchInfo(&info,i);
        if(info.jogos==(uint32_t)uvria_CFESSeasonOptions_partida)uvria_CFESSeasonOptions_jogou=true;
        else if(uvria_CFESSeasonOptions_tem_anterior&&info.jogos==(uint32_t)uvria_CFESSeasonOptions_partida_anterior)uvria_CFESSeasonOptions_jogou_anterior=true;
    }
    if(uvria_MCU_GetIsCupMatch(uvria_CFESSeasonOptions_partida)&&!uvria_CFESSeasonOptions_tem_anterior)desativa_opcao(2);
    if(!uvria_CFESSeasonOptions_jogou&&!uvria_CFESSeasonOptions_jogou_anterior){
        desativa_opcao(0);desativa_opcao(3);desativa_opcao(4);
    }
    uvria_CTournament *t=uvria_CSeason_GetSpecificTournament(uvria_CFESSeasonOptions_torneio);
    if(!uvria_CTournament_DidTeamEnter(t,uvria_CSeason_GetUserTeamID()))desativa_opcao(3);
}
static void rolagem_vincula(uvria_CFESSeasonOptions_3 *este,uvria_CFEComponent *c,uint32_t i)
{
    uvria_CFEScroller *r=uvria_CFEScreen_Scroller_Get(&este->tela.tela,i);
    uvria_CFEComponent_SetScroller(c,r,&este->tela.tela);
    uvria_CFEComponent_Scroller_Process_Component(c);
    uvria_CFEScreen_Scroller_SetStyle(&este->tela.tela,i,1,0,
        (uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
}
static void pagina_resultados(uvria_CFESSeasonOptions_3 *este,uvria_CFEPanel *p)
{
    if(!uvria_CFESSeasonOptions_jogou)uvria_CSeason_SetDisplayTournIndex(uvria_CFESSeasonOptions_torneio_anterior);
    este->selecao=0;
    uvria_CFESeasonResults *r=uvria_novo(sizeof *r,0,0);
    memset(r,0,sizeof *r);uvria_CFEComponent_cria(&r->peca);
    r->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESeasonResults+2);
    este->resultados=r;
    uvria_CFESeasonResults_Init(r,p);
    int32_t total=este->resultados->total;
    uvria_CFEScreen_Scroller_Init(&este->tela.tela,(uint32_t)total);
    for(int32_t i=0;i<total;i++){
        uvria_CFEComponent *c=&este->resultados->tabelas[i]->peca;
        int32_t h=trunca(uvria_CFEComponent_GetDrawH(c)+20.0f);
        int32_t hp=trunca(uvria_CFEComponent_GetDrawH(&p->peca));
        if(h<=hp)continue;
        float x=uvria_CFEComponent_GetDrawX(&p->peca),y=uvria_CFEComponent_GetDrawY(&p->peca),w=uvria_CFEComponent_GetDrawW(&p->peca);
        uvria_CFEScreen_Scroller_SetScrollableArea(&este->tela.tela,(uint32_t)i,x,y,w,(float)h);
        x=uvria_CFEComponent_GetDrawX(&p->peca);y=uvria_CFEComponent_GetDrawY(&p->peca)+2.0f;w=uvria_CFEComponent_GetDrawW(&p->peca);
        uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela.tela,(uint32_t)i,x,y,w,(float)hp-4.0f);
        rolagem_vincula(este,c,(uint32_t)i);
    }
}
static void pagina_calendario(uvria_CFESSeasonOptions_3 *este,uvria_CFEPanel *p)
{
    este->selecao=1;
    uvria_CFESeasonFixtures *f=uvria_novo(sizeof *f,0,0);
    memset(f,0,sizeof *f);uvria_CFEComponent_cria(&f->peca);
    f->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFESeasonFixtures+2);
    este->calendario=f;
    uvria_CFESeasonFixtures_Init(f,p);
    f=este->calendario;
    uvria_CFEComponent *c=&f->tabelas[f->atual]->peca;
    int32_t h=trunca(uvria_CFEComponent_GetDrawH(c)+20.0f);
    int32_t hp=trunca(uvria_CFEComponent_GetDrawH(&p->peca));
    if(h<=hp)return;
    uvria_CFEScreen_Scroller_Init(&este->tela.tela,1);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEScreen_Scroller_SetScrollableArea(&este->tela.tela,0,r.x,r.y,r.largura,(float)h);
    uvria_CFEScreen_Scroller_SetTouchableArea(&este->tela.tela,0,r.x,r.y+2.0f,r.largura,r.altura-4.0f);
    rolagem_vincula(este,c,0);
}
/* _ZN17CFESSeasonOptions4InitEPvS0_ @00254360
*/
void uvria_CFESSeasonOptions_Init(uvria_CFESSeasonOptions_3 *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->direcao==2)return;
    inicializa_menu(este);
    atualiza_opcoes();
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    if(!uvria_CFESSeasonOptions_menu->opcoes[0].desconhecido_8[1])pagina_resultados(este,p);
    else {
        este->resultados=NULL;
        if(!uvria_CFESSeasonOptions_menu->opcoes[1].desconhecido_8[1])pagina_calendario(este,p);
        else este->calendario=NULL;
    }
}

