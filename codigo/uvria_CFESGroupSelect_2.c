#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
#include "uvria_CMyProfile.h"
typedef struct {uvria_CFEComponent peca;uvria_Efeito_tabela *brilho,*pulso;int32_t colunas,linhas,total;uvria_CFETableCell_tabela **celulas;void *auxiliar;int32_t tipo_selecao,tipo_destaque;uvria_TPoint selecao,destaque;int32_t anterior_coluna,anterior_linha,desconhecido_e0,desconhecido_e4;bool visivel;uint8_t desconhecido_e9[3];int32_t coluna_ordenada;uint8_t desconhecido_f0[8];bool crescente,flag_f9,efeitos_iniciados,flag_fb;uvria_CFEPanel *painel;uvria_TRect titulo;int32_t desconhecido_110;uint32_t cor_114;} uvria_TabelaGrupo_2;
UVRIA_TAMANHO32(uvria_TabelaGrupo_2,0x118);
UVRIA_LAYOUT32(uvria_TabelaGrupo_2,flag_fb,0xfb);
typedef struct {uvria_CFEPanelScreen tela;int32_t estado,selecoes[4];} uvria_TelaGrupo_2;
typedef struct {uint8_t desconhecido[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_GrupoContexto_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_GrupoContexto_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_ZN11CTournament16GetStartingTeamsERi) extern uint16_t *uvria_CTournament_GetStartingTeams(void *,int32_t *);
UVRIA_JOGO(MC_iWorldTrophyTeamIDs) extern uint32_t uvria_MC_iWorldTrophyTeamIDs[32];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *,const uvria_letra *,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN15CFESGroupSelect10ms_pTablesE) extern uvria_TabelaGrupo_2 *uvria_CFESGroupSelect_ms_pTables[8];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_TabelaGrupo_2 *uvria_CFETable_cria(uvria_TabelaGrupo_2 *,int32_t,int32_t,int32_t,int32_t,uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_TabelaGrupo_2 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_TabelaGrupo_2 *,int32_t,float);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_TabelaGrupo_2 *,int32_t,int32_t,int32_t,int32_t,float,uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN15CFESGroupSelect9FillTableEv) extern void uvria_CFESGroupSelect_FillTable(void);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN15CFESGroupSelect4InitEPvS0_ @00271cdc
*/
void uvria_CFESGroupSelect_Init(uvria_TelaGrupo_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->direcao==2) return;
    void *torneio=uvria_CSeason_GetSpecificTournament(1);
    int32_t total;
    const uint16_t *ids=uvria_CTournament_GetStartingTeams(torneio,&total);
    for(int32_t i=0;i<32;++i) uvria_MC_iWorldTrophyTeamIDs[i]=ids[i];
    uvria_CFETitle_Setup_texto(este->tela.tela.titulo,uvria_FTSstring(0xa5b),-1);
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,2,1.0f);uvria_CFEPanelScreen_AddPanel(&este->tela,2,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,4,2,1.0f);uvria_CFEPanelScreen_AddPanel(&este->tela,8,2,1.0f);
    for(int32_t i=0;i<8;++i) {
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,i%4,i>3);
        uvria_TabelaGrupo_2 *t=uvria_novo(sizeof *t,0,0);
        t=uvria_CFETable_cria(t,4,2,2,2,NULL);
        uvria_CFESGroupSelect_ms_pTables[i]=t;
        uvria_CFETable_SetColWidth(t,0,32.0f);
        uvria_CFETable_SetColWidth(t,1,uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)p)-32.0f);
        uvria_CFETable_SetRowHeight(t,-2,(uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)p)-20.0f)*0.25f);
        uvria_CFETable_SetCellTextAttr(t,0,-2,2,2,1.0f,UINT32_MAX,0,-1.0f);
        uvria_CFETable_SetCellTextAttr(t,1,-2,0,2,1.0f,UINT32_MAX,0,-1.0f);
        t->flag_fb=true;
        uvria_CFEPanel_SetTitle(p,uvria_FTSstring(i+0xda));
        uvria_CFEPanel_AddComponent(p,&t->peca,0,20.0f,0,false,false);
    }
    uvria_CFESGroupSelect_FillTable();
    este->estado=0;
    for(int32_t i=0;i<4;++i) este->selecoes[i]=-1;
    if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x800)) {
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x800);
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        const uvria_letra *titulo=uvria_FTSstring(0xa5e),*texto=uvria_FTSstring(0xa5d);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
    }
}

typedef struct {
    uint8_t anterior[0x37e0];
    uint16_t grupo1[48];
    uint8_t intervalo[0x90];
    uint16_t grupo2[24];
    uint8_t restante[0x4c00-0x3900];
} uvria_TorneiosSorteio_2;
UVRIA_LAYOUT32(uvria_TorneiosSorteio_2,grupo1,0x37e0);
UVRIA_LAYOUT32(uvria_TorneiosSorteio_2,grupo2,0x38d0);
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneiosSorteio_2 uvria_MC_tTournamentGeneratedInfo;
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t);

