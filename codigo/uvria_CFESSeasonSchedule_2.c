/* Rolagem da seleção de equipe da temporada. */
#include "uvria_CFEPanelScreen.h"
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t quantos);
UVRIA_JOGO(_ZN11CFEScroller12ResetOffsetsEv) extern void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t indice,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 tamanho,float atrito);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este,int32_t qual,float y);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEib) extern void uvria_CFEScreen_Scroller_Enable_uma(uvria_CFEScreen *este,int32_t indice,bool habilita);


typedef struct {
    uvria_CFEComponent peca; int32_t tipo; void *estatisticas; int32_t total; uvria_TRect area;
    int32_t direcao,indice; bool flag_a,flag_b; uint8_t desconhecido_ca[2];
    uvria_TRect limite; int32_t desconhecido_dc;
} uvria_CaixaAgenda_2;
UVRIA_TAMANHO32(uvria_CaixaAgenda_2,0xe0);
typedef struct { uvria_CaixaAgenda_2 *itens[2]; } uvria_CaixasAgenda_2;
typedef struct { uvria_CFEPanelScreen tela; uvria_CFEComponent *tabela; uvria_CaixasAgenda_2 *estatisticas; float posicao; } uvria_TelaAgenda_2;
UVRIA_LAYOUT32(uvria_TelaAgenda_2,posicao,0xf4);
/* _ZN18CFESSeasonSchedule13SetupScrollerEv @002563e4
*/
void uvria_CFESSeasonSchedule_SetupScroller(uvria_TelaAgenda_2 *este)
{
    uvria_CFEScreen *tela=&este->tela.tela;
    uvria_CFEComponent *painel=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    float altura=uvria_CFEComponent_GetDrawH(este->tabela);
    float area=uvria_CFEComponent_GetDrawH(painel);
    int32_t h=(int32_t)(altura+20.0f);
    int32_t a=(int32_t)area;
    if(a>=h) return;
    uvria_CFEScreen_Scroller_Init(tela,1);
    float x=uvria_CFEComponent_GetDrawX(painel);
    float y=uvria_CFEComponent_GetDrawY(painel);
    float w=uvria_CFEComponent_GetDrawW(painel);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela,0,x,y,w,(float)h);
    x=uvria_CFEComponent_GetDrawX(painel);
    y=uvria_CFEComponent_GetDrawY(painel);
    w=uvria_CFEComponent_GetDrawW(painel);
    uvria_CFEScreen_Scroller_SetTouchableArea(tela,0,x,y+2.0f,w,(float)a-4.0f);
    uvria_CFEComponent *t=este->tabela;
    uvria_CFEComponent_SetScroller(t,uvria_CFEScreen_Scroller_Get(tela,0),tela);
    uvria_CFEComponent_Scroller_Process_Component(este->tabela);
    uvria_CFEScreen_Scroller_SetStyle(tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
    uvria_CFEScreen_Scroller_SetOffset(tela,0,este->posicao);
}

typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t modo; } uvria_ContextAgenda_2;
UVRIA_LAYOUT32(uvria_ContextAgenda_2,modo,0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextAgenda_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *,const uvria_letra *,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN18CFESSeasonSchedule25SetupAndFillScheduleTableEv) extern void uvria_CFESSeasonSchedule_SetupAndFillScheduleTable(uvria_TelaAgenda_2 *);
void uvria_CFESSeasonSchedule_InitStats(uvria_TelaAgenda_2 *);
/* _ZN18CFESSeasonSchedule4InitEPvS0_ @00255bac
*/
void uvria_CFESSeasonSchedule_Init(uvria_TelaAgenda_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->modo==2) return;
    const uvria_letra *texto=uvria_FTSstring(0x8f8);
    const uvria_letra *time=uvria_CDataBase_GetTeamName(uvria_CSeason_GetUserTeamID(),2,true,-1);
    uvria_letra titulo[256];
    uvria_xsprintf(titulo,texto,time);
    uvria_CFETitle_Setup_texto(este->tela.tela.titulo,titulo,-1);
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);
    uvria_CFESSeasonSchedule_SetupAndFillScheduleTable(este);
    uvria_CFESSeasonSchedule_InitStats(este);
    uvria_CFESSeasonSchedule_SetupScroller(este);
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CaixaAgenda_2 *uvria_CFEStatsBox_cria(uvria_CaixaAgenda_2 *,uvria_TRect,bool);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CaixaAgenda_2 *,int32_t,int32_t,void *,int32_t);
UVRIA_JOGO(_ZN18CFESSeasonSchedule16GetScheduleStatsEP11CFEStatsBox) extern bool uvria_CFESSeasonSchedule_GetScheduleStats(uvria_CaixaAgenda_2 *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN18CFESSeasonSchedule9InitStatsEv @00256300
*/
void uvria_CFESSeasonSchedule_InitStats(uvria_TelaAgenda_2 *este)
{
    este->estatisticas=uvria_novo_vetor(sizeof(uvria_CaixasAgenda_2),0,0);
    este->estatisticas->itens[0]=NULL;este->estatisticas->itens[1]=NULL;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CaixaAgenda_2 *b=uvria_novo(sizeof *b,0,0);
    uvria_CFEStatsBox_cria(b,uvria_CFEComponent_GetDrawRect(&p->peca),true);
    este->estatisticas->itens[0]=b;
    uvria_CFEStatsBox_Setup(b,1,0,NULL,0);
    if(uvria_CFESSeasonSchedule_GetScheduleStats(este->estatisticas->itens[0]))
        uvria_CFEPanel_AddComponent(p,&este->estatisticas->itens[0]->peca,0,-40.0f,4,false,false);
}
