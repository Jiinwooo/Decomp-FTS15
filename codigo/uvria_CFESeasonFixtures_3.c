/* Calendário de jogos: layout, nomes de equipes e placar da rodada anterior. */
#include "uvria_CFESeasonFixtures.h"
typedef struct uvria_TabelaAgenda_3 uvria_TabelaAgenda_3;
typedef struct {
    void (*destroi)(uvria_TabelaAgenda_3 *);void (*destroi_e_apaga)(uvria_TabelaAgenda_3 *);
    bool (*Process)(uvria_TabelaAgenda_3 *);void (*Render)(uvria_TabelaAgenda_3 *);
    void (*SetW)(uvria_TabelaAgenda_3 *,float);void (*SetH)(uvria_TabelaAgenda_3 *,float);
    float (*GetXOffset)(uvria_TabelaAgenda_3 *);float (*GetYOffset)(uvria_TabelaAgenda_3 *);
    void (*SetPosition)(uvria_TabelaAgenda_3 *,float,float,int32_t);
} uvria_AgendaVT_3;
typedef struct {
    const uvria_AgendaVT_3 *vt; uvria_TRect desenho;
    uvria_CFEScreen *tela; uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4]; uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24]; int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
} uvria_AgendaPeca_3;
UVRIA_TAMANHO32(uvria_AgendaPeca_3,0xa4);
struct uvria_TabelaAgenda_3 {
    uvria_AgendaPeca_3 peca;
    uvria_Efeito_tabela *brilho,*pulso;
    int32_t colunas,linhas,total;
    uvria_CFETableCell_tabela **celulas;
    uint8_t resto_bc[4 + UVRIA_PONTEIROS(1)]; int32_t tipo_selecao,tipo_destaque;
    uvria_TPoint selecao,destaque;
    uint8_t desconhecido_d8[0x10]; bool modo_cabecalho;
    uint8_t desconhecido_e9[3];
    int32_t coluna_ordenada; uint8_t restante_f0[8];
    bool crescente; uint8_t resto_f9; bool efeitos_iniciados;
    uint8_t resto_fb[5 + UVRIA_PONTEIROS(1)]; uvria_TRect titulo; uint8_t restante_110[8];
};
UVRIA_LAYOUT32(uvria_TabelaAgenda_3,linhas,0xb0);
UVRIA_LAYOUT32(uvria_TabelaAgenda_3,modo_cabecalho,0xe8);
UVRIA_TAMANHO32(uvria_TabelaAgenda_3,0x118);
typedef struct {
    uvria_CFEComponent peca;
    uvria_TabelaAgenda_3 *tabelas[12];
    uvria_Menu_calendario *menu;
    uint8_t desconhecido_d8[4];
    int32_t total,atual;
    uvria_CFEPanel *painel;
} uvria_CFESeasonFixtures_3;
UVRIA_LAYOUT32(uvria_CFESeasonFixtures_3,total,0xdc);
typedef struct {
    uint8_t campos[3],grupos;
    uint16_t *times;
    uint8_t *gols,*quantidades;
} uvria_RodadaAgenda_3;
UVRIA_LAYOUT32(uvria_RodadaAgenda_3,grupos,3);
UVRIA_LAYOUT32(uvria_RodadaAgenda_3,times,4);
UVRIA_LAYOUT32(uvria_RodadaAgenda_3,gols,8);
UVRIA_LAYOUT32(uvria_RodadaAgenda_3,quantidades,12);
typedef struct { uint32_t a,flags,b,c; } uvria_TurnoAgenda_3;
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZN7CSeason25GetDisplayTournamentIndexEv) extern int32_t uvria_CSeason_GetDisplayTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(uvria_CTournament *);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(uvria_CTournament *);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ehhb) extern void uvria_TTournamentRoundInfoBasic_cria(uvria_RodadaAgenda_3 *,uint8_t,uint8_t,bool);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern void uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaAgenda_3 *);
UVRIA_JOGO(_ZN7CSeason38GetSpecificTournamentNextTurnMatchInfoE16ETournamentIndexR17TScheduleTurnInfoRi) extern void uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(int32_t,uvria_TurnoAgenda_3 *turno,int32_t *indice);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(uvria_CTournament *,uvria_RodadaAgenda_3 *rodada);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_RodadaAgenda_3 *uvria_CTournament_GetPrevRoundInfo(uvria_CTournament *);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaAgenda_3 *uvria_CFETable_cria(uvria_TabelaAgenda_3 *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaAgenda_3 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_TabelaAgenda_3 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_TabelaAgenda_3 *,int32_t,int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_TabelaAgenda_3 *,int32_t,int32_t,const uvria_letra *,bool,int32_t);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_TabelaAgenda_3 *,int32_t,int32_t,int32_t,const char *,int32_t,float,float,int32_t);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_TabelaAgenda_3 *,int32_t,int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
static uvria_CTournament *torneio_atual(void){return uvria_CSeason_GetSpecificTournament(uvria_CSeason_GetDisplayTournamentIndex());}
static void cria_tabela(uvria_CFESeasonFixtures_3 *este,int32_t g,int32_t n,float w)
{
    uvria_TabelaAgenda_3 *t=uvria_novo(sizeof *t,0,0);
    este->tabelas[g]=uvria_CFETable_cria(t,n/2,7,2,2,NULL);
    float larguras[]={w,20.0f,30.0f,20.0f,30.0f,20.0f,w};
    static const int32_t alinhamentos[]={1,0,2,2,2,1,0};
    for(int32_t c=0;c<7;c++)uvria_CFETable_SetColWidth(este->tabelas[g],c,larguras[c]);
    uvria_CFETable_SetRowHeight(este->tabelas[g],-2,16.0f);
    for(int32_t c=0;c<7;c++)uvria_CFETable_SetColTextAlign(este->tabelas[g],c,alinhamentos[c]);
    t=este->tabelas[g];
    const uvria_letra *texto=uvria_FTSstring(0x12);
    uvria_CFETable_SetCellLabel(t,3,-2,texto,false,0);
    int32_t id=uvria_CTournament_GetID(torneio_atual());
    t=este->tabelas[g];
    texto=este->total<2?uvria_FESU_GetTournamentName_id(id,false):uvria_FTSstring(g+(id==24?0x799:0xda));
    uvria_CFETable_SetCellLabel(t,3,-1,texto,false,0);
}
static void posiciona(uvria_TabelaAgenda_3 *t,int32_t g)
{
    float h=uvria_CFEComponent_GetDrawH((const uvria_CFEComponent *)&t->peca);
    float w=uvria_CContext_s_fViewportWidth,altura=uvria_CContext_s_fViewportHeight;
    float md=(w*0.5f-15.0f)-100.0f;
    float x=(float)g*w+(w-(md+md+60.0f))*0.5f;
    const uvria_AgendaVT_3 *vt=t->peca.vt;
    float y=62.0f;
    if(h<=altura-22.0f)y=altura*0.5f-uvria_CFEComponent_GetDrawH((const uvria_CFEComponent *)&t->peca)*0.5f;
    vt->SetPosition(t,x,y,0);
    t->modo_cabecalho=false;
}
static void preenche(uvria_CFESeasonFixtures_3 *este,const uvria_RodadaAgenda_3 *r,const uvria_RodadaAgenda_3 *prev,int32_t g,bool anterior)
{
    for(int32_t i=0;i<r->quantidades[g];i++){
        uvria_TabelaAgenda_3 *t=este->tabelas[g];
        int32_t lado=i&1,linha=i/2,coluna=lado?6:0;
        if(linha>=t->linhas)continue;
        int32_t base=g*r->quantidades[0],indice=base+i;
        uint16_t id=r->times[indice];
        const uvria_letra *texto;
        if(id==UINT16_MAX)texto=uvria_FTSstring(0x717);
        else{
            uvria_CFETable_SetCellImageOverride(t,lado*4+1,linha,0,NULL,id,-1.0f,-1.0f,-1);
            t=este->tabelas[g];
            texto=uvria_CDataBase_GetTeamName(r->times[indice],2,true,-1);
        }
        uvria_CFETable_SetCellLabel(t,coluna,linha,texto,false,0);
        id=r->times[indice];
        if(id==uvria_CSeason_GetUserTeamID()&&este->tabelas[g]->linhas>1){
            este->atual=g;
            uvria_CFETable_SetSelection(este->tabelas[g],coluna,linha);
        }
        if(anterior){
            int32_t rival=base+(i+((indice&1)?-1:1));
            uvria_letra label[256];
            uvria_xsprintf_c(label,"(%i)",(int32_t)prev->gols[rival]);
            uvria_CFETable_SetCellLabel(este->tabelas[g],lado*2+2,linha,label,false,0);
        }
        posiciona(este->tabelas[g],g);
    }
}
/* _ZN17CFESeasonFixtures26SetupAndFillFixturesTablesEP8CFEPanel @00208b3c
*/
void uvria_CFESeasonFixtures_SetupAndFillFixturesTables(uvria_CFESeasonFixtures_3 *este,uvria_CFEPanel *painel)
{
    uvria_CTournament *t=torneio_atual();
    uvria_TurnoAgenda_3 turno={UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
    uvria_RodadaAgenda_3 rodada;
    uint8_t n=(uint8_t)uvria_CTournament_GetNumStartingTeams(t);
    uint8_t grupos=(uint8_t)uvria_CTournament_GetNumStartingGroups(t);
    uvria_TTournamentRoundInfoBasic_cria(&rodada,n,grupos,true);
    int32_t indice=-1;
    uvria_CSeason_GetSpecificTournamentNextTurnMatchInfo(uvria_CSeason_GetDisplayTournamentIndex(),&turno,&indice);
    uvria_CTournament_GetCurRoundInfo(t,&rodada);
    bool anterior=(turno.flags&2)!=0;
    const uvria_RodadaAgenda_3 *prev=anterior?uvria_CTournament_GetPrevRoundInfo(torneio_atual()):NULL;
    este->total=rodada.grupos;
    este->atual=0;
    float w=(uvria_CFEComponent_GetDrawW(&painel->peca)-60.0f)*0.5f;
    for(int32_t g=0;g<este->total;g++){
        cria_tabela(este,g,rodada.quantidades[g],w);
        preenche(este,&rodada,prev,g,anterior);
    }
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
}
