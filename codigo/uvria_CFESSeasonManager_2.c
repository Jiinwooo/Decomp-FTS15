/* Navegação dos slots de carreira. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_ComponenteSeasonManager_2 uvria_ComponenteSeasonManager_2;
typedef struct {
    void (*destroi)(uvria_ComponenteSeasonManager_2 *);
    void (*destroi_e_apaga)(uvria_ComponenteSeasonManager_2 *);
    bool (*Process)(uvria_ComponenteSeasonManager_2 *);
    void (*Render)(uvria_ComponenteSeasonManager_2 *);
    void (*SetW)(uvria_ComponenteSeasonManager_2 *,float);
    void (*SetH)(uvria_ComponenteSeasonManager_2 *,float);
    float (*GetXOffset)(uvria_ComponenteSeasonManager_2 *);
    float (*GetYOffset)(uvria_ComponenteSeasonManager_2 *);
} uvria_MenuSeasonManager_vt_2;
struct uvria_ComponenteSeasonManager_2 {
    const uvria_MenuSeasonManager_vt_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
UVRIA_TAMANHO32(uvria_ComponenteSeasonManager_2,0xa4);
typedef struct {
    uvria_ComponenteSeasonManager_2 peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t escolha;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecao;
    uint8_t desconhecido_d4;
    bool flag_d5;
    uint8_t desconhecido_d6[2];
} uvria_MenuSeasonManager_2;
UVRIA_TAMANHO32(uvria_MenuSeasonManager_2,0xd8);
typedef struct { uvria_CFEComponent *itens[8]; } uvria_ListaStatsManager_2;
typedef struct {
    uvria_CFEPanelScreen tela;
    struct { int32_t slot,time,temporada,ano,torneio; } carreiras[8];
    int32_t total,slot_livre;
    uvria_ListaStatsManager_2 *estatisticas;
    uvria_MenuSeasonManager_2 *menu;
} uvria_CFESSeasonManager_2;
UVRIA_LAYOUT32(uvria_CFESSeasonManager_2,total,0x18c);
UVRIA_LAYOUT32(uvria_CFESSeasonManager_2,menu,0x198);
typedef struct { uvria_CFEPanel *itens[8]; } uvria_PaineisSeasonManager_2;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_MenuSeasonManager_2 *uvria_CFEPanelMenu_cria(uvria_MenuSeasonManager_2 *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);

/* _ZN17CFESSeasonManager8InitMenuEv @00251b0c
*/
void uvria_CFESSeasonManager_InitMenu(uvria_CFESSeasonManager_2 *este)
{
    uvria_PaineisSeasonManager_2 *p=uvria_novo_vetor(sizeof *p,0,0);
    for(int32_t i=0;i<8;++i) p->itens[i]=NULL;
    for(int32_t i=0;i<8;++i) p->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,i%4,i/4);
    uvria_MenuSeasonManager_2 *m=uvria_novo(sizeof *m,0,0);
    este->menu=m=uvria_CFEPanelMenu_cria(m,p->itens,NULL,8,90,false,-1);
    m->flag_d5=false;
    for(int32_t i=0;i<8;++i) {
        bool bloqueado=i>este->total;
        m->opcoes[i].desconhecido_8[1]=bloqueado;
        m->paineis[i]->desconhecido_155[0]=bloqueado;
    }
}

typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoSeasonManager_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoSeasonManager_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN17CFESSeasonManager13GetSeasonInfoEv) extern void uvria_CFESSeasonManager_GetSeasonInfo(uvria_CFESSeasonManager_2 *este);
UVRIA_JOGO(_ZN17CFESSeasonManager9InitStatsEv) extern void uvria_CFESSeasonManager_InitStats(uvria_CFESSeasonManager_2 *este);

/* _ZN17CFESSeasonManager4InitEPvS0_ @002519c4
*/
void uvria_CFESSeasonManager_Init(uvria_CFESSeasonManager_2 *este,void *dados,void *extra)
{
    (void)dados;(void)extra;
    if(uvria_CContext_ms_pThis->direcao==2) este->tela.tela.vt->Exit(&este->tela.tela);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x86d,-1);
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,2,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,4,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,2,1.0f);
    uvria_CFESSeasonManager_GetSeasonInfo(este);
    uvria_CFESSeasonManager_InitMenu(este);
    uvria_CFESSeasonManager_InitStats(este);
}


UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* Visão local da tela para o Init virtual com os dois parâmetros de fluxo. */
typedef struct uvria_TelaManagerProcess_2 uvria_TelaManagerProcess_2;
typedef struct {
    void (*destroi)(uvria_TelaManagerProcess_2 *);
    void (*destroi_e_apaga)(uvria_TelaManagerProcess_2 *);
    void (*Init)(uvria_TelaManagerProcess_2 *,void *,void *);
    void (*outros[7])(uvria_TelaManagerProcess_2 *);
    void (*Exit)(uvria_TelaManagerProcess_2 *);
} uvria_TelaManagerProcess_vt_2;
struct uvria_TelaManagerProcess_2 {
    const uvria_TelaManagerProcess_vt_2 *vt;
    uvria_CFETitle *titulo;
    uvria_CFEHelpTextManager *ajuda;
    int32_t desconhecido_c, desconhecido_10;
    uvria_CFEScroller *rolagens;
    intptr_t desconhecido_18;
    int32_t total_rolagens,id;
    bool rolagem_ligada;
    int32_t desconhecido_28;
    uvria_CFEPanel *paineis[4][10];
    int32_t totais[4];
    uint8_t desconhecido_dc[0xec-0xdc];
    struct { int32_t slot,time,temporada,ano,torneio; } carreiras[8];
    int32_t total,slot_livre;
    uvria_ListaStatsManager_2 *estatisticas;
    uvria_MenuSeasonManager_2 *menu;
};
UVRIA_LAYOUT32(uvria_TelaManagerProcess_2,carreiras,0xec);
UVRIA_LAYOUT32(uvria_TelaManagerProcess_2,total,0x18c);
UVRIA_LAYOUT32(uvria_TelaManagerProcess_2,menu,0x198);
UVRIA_JOGO(_ZN17CFESSeasonManager13ms_bInitStatsE) extern bool uvria_CFESSeasonManager_ms_bInitStats;
UVRIA_JOGO(_ZN17CFESSeasonManager6m_iSelE) extern int32_t uvria_CFESSeasonManager_m_iSel;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool,bool,bool);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int32_t,bool);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool);
UVRIA_JOGO(_ZN7CSeason7SetSlotE9ESaveSlot) extern void uvria_CSeason_SetSlot(int32_t);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);

