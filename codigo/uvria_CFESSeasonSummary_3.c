/* Tabelas de destaques do torneio e do clube no resumo da temporada. */
#include "uvria_CFESSeasonSummary_3.h"
#include "uvria_TPlayerInfo.h"
typedef struct uvria_CTournament uvria_CTournament;
typedef struct uvria_TPlayerROM uvria_TPlayerROM;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable *uvria_CFETable_cria(uvria_CFETable *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool maiusculas,int32_t opcoes);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason18GetInitialCompMaskEv) extern int32_t uvria_CSeason_GetInitialCompMask(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(int32_t partida);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t indice);
UVRIA_JOGO(_ZN11CTournament16GetHighStatsInfoEiP13THighStatInfoS1_S1_S1_) extern void uvria_CTournament_GetHighStatsInfo(uvria_CTournament *este,int32_t total,uvria_Destaque_temporada_3 *gols,uvria_Destaque_temporada_3 *assistencias,uvria_Destaque_temporada_3 *amarelos,uvria_Destaque_temporada_3 *vermelhos);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,uvria_TPlayerROM *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,const uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *saida,const char *formato,...);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZN11CTournament12DidUserEnterEv) extern bool uvria_CTournament_DidUserEnter(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern uvria_Estatisticas_equipe_3 *uvria_CTournament_GetTeamStats(uvria_CTournament *este,int32_t time);
UVRIA_JOGO(_Z18MCU_GetPlayerGoalsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerGoals(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z20MCU_GetPlayerAssistsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerAssists(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z24MCU_GetPlayerYellowCardsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerYellowCards(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z21MCU_GetPlayerRedCardsP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetPlayerRedCards(uvria_Estatistica_jogador_3 *jogador);
UVRIA_JOGO(_Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_Estatistica_jogador_3 *jogadores,int32_t total,int32_t (*valor)(uvria_Estatistica_jogador_3 *));

static const int32_t rotulos[4]={0x6df,0x81a,0x724,0x725};
static int32_t indice_torneio(void)
{
    int32_t competicao=uvria_CSeason_GetInitialCompMask();
    if(competicao==4)competicao=16;
    else if(competicao==8)competicao=32;
    else {
        int32_t temporada=uvria_CSeason_GetSeasonID();
        if(competicao==1&&temporada==8)competicao=2048;
    }
    return uvria_MCU_GetTournamentIndex(competicao);
}
static void nova_tabela(uvria_CFEPanel *p,uvria_CFETable **slot,int32_t titulo)
{
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(titulo));
    uvria_Tabela_temporada_resumo_3 *mem=uvria_novo(sizeof *mem,0,0);
    *slot=uvria_CFETable_cria(&mem->tabela,4,2,0,0,NULL);
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    uvria_CFETable_SetRowHeight(*slot,-2,(h-20.0f)*0.25f);
    uvria_CFETable *t=*slot;
    float w=uvria_CFEComponent_GetDrawW(&p->peca);
    uvria_CFETable_SetColWidth(t,-2,w*0.5f);
}
static void rotulo(uvria_CFETable **slot,int32_t coluna,int32_t linha,int32_t id)
{
    uvria_CFETable *t=*slot;
    const uvria_letra *texto=uvria_FTSstring(id);
    uvria_CFETable_SetCellLabel(t,coluna,linha,texto,false,0);
}
static void valor_nome(uvria_CFETable **slot,int32_t i,const uvria_letra *nome,int32_t valor,uvria_letra texto[256])
{
    /* Os campos de prenome e sobrenome de uma ficha válida têm 17 letras cada.
       O formatador de nome usa esses campos, e o sufixo numérico int32 cabe com folga. */
    uvria_xsprintf_c(texto,"%s - %i",nome,valor);
    uvria_CFETable_SetCellLabel(*slot,1,i,texto,false,0);
}
static void linhas_torneio(uvria_CFETable **slot,uvria_Destaque_temporada_3 destaques[4])
{
    uvria_TPlayerInfo ficha;
    uvria_letra nome[256],texto[256];
    for(int32_t i=0;i<4;i++){
        rotulo(slot,0,i,rotulos[i]);
        if(destaques[i].valor==0)rotulo(slot,1,i,0x717);
        else if(uvria_CDataBase_GetPlayerInfo(&ficha,destaques[i].jogador,destaques[i].equipe,true,NULL,-1)){
            uvria_FESU_GetPlayerName(nome,&ficha,256.0f);
            valor_nome(slot,i,nome,destaques[i].valor,texto);
        }
    }
}
/* _ZN17CFESSeasonSummary32SetupAndFillTournamentStatsTableEv @0025e584
*/
void uvria_CFESSeasonSummary_SetupAndFillTournamentStatsTable(uvria_CFESSeasonSummary_3 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,2,1);
    nova_tabela(p,&este->estatisticas_torneio,0x395);
    uvria_CTournament *t=uvria_CSeason_GetSpecificTournament(indice_torneio());
    uvria_Destaque_temporada_3 destaques[4];
    uvria_CTournament_GetHighStatsInfo(t,1,&destaques[0],&destaques[1],&destaques[2],&destaques[3]);
    linhas_torneio(&este->estatisticas_torneio,destaques);
    uvria_CFEPanel_AddComponent(p,&este->estatisticas_torneio->peca,0,20.0f,0,true,false);
}
static bool linhas_usuarios(uvria_CFETable **slot,uvria_Estatistica_jogador_3 *j)
{
    int32_t (*const consulta[4])(uvria_Estatistica_jogador_3 *)={uvria_MCU_GetPlayerGoals,uvria_MCU_GetPlayerAssists,uvria_MCU_GetPlayerYellowCards,uvria_MCU_GetPlayerRedCards};
    uvria_TPlayerInfo ficha;
    uvria_letra nome[256],texto[256];
    for(int32_t i=0;i<4;i++){
        uvria_MCU_InsertionSortTTournamentPlayerStat(j,32,consulta[i]);
        uint8_t total=i==0?j[0].gols:i==1?j[0].assistencias:i==2?j[0].amarelos:j[0].vermelhos;
        int32_t id=j[0].jogador;
        int32_t time=uvria_CSeason_GetUserTeamID();
        if(!uvria_CDataBase_GetPlayerInfo(&ficha,id,time,true,NULL,-1)){
            if(i==0)return false;
            continue;
        }
        uvria_FESU_GetPlayerName(nome,&ficha,256.0f);
        rotulo(slot,0,i,rotulos[i]);
        if(total==0)rotulo(slot,1,i,0x717);
        else valor_nome(slot,i,nome,total,texto);
    }
    return true;
}
/* _ZN17CFESSeasonSummary26SetupAndFillUserStatsTableEv @0025dfa4
*/
void uvria_CFESSeasonSummary_SetupAndFillUserStatsTable(uvria_CFESSeasonSummary_3 *este)
{
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,1);
    nova_tabela(p,&este->estatisticas_usuarios,0x394);
    int32_t indice=indice_torneio();
    if(!uvria_CTournament_DidUserEnter(uvria_CSeason_GetSpecificTournament(indice))){
        int32_t anterior=uvria_MCU_GetTournamentIndex(uvria_CSeason_GetInitialCompMask());
        indice=uvria_CTournament_DidUserEnter(uvria_CSeason_GetSpecificTournament(anterior))?anterior:0;
    }
    uvria_CTournament *t=uvria_CSeason_GetSpecificTournament(indice);
    uvria_Estatisticas_equipe_3 *s=uvria_CTournament_GetTeamStats(t,uvria_CSeason_GetUserTeamID());
    if(linhas_usuarios(&este->estatisticas_usuarios,s->jogadores))
        uvria_CFEPanel_AddComponent(p,&este->estatisticas_usuarios->peca,0,20.0f,0,true,false);
}
