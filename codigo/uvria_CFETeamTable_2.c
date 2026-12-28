/* Seleções e ciclo de vida da tabela de elenco. */
#include "uvria_CFEComponent.h"
#include "uvria_CTeam.h"
typedef struct uvria_TabelaElenco_2 uvria_TabelaElenco_2;
typedef struct {
    void (*destroi)(uvria_TabelaElenco_2 *);
    void (*destroi_e_apaga)(uvria_TabelaElenco_2 *);
    bool (*Process)(uvria_TabelaElenco_2 *);
    void (*Render)(uvria_TabelaElenco_2 *);
    void (*SetW)(uvria_TabelaElenco_2 *,float);
    void (*SetH)(uvria_TabelaElenco_2 *,float);
    float (*GetXOffset)(uvria_TabelaElenco_2 *);
    float (*GetYOffset)(uvria_TabelaElenco_2 *);
    void (*SetPosition)(uvria_TabelaElenco_2 *,float,float,int32_t,uvria_CFEPanel *);
    void (*desconhecido_24)(uvria_TabelaElenco_2 *);
    void (*SetModoStats)(uvria_TabelaElenco_2 *,bool);
    void (*desconhecido_2c)(uvria_TabelaElenco_2 *);
    void (*SetDestaque)(uvria_TabelaElenco_2 *,int32_t,int32_t);
} uvria_TabelaElenco_vt_2;
struct uvria_TabelaElenco_2 { const uvria_TabelaElenco_vt_2 *vt; };
typedef struct { int32_t tipo,indice; uvria_TPlayerInfo *jogador; int32_t linha,coluna; } uvria_SelecaoElenco_2;
UVRIA_TAMANHO32(uvria_SelecaoElenco_2,0x14);
typedef struct {
    uvria_CFEComponent peca;
    uvria_TabelaElenco_2 *tabelas[4];
    bool mostrar[4];
    uint32_t flags;
    uvria_CTeam *time;
    uvria_CTeamManagement *tecnico;
    uvria_SelecaoElenco_2 selecao[2];
    int32_t ativa;
    bool unica,stats,alterada,desconhecido_f3;
} uvria_EquipeTabela_2;
UVRIA_LAYOUT32(uvria_EquipeTabela_2,tabelas,0xa4);
UVRIA_LAYOUT32(uvria_EquipeTabela_2,selecao,0xc4);
UVRIA_LAYOUT32(uvria_EquipeTabela_2,ativa,0xec);
UVRIA_LAYOUT32(uvria_EquipeTabela_2,stats,0xf1);
UVRIA_JOGO(_ZTV12CFETeamTable) extern const void *const uvria_vt_CFETeamTable[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaElenco_2 *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *);
static void libera_tabelas(uvria_EquipeTabela_2 *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamTable+2);
    for(int32_t i=0;i<4;++i) if(este->tabelas[i]) {
        este->tabelas[i]->vt->destroi_e_apaga(este->tabelas[i]);
        este->tabelas[i]=NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN12CFETeamTableD1Ev @002211d0
*/
uvria_EquipeTabela_2 *uvria_CFETeamTable_destroi(uvria_EquipeTabela_2 *este)
{
    libera_tabelas(este);
    return este;
}
/* _ZN12CFETeamTableD0Ev @00221284
*/
void uvria_CFETeamTable_destroi_e_apaga(uvria_EquipeTabela_2 *este)
{
    libera_tabelas(este);
    uvria_apaga(este);
}
/* _ZN12CFETeamTable20ResetTableSelectionsEv @00221070
*/
void uvria_CFETeamTable_ResetTableSelections(uvria_EquipeTabela_2 *este)
{
    for(int32_t i=0;i<4;++i) if(este->tabelas[i]) {
        uvria_CFETable_SetSelection(este->tabelas[i],-3,-3);
        este->tabelas[i]->vt->SetDestaque(este->tabelas[i],-3,-3);
    }
}
/* _ZN12CFETeamTable6RenderEv @00221538
*/
void uvria_CFETeamTable_Render(uvria_EquipeTabela_2 *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    for(int32_t i=0;i<4;++i)
        if(este->mostrar[i] && este->tabelas[i] && (i!=3 || este->stats))
            este->tabelas[i]->vt->Render(este->tabelas[i]);
}
/* _ZN12CFETeamTable7ProcessEv @002213a0
*/
bool uvria_CFETeamTable_Process(uvria_EquipeTabela_2 *este)
{
    bool mudou=uvria_CFEComponent_Scroller_Process_Component(&este->peca);
    este->stats=este->selecao[0].jogador || este->selecao[1].jogador;
    if(este->selecao[0].jogador && este->tabelas[3])
        este->tabelas[3]->vt->SetModoStats(este->tabelas[3],este->selecao[0].jogador->desconhecido_54[0]==0);
    if(este->mostrar[3] && este->tabelas[3]) {
        if(este->tabelas[2]) (void)uvria_CFEComponent_IsScrolling((uvria_CFEComponent *)este->tabelas[2]);
        mudou|=este->tabelas[3]->vt->Process(este->tabelas[3]);
    }
    if(este->mostrar[2] && este->tabelas[2]) {
        (void)uvria_CFEComponent_IsScrolling((uvria_CFEComponent *)este->tabelas[2]);
        mudou|=este->tabelas[2]->vt->Process(este->tabelas[2]);
    }
    if(este->mostrar[1] && este->tabelas[1] &&
       (!este->tabelas[2] || !uvria_CFEComponent_IsScrolling((uvria_CFEComponent *)este->tabelas[2])))
        mudou|=este->tabelas[1]->vt->Process(este->tabelas[1]);
    if(este->mostrar[0] && este->tabelas[0]) {
        if(este->tabelas[2]) (void)uvria_CFEComponent_IsScrolling((uvria_CFEComponent *)este->tabelas[2]);
        mudou|=este->tabelas[0]->vt->Process(este->tabelas[0]);
    }
    return mudou;
}

#include "uvria_CTeamManagement.h"
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(const uvria_CTeamLineup *,int32_t);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *,int32_t);
UVRIA_JOGO(_ZN14CFEPlayerTable12SetSelectionEiii) extern void uvria_CFEPlayerTable_SetSelection(uvria_TabelaElenco_2 *,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFETeamTable10FillTablesEv) extern void uvria_CFETeamTable_FillTables(uvria_EquipeTabela_2 *);
/* _ZN12CFETeamTable17NewSelectionEventE16eFETeamTableTypeii @00221a78
*/
void uvria_CFETeamTable_NewSelectionEvent(uvria_EquipeTabela_2 *este,int32_t tipo,int32_t linha,int32_t coluna)
{
    este->alterada=false;
    int32_t indice=tipo==2?linha+18:tipo==1?linha+11:tipo==0?linha:0;
    int32_t s=0;
    bool limpar=false;
    if(!(este->flags&0x20u)) {
        if(indice==este->selecao[0].indice) limpar=true;
        else if(!este->unica && indice==este->selecao[1].indice) { s=1; limpar=true; }
        else if(este->selecao[0].indice!=-1 && !este->unica) {
            if(este->selecao[1].indice==-1) s=1;
            else s=este->ativa==0?1:0;
        }
    }
    uvria_SelecaoElenco_2 *sel=&este->selecao[s];
    if(limpar) *sel=(uvria_SelecaoElenco_2){tipo,-1,NULL,-1,-1};
    else {
        sel->tipo=tipo;sel->indice=indice;sel->linha=linha;sel->coluna=coluna;
        if(indice>=0) {
            uvria_CTeamManagement *man=uvria_CTeam_GetTeamMan(este->time);
            int32_t id=uvria_CTeamLineup_GetID(uvria_CTeamManagement_GetLineup(man),sel->indice);
            sel->jogador=uvria_CTeam_GetPlayerInfoByID(este->time,id);
        }
    }
    uvria_CFETeamTable_ResetTableSelections(este);
    uvria_SelecaoElenco_2 *a=&este->selecao[0],*b=&este->selecao[1];
    uvria_TabelaElenco_2 *segunda=este->tabelas[b->tipo];
    int32_t li=b->linha,co=b->coluna;
    uvria_CFEPlayerTable_SetSelection(este->tabelas[a->tipo],0,a->linha,a->coluna);
    uvria_CFEPlayerTable_SetSelection(segunda,1,li,co);
    if(a->indice==-1 && b->indice!=-1) este->ativa=1;
    else if(a->indice!=-1 && b->indice==-1) este->ativa=0;
    if(a->jogador && este->tabelas[3]) este->tabelas[3]->vt->SetModoStats(este->tabelas[3],a->jogador->desconhecido_54[0]==0);
    uvria_CFETeamTable_FillTables(este);
}

typedef struct { uint8_t desconhecido_0[0x12 + UVRIA_PONTEIROS(1)]; int8_t jogador,pedido; } uvria_ControleElenco_2;
typedef struct { uint8_t inicio_do_item[0x4]; uvria_ControleElenco_2 *controle; uint8_t desconhecido_4[0x18 + UVRIA_PONTEIROS(5)]; } uvria_LadoControle_2;
typedef struct {
    uint8_t desconhecido_0[0x89bc + UVRIA_PONTEIROS(81)];
    uvria_LadoControle_2 lados[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase;
    uint8_t desconhecido_8a04[0x8aab-0x8a04];
    bool lados_invertidos;
    uint8_t desconhecido_8aac[0x8abe - 0x8aac];bool em_partida;
} uvria_GameElenco_2;
UVRIA_LAYOUT32(uvria_GameElenco_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_GameElenco_2,lados_invertidos,0x8aab);
UVRIA_JOGO(tGame) extern uvria_GameElenco_2 uvria_tGame;
UVRIA_JOGO(_ZN15CTeamManagement18CanSwapPlayersByIDEiiii) extern int32_t uvria_CTeamManagement_CanSwapPlayersByID(uvria_CTeamManagement *,int32_t,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN15CTeamManagement15SwapPlayersByIDEiibii) extern void uvria_CTeamManagement_SwapPlayersByID(uvria_CTeamManagement *,int32_t,int32_t,bool,int32_t,int32_t);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement *);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t);
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN8CContext17m_iCurrentContextE) extern int32_t uvria_CContext_m_iCurrentContext;
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_Z20SUB_SubstitutionLoopv) extern void uvria_SUB_SubstitutionLoop(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN12CFETeamTable19SwapSelectedPlayersEv @00221694
*/
void uvria_CFETeamTable_SwapSelectedPlayers(uvria_EquipeTabela_2 *este)
{
    int32_t ia=este->selecao[0].indice;
    uvria_CTeamManagement *man=uvria_CTeam_GetTeamMan(este->time);
    int32_t id=uvria_CTeamLineup_GetID(uvria_CTeamManagement_GetLineup(man),ia);
    uvria_TPlayerInfo *a=uvria_CTeam_GetPlayerInfoByID(este->time,id);
    int32_t ib=este->selecao[1].indice;
    man=uvria_CTeam_GetTeamMan(este->time);
    id=uvria_CTeamLineup_GetID(uvria_CTeamManagement_GetLineup(man),ib);
    uvria_TPlayerInfo *b=uvria_CTeam_GetPlayerInfoByID(este->time,id);
    int32_t erro=uvria_CTeamManagement_CanSwapPlayersByID(este->tecnico,a->id,b->id,ia,ib);
    if(erro==0) {
        int32_t lado=uvria_CMatchSetup_GetUserSide(0)^uvria_tGame.lados_invertidos;
        uvria_ControleElenco_2 *c=uvria_tGame.lados[lado].controle;
        if(c) {
            int32_t j=c->pedido==-1?c->jogador:c->pedido;
            if(j>=0) {
                if(este->selecao[0].indice==j) c->pedido=(int8_t)este->selecao[1].indice;
                else if(este->selecao[1].indice==j) c->pedido=(int8_t)este->selecao[0].indice;
            }
        }
        uvria_CTeamManagement_SwapPlayersByID(este->tecnico,a->id,b->id,false,este->selecao[0].indice,este->selecao[1].indice);
        uvria_CTeamManagement_Save(este->tecnico);
        if(uvria_CSeason_GetActive() && uvria_CSeason_GetIsManagerMode() && uvria_CContext_m_iCurrentContext==0) {
            man=uvria_CSeason_GetTeamManagement();
            if(man!=este->tecnico) uvria_CTeamManagement_SwapPlayersByID(man,a->id,b->id,false,este->selecao[0].indice,este->selecao[1].indice);
        }
        if(ia<11 && ib<11 && uvria_tGame.fase==6) uvria_SUB_SubstitutionLoop();
    } else if(erro>=1 && erro<=7) {
        const int32_t mensagens[]={0x16b,0x169,0x16a,0x16c,0x51a,0x51b,0x51c};
        uvria_letra texto[256];
        uvria_xstrcpy(texto,uvria_FTSstring(mensagens[erro-1]));
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,uvria_FTSstring(0x93b),texto,0,NULL,0,128,false);
    }
    uvria_CFETeamTable_ResetTableSelections(este);
    for(int32_t i=0;i<2;++i) este->selecao[i]=(uvria_SelecaoElenco_2){0,-1,NULL,-1,-1};
}

#include "uvria_CFETable.h"
typedef struct {void (*destroi)(uvria_TabelaElenco_2 *);void (*destroi_e_apaga)(uvria_TabelaElenco_2 *);bool (*Process)(uvria_TabelaElenco_2 *);void (*Render)(uvria_TabelaElenco_2 *);void (*SetW)(uvria_TabelaElenco_2 *,float);void (*SetH)(uvria_TabelaElenco_2 *,float);float (*GetXOffset)(uvria_TabelaElenco_2 *);float (*GetYOffset)(uvria_TabelaElenco_2 *);void (*SetPosition)(uvria_TabelaElenco_2 *,float,float,int32_t);} uvria_PlayerCtorVt_2;
typedef struct {const uvria_PlayerCtorVt_2 *vt;uvria_TRect desenho;uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;uint8_t desconhecido_1c[4];uvria_CFEPanel *painel;uint8_t desconhecido_24[0x44];int32_t ancora,desvio_x,desvio_y;uvria_TRect toque,desenho_inicial,toque_inicial;} uvria_PlayerCtorPeca_2;
typedef struct {uvria_PlayerCtorPeca_2 peca;uvria_Efeito_tabela *brilho,*pulso;int32_t colunas,linhas,total;uvria_CFETableCell_tabela **celulas;void *auxiliar;int32_t tipo_selecao,tipo_destaque;uvria_TPoint selecao,destaque;int32_t anterior_coluna,anterior_linha;float escala1,escala2;bool visivel;uint8_t desconhecido_e9[3];int32_t coluna_ordenada;uint8_t desconhecido_f0[8];bool crescente,flag_f9,efeitos_iniciados,flag_fb;uvria_CFEPanel *painel;uvria_TRect titulo;int32_t desconhecido_110;uint32_t cor_114;} uvria_PlayerCtorBase_2;
UVRIA_TAMANHO32(uvria_PlayerCtorBase_2,0x118);
UVRIA_LAYOUT32(uvria_PlayerCtorBase_2,escala1,0xe0);
typedef struct {uvria_PlayerCtorBase_2 base;uvria_EquipeTabela_2 *tabela_equipe;int32_t categoria;void *linhas;uvria_letra titulo[128];uint8_t desconhecido_224[4];uint8_t opcao1,opcao2;uint8_t desconhecido_22a[2];float toque_x,toque_y;uint8_t desconhecido_234[8];void *equipe;} uvria_PlayerCtor_2;
UVRIA_TAMANHO32(uvria_PlayerCtor_2,0x240);
UVRIA_LAYOUT32(uvria_PlayerCtor_2,opcao1,0x228);
typedef struct {uvria_PlayerCtorBase_2 base;uvria_EquipeTabela_2 *tabela_equipe;int32_t *notas[2];uint8_t modo,flag,pad[2];int32_t indices[9];} uvria_PlayerStatsCtor_2;
UVRIA_TAMANHO32(uvria_PlayerStatsCtor_2,0x14c);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEPlayerTableC2EP12CFETeamTableiiPKw10EGroupTypeS4_i) extern uvria_PlayerCtor_2 *uvria_CFEPlayerTable_cria(uvria_PlayerCtor_2 *,uvria_EquipeTabela_2 *,int32_t,int32_t,const uvria_letra *,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN19CFEPlayerStatsTableC1EP12CFETeamTablei10EGroupTypeS2_b) extern uvria_PlayerStatsCtor_2 *uvria_CFEPlayerStatsTable_cria(uvria_PlayerStatsCtor_2 *,uvria_EquipeTabela_2 *,int32_t,int32_t,int32_t,bool);
static uvria_PlayerCtor_2 *cria_player_elenco(uvria_EquipeTabela_2 *este,int32_t linhas,int32_t colunas,int32_t texto,int32_t id,bool usa_retorno)
{
    uvria_PlayerCtor_2 *p=uvria_novo(sizeof *p,0,0);
    const uvria_letra *titulo=texto<0?NULL:uvria_FTSstring(texto);
    uvria_PlayerCtor_2 *r=uvria_CFEPlayerTable_cria(p,este,linhas,colunas,titulo,2,2,id);
    return usa_retorno?r:p;
}
static void escala_player_elenco(uvria_TabelaElenco_2 *t)
{
    uvria_PlayerCtor_2 *p=(uvria_PlayerCtor_2 *)t;
    p->base.escala1=1.0f;p->base.escala2=1.5f;
}

/* _ZN12CFETeamTableC2EP5CTeamjbb @00220bec
*/
uvria_EquipeTabela_2 *uvria_CFETeamTable_cria(uvria_EquipeTabela_2 *este,uvria_CTeam *time,uint32_t flags,bool unica,bool detalhado)
{
    (void)uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETeamTable+2);
    este->selecao[0].jogador=NULL;este->selecao[1].jogador=NULL;este->time=time;
    este->tecnico=uvria_CTeam_GetTeamMan(time);este->flags=flags;
    for(int32_t i=0;i<4;++i) {este->mostrar[i]=(flags>>i)&1u;este->tabelas[i]=NULL;}
    este->unica=unica;este->ativa=0;
    int32_t colunas=5+(int32_t)((flags>>4)&1u);
    int32_t reservas=(int32_t)time->total_jogadores-11;if(reservas>7) reservas=7;
    if(flags&64u) {
        if(flags&1u) este->tabelas[0]=(uvria_TabelaElenco_2 *)cria_player_elenco(este,11,colunas,-1,time->id,true);
        este->tabelas[1]=(uvria_TabelaElenco_2 *)cria_player_elenco(este,reservas,colunas,-1,-1,true);
    } else {
        if(flags&1u) este->tabelas[0]=(uvria_TabelaElenco_2 *)cria_player_elenco(este,11,colunas,0x255,time->id,false);
        if(este->flags&1u) este->tabelas[1]=(uvria_TabelaElenco_2 *)cria_player_elenco(este,reservas,colunas,0x28e,-1,false);
    }
    if(este->flags&8u) {
        uvria_PlayerStatsCtor_2 *p=uvria_novo(sizeof *p,0,0);
        este->tabelas[3]=(uvria_TabelaElenco_2 *)uvria_CFEPlayerStatsTable_cria(p,este,detalhado?14:6,3,3,unica);
    }
    if(este->flags&1u) {escala_player_elenco(este->tabelas[0]);escala_player_elenco(este->tabelas[1]);}
    int32_t extras=(int32_t)time->total_jogadores-11-reservas;
    este->tabelas[2]=NULL;
    if(uvria_tGame.em_partida) extras=0;
    if(extras>0&&(este->flags&4u)) {
        uvria_PlayerCtor_2 *p=cria_player_elenco(este,extras,colunas,0x2ff,-1,false);
        este->tabelas[2]=(uvria_TabelaElenco_2 *)p;
        p->base.peca.vt->SetPosition((uvria_TabelaElenco_2 *)p,uvria_CContext_s_fViewportWidth-171.0f,uvria_CContext_s_fViewportHeight*0.5f+50.0f,0);
        escala_player_elenco(este->tabelas[2]);
    }
    for(int32_t i=0;i<3;++i) if(este->tabelas[i]) {
        uvria_PlayerCtor_2 *p=(uvria_PlayerCtor_2 *)este->tabelas[i];
        if(flags&128u) p->opcao1=0;
        if(flags&256u) p->opcao2=1;
    }
    for(int32_t i=0;i<2;++i) {este->selecao[i].tipo=0;este->selecao[i].indice=-1;este->selecao[i].jogador=NULL;este->selecao[i].linha=-1;este->selecao[i].coluna=-1;}
    uvria_CFETeamTable_ResetTableSelections(este);uvria_CFETeamTable_FillTables(este);
    este->stats=false;este->alterada=false;este->desconhecido_f3=false;
    return este;
}
