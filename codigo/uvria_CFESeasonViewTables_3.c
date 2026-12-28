/* Tabela de classificação, resultados já calculados e indicações visuais das regras. */
#include "uvria_CFESeasonViewTables.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_Efeito_tabela *brilho,*pulso;
    int32_t colunas,linhas,total;
    uvria_CFEComponent **celulas;
    uint8_t resto_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao,tipo_destaque;
    uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[16];bool modo_cabecalho;uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada;uint8_t desconhecido_f0[8];
    bool crescente;uint8_t resto_f9;bool efeitos_iniciados;uint8_t resto_fb[5 + UVRIA_PONTEIROS(1)];
    uvria_TRect titulo;uint8_t restante_110[8];
} uvria_TabelaClassif_3;
UVRIA_TAMANHO32(uvria_TabelaClassif_3,0x118);
UVRIA_LAYOUT32(uvria_TabelaClassif_3,celulas,0xb8);
UVRIA_LAYOUT32(uvria_TabelaClassif_3,modo_cabecalho,0xe8);
typedef struct {
    uvria_CFEComponent peca;
    uvria_TabelaClassif_3 *tabelas[12];
    uvria_Menu_calendario *menu;uint8_t desconhecido_d8[4];int32_t total,atual;
    float inicio_linhas;uvria_CFEPanel *painel;
} uvria_CFESeasonViewTables_3;
UVRIA_LAYOUT32(uvria_CFESeasonViewTables_3,inicio_linhas,0xe4);
UVRIA_LAYOUT32(uvria_CFESeasonViewTables_3,painel,0xe8);
typedef struct {
    uint16_t time;uint8_t jogos,vitorias,derrotas,resto_5;
    uint16_t gols_pro,gols_contra;uint8_t resto_a[2];int32_t movimento;
} uvria_EntradaClassif_3;
UVRIA_TAMANHO_FIXO(uvria_EntradaClassif_3,16);
typedef struct {uint8_t vagas,rebaixam,repescagem,resto_3,outra_vaga,resto_5,vagas_alternativas,repescagem_alternativa;} uvria_RegrasClassif_3;
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(uvria_CTournament *);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasClassif_3 *uvria_CTournament_GetRules(uvria_CTournament *);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CLeagueTable12GetNumGroupsEv) extern uint8_t uvria_CLeagueTable_GetNumGroups(const uvria_CLeagueTable *);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CLeagueTable *,int32_t);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_EntradaClassif_3 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *,int32_t);
UVRIA_JOGO(_ZN17TLeagueTableEntry11GetNumDrawsEv) extern int32_t uvria_TLeagueTableEntry_GetNumDraws(const uvria_EntradaClassif_3 *);
UVRIA_JOGO(_ZN17TLeagueTableEntry17GetGoalDifferenceEv) extern int32_t uvria_TLeagueTableEntry_GetGoalDifference(const uvria_EntradaClassif_3 *);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int32_t uvria_TLeagueTableEntry_GetNumPoints(const uvria_EntradaClassif_3 *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaClassif_3 *uvria_CFETable_cria(uvria_TabelaClassif_3 *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaClassif_3 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_TabelaClassif_3 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_TabelaClassif_3 *,int32_t,int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_TabelaClassif_3 *,int32_t,int32_t,const uvria_letra *,bool,int32_t);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_TabelaClassif_3 *,int32_t,int32_t,int32_t,const char *,int32_t,float,float,int32_t);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaClassif_3 *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(uvria_TabelaClassif_3 *,int32_t,int32_t);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_TabelaClassif_3 *,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
static uvria_CTournament *torneio(void){return uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex());}
static uvria_TabelaClassif_3 *monta(uvria_CFEPanel *painel,int32_t n,int32_t colunas,float w)
{
    uvria_TabelaClassif_3 *mem=uvria_novo(sizeof *mem,0,0);
    uvria_TabelaClassif_3 *t=uvria_CFETable_cria(mem,n,colunas,2,2,painel);
    uvria_CFETable_SetColWidth(t,-2,22.0f);
    uvria_CFETable_SetColWidth(t,0,32.0f);
    uvria_CFETable_SetColWidth(t,1,20.0f);
    uvria_CFETable_SetColWidth(t,2,w);
    uvria_CFETable_SetColTextAlign(t,2,0);
    uvria_CFETable_SetColTextAlign(t,0,0);
    uvria_CFETable_SetColWidth(t,10,32.0f);
    uvria_CFETable_SetRowHeight(t,-2,16.0f);
    static const int32_t rotulos[]={0x1ab,0xb1,0xb2,0xb3,0xb4,0xb5,0xb6,0xb7,0x856,0xb8};
    for(int32_t i=0;i<10;i++){
        const uvria_letra *texto=uvria_FTSstring(rotulos[i]);
        uvria_CFETable_SetCellLabel(t,i==0?0:i+1,-1,texto,false,0);
    }
    return t;
}
static void numero(uvria_TabelaClassif_3 *t,int32_t c,int32_t l,int32_t n)
{
    uvria_letra texto[256];
    uvria_xsprintf_c(texto,"%i",n);
    uvria_CFETable_SetCellLabel(t,c,l,texto,false,0);
}
static void preenche(uvria_CFESeasonViewTables_3 *este,uvria_CLeagueTable *liga,int32_t grupo,int32_t n,bool movimento)
{
    for(int32_t i=0;i<n;i++){
        int32_t por_grupo=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,0);
        uvria_EntradaClassif_3 *e=uvria_CLeagueTable_GetLeagueTableEntryByIndex(liga,grupo*por_grupo+i);
        uvria_TabelaClassif_3 *t=este->tabelas[grupo];
        numero(t,0,i,i+1);
        uvria_CFETable_SetCellImageOverride(t,1,i,0,NULL,e->time,-1.0f,-1.0f,-1);
        const uvria_letra *texto=uvria_CDataBase_GetTeamName(e->time,2,true,-1);
        uvria_CFETable_SetCellLabel(t,2,i,texto,false,0);
        if(e->time==uvria_CSeason_GetUserTeamID()&&t->linhas>1){
            uvria_CFETable_SetSelection(t,0,i);
            este->atual=grupo;
        }
        numero(t,3,i,e->jogos);
        numero(t,4,i,e->vitorias);
        numero(t,5,i,uvria_TLeagueTableEntry_GetNumDraws(e));
        numero(t,6,i,e->derrotas);
        numero(t,7,i,e->gols_pro);
        numero(t,8,i,e->gols_contra);
        numero(t,9,i,uvria_TLeagueTableEntry_GetGoalDifference(e));
        numero(t,10,i,uvria_TLeagueTableEntry_GetNumPoints(e));
        if(movimento){
            const char *icone=e->movimento==1?"fe_table_up.png":e->movimento==2?"fe_table_down.png":"fe_table_middle.png";
            uvria_CFETable_SetCellImageOverride(t,11,i,0,icone,-1,-1.0f,-1.0f,-1);
        }
    }
}
static void marca_regras(uvria_TabelaClassif_3 *t,const uvria_RegrasClassif_3 *r)
{
    if(!uvria_CSeason_GetIsManagerMode())return;
    if(uvria_CTournament_GetID(torneio())==24){
        uvria_CFETable_SetCellFlag(t,-2,2,0x20);
        uvria_CFETable_SetCellFlag(t,-2,6,0x40);
    } else {
        if(r->vagas)uvria_CFETable_SetCellFlag(t,-2,r->vagas,0x20);
        if(r->vagas_alternativas)uvria_CFETable_SetCellFlag(t,-2,r->vagas_alternativas,0x20);
        if(r->outra_vaga)uvria_CFETable_SetCellFlag(t,-2,r->outra_vaga,0x20);
        if(r->repescagem)uvria_CFETable_SetCellFlag(t,-2,r->vagas+r->repescagem,0x40);
        if(r->repescagem_alternativa)uvria_CFETable_SetCellFlag(t,-2,r->vagas_alternativas+r->repescagem_alternativa,0x40);
        if(r->rebaixam)uvria_CFETable_SetCellFlag(t,-2,t->linhas-r->rebaixam,0x80);
    }
}
/* _ZN19CFESeasonViewTables24SetupAndFillLeagueTablesEP8CFEPanel @0020be0c
*/
void uvria_CFESeasonViewTables_SetupAndFillLeagueTables(uvria_CFESeasonViewTables_3 *este,uvria_CFEPanel *painel)
{
    uvria_CLeagueTable *liga=uvria_CTournament_GetLeagueTable(torneio());
    bool movimento=uvria_CTournament_GetCurRound(torneio())>1;
    const uvria_RegrasClassif_3 *r=uvria_CTournament_GetRules(torneio());
    este->atual=0;
    float w=uvria_CFEComponent_GetDrawW(&painel->peca);
    int32_t grupos=uvria_CLeagueTable_GetNumGroups(liga);
    if(grupos>0){
        w=((w-(movimento?176.0f:154.0f))-64.0f)-20.0f;
        int32_t g=0;
        do {
            int32_t n=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,g);
            este->tabelas[g]=monta(painel,n,movimento?12:11,w);
            preenche(este,liga,g,n,movimento);
            uvria_TabelaClassif_3 *t=este->tabelas[g];
            float y=uvria_CFEComponent_GetDrawY(&t->peca);
            int32_t indice=uvria_CFETable_GetCellIndex(t,0,-1);
            este->inicio_linhas=y+uvria_CFEComponent_GetDrawH(t->celulas[indice]);
            t->modo_cabecalho=false;
            marca_regras(t,r);
            ++g;
        }while(g<uvria_CLeagueTable_GetNumGroups(liga));
    }
    este->total=uvria_CLeagueTable_GetNumGroups(liga);
}
