/* Rolagem da seleção de equipe da temporada. */
#include "uvria_CFEPanelScreen.h"
typedef struct uvria_SeletorEquipe_2 uvria_SeletorEquipe_2;
typedef struct {
    void (*destroi)(uvria_SeletorEquipe_2 *);
    void (*destroi_e_apaga)(uvria_SeletorEquipe_2 *);
    bool (*Process)(uvria_SeletorEquipe_2 *);
} uvria_SeletorEquipeVt_2;
struct uvria_SeletorEquipe_2 {const uvria_SeletorEquipeVt_2 *vt;};
UVRIA_JOGO(_ZN17CFESSeasonWelcome15m_pTeamSelectorE) extern uvria_SeletorEquipe_2 *uvria_CFESSeasonWelcome_m_pTeamSelector;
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

/* _ZN17CFESSeasonWelcome13SetupScrollerEv @0025f9f8
*/
void uvria_CFESSeasonWelcome_SetupScroller(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen *tela=&este->tela;
    if(!uvria_CFEScreen_Scroller_Get(tela,0)) uvria_CFEScreen_Scroller_Init(tela,1);
    uvria_CFEComponent *painel=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,1,0);
    uvria_CFEComponent *seletor=(uvria_CFEComponent *)uvria_CFESSeasonWelcome_m_pTeamSelector;
    uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela,0));
    float altura=uvria_CFEComponent_GetDrawH(seletor);
    float area=uvria_CFEComponent_GetDrawH(painel);
    bool rola=area+1.0f<altura;
    if(rola) {
        uvria_CFEComponent_Scroller_Process_Component(seletor);
        float x=uvria_CFEComponent_GetDrawX(painel);
        float y=uvria_CFEComponent_GetDrawY(seletor);
        float w=uvria_CFEComponent_GetDrawW(painel);
        float h=uvria_CFEComponent_GetDrawH(seletor);
        uvria_CFEScreen_Scroller_SetScrollableArea(tela,0,x,y,w,h-50.0f);
        x=uvria_CFEComponent_GetDrawX(painel);
        y=uvria_CFEComponent_GetDrawY(painel);
        w=uvria_CFEComponent_GetDrawW(painel);
        h=uvria_CFEComponent_GetDrawH(painel);
        uvria_CFEScreen_Scroller_SetTouchableArea(tela,0,x,y+50.0f,w,h-50.0f);
        uvria_CFEComponent_SetScroller(seletor,uvria_CFEScreen_Scroller_Get(tela,0),tela);
        uvria_CFEScreen_Scroller_SetStyle(tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
        uvria_CFEScreen_Scroller_SetOffset(tela,0,0.0f);
    }
    uvria_CFEScreen_Scroller_Enable_uma(tela,0,rola);
    uvria_CFEComponent_Scroller_Process_Component(seletor);
}


typedef struct {
    uvria_CFEComponent peca;
    void *celulas;
    int32_t total,liga,subdivisao,time;
    bool alternativa;
    uint8_t desconhecido_b9[3];
    int32_t modo;
    int32_t ligas[33],subdivisoes[33],times[100];
    int32_t ligas_inativas,times_inativos,total_ligas,total_times;
    uint32_t flags;
    bool selecao_ativa;
    uint8_t desconhecido_36d[3];
    float toque_x,toque_y;
} uvria_GridWelcome_2;
UVRIA_TAMANHO32(uvria_GridWelcome_2,0x378);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *,uvria_CFEComponent *);
UVRIA_JOGO(_ZN17CFETeamSelectGridC2Ev) extern uvria_GridWelcome_2 *uvria_CFETeamSelectGrid_cria(uvria_GridWelcome_2 *);
UVRIA_JOGO(_ZN17CFETeamSelectGrid8SetFlagsEi) extern void uvria_CFETeamSelectGrid_SetFlags(uvria_SeletorEquipe_2 *,int32_t);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN17CFETeamSelectGrid4InitEibb) extern void uvria_CFETeamSelectGrid_Init(uvria_SeletorEquipe_2 *,int32_t,bool,bool);
/* _ZN17CFESSeasonWelcome16InitTeamSelectorEb @0025f488
*/
void uvria_CFESSeasonWelcome_InitTeamSelector(uvria_CFEPanelScreen *este,bool permitido)
{
    if(uvria_CFESSeasonWelcome_m_pTeamSelector) {
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,0,0);
        uvria_CFEPanel_NullComponent(p,(uvria_CFEComponent *)uvria_CFESSeasonWelcome_m_pTeamSelector);
        uvria_SeletorEquipe_2 *g=uvria_CFESSeasonWelcome_m_pTeamSelector;
        if(g) g->vt->destroi_e_apaga(g);
        uvria_CFESSeasonWelcome_m_pTeamSelector=NULL;
    }
    uvria_GridWelcome_2 *g=uvria_novo(sizeof *g,0,0);
    uvria_CFESSeasonWelcome_m_pTeamSelector=(uvria_SeletorEquipe_2 *)uvria_CFETeamSelectGrid_cria(g);
    uvria_CFETeamSelectGrid_SetFlags(uvria_CFESSeasonWelcome_m_pTeamSelector,permitido?0x40:0x80);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,1,0);
    uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)uvria_CFESSeasonWelcome_m_pTeamSelector,0,0,0,false,false);
    uvria_CFETeamSelectGrid_Init(uvria_CFESSeasonWelcome_m_pTeamSelector,-1,true,true);
    uvria_CFESSeasonWelcome_SetupScroller(este);
}
