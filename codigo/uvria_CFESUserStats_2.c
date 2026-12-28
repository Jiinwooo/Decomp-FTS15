/* Tela de estatísticas do usuário. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_ComponenteUserStats_2 uvria_ComponenteUserStats_2;
typedef struct {
    void (*destroi)(uvria_ComponenteUserStats_2 *);
    void (*destroi_e_apaga)(uvria_ComponenteUserStats_2 *);
    bool (*Process)(uvria_ComponenteUserStats_2 *);
    void (*Render)(uvria_ComponenteUserStats_2 *);
    void (*SetW)(uvria_ComponenteUserStats_2 *,float);
    void (*SetH)(uvria_ComponenteUserStats_2 *,float);
    float (*GetXOffset)(uvria_ComponenteUserStats_2 *);
    float (*GetYOffset)(uvria_ComponenteUserStats_2 *);
} uvria_MenuUserStats_vt_2;
struct uvria_ComponenteUserStats_2 {
    const uvria_MenuUserStats_vt_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
UVRIA_TAMANHO32(uvria_ComponenteUserStats_2,0xa4);
typedef struct {
    uvria_ComponenteUserStats_2 peca;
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
} uvria_MenuUserStats_2;
UVRIA_TAMANHO32(uvria_MenuUserStats_2,0xd8);
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t escolha;
    uvria_MenuUserStats_2 *menu;
    uvria_CFEComponent *tabelas[4];
} uvria_CFESUserStats_2;
UVRIA_LAYOUT32(uvria_CFESUserStats_2,menu,0xf0);
UVRIA_LAYOUT32(uvria_CFESUserStats_2,tabelas,0xf4);
typedef struct { uvria_CFEPanel *itens[4]; } uvria_PaineisUserStats_2;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_MenuUserStats_2 *uvria_CFEPanelMenu_cria(uvria_MenuUserStats_2 *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(iUserStatsOptions) extern int32_t uvria_iUserStatsOptions[4];

static void descarta(uvria_CFEComponent **p)
{
    if(*p) { (*p)->vt->destroi_e_apaga(*p); *p=NULL; }
}

/* _ZN13CFESUserStats4ExitEv @00247c6c
*/
void uvria_CFESUserStats_Exit(uvria_CFESUserStats_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if(este->menu) {
        este->menu->peca.vt->destroi_e_apaga(&este->menu->peca);
        este->menu=NULL;
    }
    descarta(&este->tabelas[0]);
    descarta(&este->tabelas[1]);
    descarta(&este->tabelas[2]);
    descarta(&este->tabelas[3]);
}

/* _ZN13CFESUserStats13InitPanelMenuEv @00247a60
*/
void uvria_CFESUserStats_InitPanelMenu(uvria_CFESUserStats_2 *este)
{
    uvria_PaineisUserStats_2 *p=uvria_novo_vetor(sizeof *p,0,0);
    p->itens[0]=NULL; p->itens[1]=NULL; p->itens[2]=NULL; p->itens[3]=NULL;
    p->itens[0]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    p->itens[1]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
    p->itens[2]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,2);
    p->itens[3]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,3);
    uvria_MenuUserStats_2 *m=uvria_novo(sizeof *m,0,0);
    este->menu=uvria_CFEPanelMenu_cria(m,p->itens,uvria_iUserStatsOptions,4,90,true,-1);
}
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
void uvria_CFESUserStats_SetOption(uvria_CFESUserStats_2 *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);

static void processa(uvria_CFEComponent *c) { if(c) c->vt->Process(c); }
/* _ZN13CFESUserStats7ProcessEv @00247d1c
*/
void uvria_CFESUserStats_Process(uvria_CFESUserStats_2 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if(este->menu->peca.vt->Process(&este->menu->peca)) {
        este->escolha=este->menu->escolha;
        uvria_CFESUserStats_SetOption(este);
    }
    processa(este->tabelas[0]);
    processa(este->tabelas[1]);
    processa(este->tabelas[2]);
    processa(este->tabelas[3]);
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if(acao==1) uvria_FE_BackToScreen(true,false,true);
    else if(acao==6) {
        const uvria_letra *titulo=uvria_FTSstring(0x3d5);
        const uvria_letra *mensagem=uvria_FTSstring(0x314);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }
}

UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN13CFESUserStats9SetOptionEv @00247b2c
*/
void uvria_CFESUserStats_SetOption(uvria_CFESUserStats_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(uvria_iUserStatsOptions[este->escolha]));
    if(este->escolha==2) {
        const uvria_letra *a=uvria_FTSstring(0x4ed);
        const uvria_letra *b=uvria_FTSstring(0x794);
        uvria_letra titulo[128];
        uvria_xsprintf_c(titulo,"%s - %s",a,b);
        p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        uvria_CFEPanel_SetTitle(p,titulo);
    }
    if(este->tabelas[0]) este->tabelas[0]->desconhecido_1c[0]=(este->escolha==0);
    if(este->tabelas[1]) este->tabelas[1]->desconhecido_1c[0]=(este->escolha==1);
    if(este->tabelas[2]) este->tabelas[2]->desconhecido_1c[0]=(este->escolha==2);
    if(este->tabelas[3]) este->tabelas[3]->desconhecido_1c[0]=(este->escolha==3);
}

#include "uvria_CFETable.h"
#include "uvria_CMyProfile.h"
typedef struct {
    uvria_CFETable base;
    uint8_t desconhecido_110[8];
} uvria_TabelaUserStats_2;
UVRIA_TAMANHO32(uvria_TabelaUserStats_2,0x118);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaUserStats_2 *uvria_CFETable_cria(uvria_TabelaUserStats_2 *este,int32_t linhas,int32_t colunas,int32_t grupo1,int32_t grupo2,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_TabelaUserStats_2 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaUserStats_2 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_TabelaUserStats_2 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_Z37MCU_IsTournamentWinnableInManagerMode13ETournamentID) extern bool uvria_MCU_IsTournamentWinnableInManagerMode(int32_t torneio);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t torneio,bool flag);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);

/* _ZN13CFESUserStats42SetupAndFillManagerModeTournWinsStatsTableEv @002472d0
*/
void uvria_CFESUserStats_SetupAndFillManagerModeTournWinsStatsTable(uvria_CFESUserStats_2 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    float w=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)p);
    float h=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)p);
    uvria_TabelaUserStats_2 *t=uvria_novo(sizeof *t,0,0);
    t=uvria_CFETable_cria(t,12,4,0,0,NULL);
    este->tabelas[2]=&t->base.peca;
    uvria_CFETable_SetRowHeight(t,-2,(h-20.0f)/12.0f);
    uvria_CFETable_SetColWidth(t,-2,(w-40.0f)*0.5f);
    uvria_CFETable_SetColWidth(t,1,20.0f);
    uvria_CFETable_SetColWidth(t,3,20.0f);
    t->base.desconhecido_d8[0x10]=0;
    int32_t fila=0,coluna=0;
    for(int32_t i=0;i<64;++i) {
        if(uvria_MCU_IsTournamentWinnableInManagerMode(i)!=1) continue;
        const uvria_letra *nome=uvria_FESU_GetTournamentName_id(i,true);
        uvria_CFETable_SetCellLabel(t,coluna,fila,nome,false,0);
        uvria_letra texto[128];
        uvria_xsprintf_c(texto,"%i",uvria_MP_cMyProfile.estatisticas.treinador.valores[i]);
        uvria_CFETable_SetCellLabel(t,coluna+1,fila,texto,false,0);
        if(fila<11) ++fila;
        else { fila=0; coluna+=2; }
    }
    uvria_CFEPanel_AddComponent(p,&t->base.peca,0.0f,20.0f,0,false,false);
}
