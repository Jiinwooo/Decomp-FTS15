/* Ações da tela de estatísticas dos jogadores. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPitch_2.h"
typedef struct uvria_MenuEquipeStats_2 uvria_MenuEquipeStats_2;
typedef struct { void (*destroi)(uvria_MenuEquipeStats_2 *); void (*destroi_e_apaga)(uvria_MenuEquipeStats_2 *); bool (*Process)(uvria_MenuEquipeStats_2 *); } uvria_MenuEquipeStatsVT_2;
struct uvria_MenuEquipeStats_2 {
    const uvria_MenuEquipeStatsVT_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
    int32_t total;
    float altura,largura,espaco;
    int32_t selecao;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    void *opcoes;
    uvria_CFEPanel **paineis;
    int32_t opcao;
    uint8_t desconhecido_d4[4];
};
UVRIA_TAMANHO32(uvria_MenuEquipeStats_2,0xd8);
UVRIA_LAYOUT32(uvria_MenuEquipeStats_2,selecao,0xb4);
typedef struct { uvria_CFEPanelScreen tela; uvria_MenuEquipeStats_2 *menu; uvria_CFEPitch_2 *campo; } uvria_TelaEquipeStats_2;
UVRIA_LAYOUT32(uvria_TelaEquipeStats_2,menu,0xec);
UVRIA_LAYOUT32(uvria_TelaEquipeStats_2,campo,0xf0);
UVRIA_JOGO(eStats) extern int32_t uvria_eStats[7];
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *,float *);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool,bool,bool);
/* _ZN13CFESTeamStats7ProcessEv @0024424c
*/
void uvria_CFESTeamStats_Process(uvria_TelaEquipeStats_2 *este)
{
    float x,y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    if(uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)==1) {
        uvria_FE_BackToScreen(true,false,true); return;
    }
    if(este->menu->vt->Process(este->menu)) {
        int32_t tipo=uvria_eStats[este->menu->selecao];
        este->campo->estatistica=tipo;
        este->campo->escala=tipo==3?5:23;
    }
    if(este->campo) este->campo->peca.vt->Process(&este->campo->peca);
}

typedef struct { uvria_CFEPanel *itens[7]; } uvria_PaineisEquipeStats_2;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(iPlayerStatText) extern int32_t uvria_iPlayerStatText[7];
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_MenuEquipeStats_2 *uvria_CFEPanelMenu_cria(uvria_MenuEquipeStats_2 *,uvria_CFEPanel **,int32_t *,int32_t,int32_t,bool,int32_t);
/* _ZN13CFESTeamStats8InitMenuEv @00243eb4
*/
void uvria_CFESTeamStats_InitMenu(uvria_TelaEquipeStats_2 *este)
{
    uvria_PaineisEquipeStats_2 *p=uvria_novo_vetor(sizeof *p,0,0);
    memset(p,0,sizeof *p);
    for(int32_t i=0;i<7;++i) p->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,i);
    uvria_MenuEquipeStats_2 *m=uvria_novo(sizeof *m,0,0);
    este->menu=uvria_CFEPanelMenu_cria(m,p->itens,uvria_iPlayerStatText,7,90,true,-1);
}

typedef struct {uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];uint8_t desconhecido_4a30[0x8aab-0x4a30 + UVRIA_PONTEIROS(52)];bool inverte;} uvria_JogoEquipeStats_2;
UVRIA_LAYOUT32(uvria_JogoEquipeStats_2,inverte,0x8aab);
UVRIA_JOGO(tGame) extern uvria_JogoEquipeStats_2 uvria_tGame;
UVRIA_JOGO(_ZN13CFESTeamStats22m_bHomeTeamPlayerStatsE) extern bool uvria_CFESTeamStats_m_bHomeTeamPlayerStats;
UVRIA_JOGO(_ZN5CTeam14GetNumSubsUsedEb) extern int32_t uvria_CTeam_GetNumSubsUsed(uvria_CTeam *,bool);
UVRIA_JOGO(_ZN8CFEPitchC1Ev) extern uvria_CFEPitch_2 *uvria_CFEPitch_cria(uvria_CFEPitch_2 *);
UVRIA_JOGO(_ZN8CFEPitch5SetupEP5CTeamfbb) extern void uvria_CFEPitch_Setup(uvria_CFEPitch_2 *,uvria_CTeam *,float,bool,bool);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *,float,float,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *,const uvria_letra *,int32_t);
/* _ZN13CFESTeamStats9InitPitchEv @00243fc4
*/
void uvria_CFESTeamStats_InitPitch(uvria_TelaEquipeStats_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uint32_t lado=(uint32_t)(uvria_CFESTeamStats_m_bHomeTeamPlayerStats^uvria_tGame.inverte^1);
    uvria_CTeam *time=&uvria_tGame.times[lado];
    int32_t subs=uvria_CTeam_GetNumSubsUsed(time,false);
    uvria_CFEPitch_2 *g=uvria_novo(sizeof *g,0,0);
    uvria_CFEPitch_cria(g);
    este->campo=g;
    float w=uvria_CFEComponent_GetDrawW(&p->peca);
    uvria_CFEPitch_Setup(g,time,w+(subs<1?-2.0f:-52.0f),false,true);
    g=este->campo;
    float x=uvria_CFEComponent_GetDrawX(&p->peca);
    float y=uvria_CFEComponent_GetDrawY(&p->peca);
    uvria_CFEComponent_SetPosition(&g->peca,x+1.0f,y+1.0f,0,NULL);
    este->campo->marca_af=false;
    este->campo->marca_ad=false;
    este->campo->marca_b1=true;
    este->campo->time=time;
    este->campo->jogadores=time->jogadores;
    este->campo->lado=lado;
    este->campo->estatistica=10;
    este->campo->escala=23;
    este->campo->marca_cc=false;
    if(subs>=1) {
        uvria_CFEPanel_AddComponent(p,&este->campo->peca,50.0f,1.0f,0,false,true);
        este->campo->marca_ae=true;
    } else {
        uvria_CFEPanel_AddComponent(p,&este->campo->peca,0,1.0f,0,true,true);
        este->campo->marca_ae=false;
    }
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    uvria_CFETitle_Setup_texto(titulo,uvria_CDataBase_GetTeamName(time->id,2,true,-1),-1);
}
