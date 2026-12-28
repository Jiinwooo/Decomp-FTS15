/* Inicialização da seleção de jogador: painéis, uniforme e caixa de informações. */
#include "uvria_CFESSelectPlayer_3.h"
typedef struct {uint8_t dados[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_Contexto_selecao_3;
typedef struct {uint8_t dados[0x1c];int32_t resolucao;} uvria_Especificacao_selecao_3;
typedef struct {uint32_t cabecalho;uvria_OpcoesTextura uniforme;} uvria_Opcoes_selecao_3;
typedef struct {uint8_t dados[0x8c48 + UVRIA_PONTEIROS(6)];bool controles;} uvria_Perfil_selecao_3;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_selecao_3 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN16CFESSelectPlayer8ms_eModeE) extern int32_t uvria_CFESSelectPlayer_ms_eMode;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN16CFESSelectPlayer10ms_iTeamIDE) extern int32_t uvria_CFESSelectPlayer_time_id;
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_iPlayerIDE) extern int32_t uvria_CFESSelectPlayer_ms_iPlayerID;
UVRIA_JOGO(_ZN16CFESSelectPlayer11ms_bHomeKitE) extern bool uvria_CFESSelectPlayer_ms_bHomeKit;
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern uvria_Info_selecao_3 *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN16CFESSelectPlayer16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pPlayerDialog;
UVRIA_JOGO(_ZN16CFESSelectPlayer13ms_pTeamTableE) extern uvria_Peca_selecao_3 *uvria_CFESSelectPlayer_ms_pTeamTable;
UVRIA_JOGO(_ZN16CFESSelectPlayer20ms_tBuildKitTexturesE) extern uvria_TexturasUniforme uvria_CFESSelectPlayer_ms_tBuildKitTextures;
UVRIA_JOGO(g_tEditingTeam) extern uvria_TCustomTeamData uvria_g_tEditingTeam;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_Especificacao_selecao_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_Opcoes_selecao_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(s_iEditPlayersButtonItems) extern int32_t uvria_s_iEditPlayersButtonItems[3];
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_selecao_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TCustomTeamData *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN9CDataBase17DefaultCustomTeamEP15TCustomTeamDatai) extern void uvria_CDataBase_DefaultCustomTeam(uvria_TCustomTeamData *time,int32_t id);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TCustomTeamData *time,bool recalcula,bool grava);
UVRIA_JOGO(_ZN16CFESSelectPlayer11SetupTablesEv) extern void uvria_CFESSelectPlayer_SetupTables(uvria_CFESSelectPlayer_3 *este);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *painel,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN16CFESSelectPlayer10SetupPitchEv) extern void uvria_CFESSelectPlayer_SetupPitch(uvria_CFESSelectPlayer_3 *este);
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_TexturasUniforme *texturas);
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(uvria_CTeam *time,uvria_TexturasUniforme *texturas,const uvria_OpcoesTextura *opcoes,int32_t resolucao,int32_t tipo,bool flag);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_selecao_3 *uvria_CFEPanelMenu_cria(uvria_Menu_selecao_3 *este,uvria_CFEPanel **paineis,const int32_t *titulos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogC2Ev) extern uvria_CFEComponent *uvria_CFEPlayerInfoDialog_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect) extern void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent *este,int32_t tipo,int32_t modo,uvria_TRect area);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool largura,bool altura);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole) extern int32_t uvria_CTeamRoles_GetPlayerRole(const uvria_CTeamRoles *este,int32_t papel);
UVRIA_JOGO(_ZN11CTeamLineup8GetIndexEi) extern int32_t uvria_CTeamLineup_GetIndex(const uvria_CTeamLineup *este,int32_t jogador);
UVRIA_JOGO(_ZN12CFETeamTable17NewSelectionEventE16eFETeamTableTypeii) extern void uvria_CFETeamTable_NewSelectionEvent(uvria_Peca_selecao_3 *este,int32_t tipo,int32_t indice,int32_t outro);
UVRIA_JOGO(_ZN12CFETeamTable17GetSelectedPlayerEi) extern uvria_Info_selecao_3 *uvria_CFETeamTable_GetSelectedPlayer(uvria_Peca_selecao_3 *este,int32_t coluna);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_Info_selecao_3 *jogador,int32_t kit,uvria_TexturasUniforme *texturas,void *estatisticas,int32_t indice,int32_t modo);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(const uvria_Perfil_selecao_3 *este,uint32_t qual);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_Perfil_selecao_3 *este,uint32_t qual);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_selecao_3 *este);
static bool modo_com_peso(uint32_t mascara)
{
    uint32_t modo=(uint32_t)uvria_FE_eMode;
    return modo<13u&&((mascara>>modo)&1u);
}
static void paineis(uvria_CFESSelectPlayer_3 *este)
{
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    uvria_CFETitle_Setup_texto(titulo,uvria_FTSstring(0x293),-1);
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,1.0f);
    if(uvria_CFESSelectPlayer_ms_eMode==0)uvria_CFEPanelScreen_AddPanel(&este->tela,6,3,0.13f);
    else if(modo_com_peso(0x1128u))uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,0.6f);
    else if(uvria_FE_eMode!=11)uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,0.4f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);
}
static void equipe_editavel(void)
{
    uvria_TCustomTeamData *dados=uvria_CDataBase_GetCustomTeamData(uvria_g_tEditingTeam.id);
    if(dados)memcpy(&uvria_g_tEditingTeam,dados,sizeof uvria_g_tEditingTeam);
    else {
        uvria_CDataBase_DefaultCustomTeam(&uvria_g_tEditingTeam,uvria_g_tEditingTeam.id);
        uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam,true,true);
    }
}
static void campo_e_uniforme(uvria_CFESSelectPlayer_3 *este)
{
    uvria_CFESSelectPlayer_SetupTables(este);
    if(este->campo){
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,1);
        uvria_CFEPanel_NullComponent(p,este->campo);
        if(este->campo)este->campo->vt->destroi_e_apaga(este->campo);
        este->campo=NULL;
    }
    if(modo_com_peso(0x1138u))uvria_CFESSelectPlayer_SetupPitch(este);
    uvria_CGfxPlayer_FreeKits();
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESSelectPlayer_ms_tBuildKitTextures);
    uvria_CGfxKits_LoadKitTeamTextures(este->time,&uvria_CFESSelectPlayer_ms_tBuildKitTextures,&uvria_g_tGlobalTexLoadOptions.uniforme,uvria_GFXSPEC_pSpecification->resolucao/2,15,false);
}
static void menu_edicao(uvria_CFESSelectPlayer_3 *este)
{
    if(uvria_CFESSelectPlayer_ms_eMode){este->menu=NULL;return;}
    uvria_Paineis_selecao_3 *p=uvria_novo_vetor(sizeof *p,0,0);
    memset(p,0,sizeof *p);
    for(int32_t i=0;i<3;i++)p->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,1,i+1);
    uvria_Menu_selecao_3 *m=uvria_novo(sizeof *m,0,0);
    este->menu=uvria_CFEPanelMenu_cria(m,p->itens,uvria_s_iEditPlayersButtonItems,3,90,false,-1);
}
static void caixa_jogador(uvria_CFESSelectPlayer_3 *este)
{
    uvria_CFEComponent *c=uvria_novo(sizeof *c,0,0);
    uvria_CFEPlayerInfoDialog_cria(c);
    uvria_CFESSelectPlayer_ms_pPlayerDialog=c;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&p->peca);
    uvria_CFEPlayerInfoDialog_Init(c,0,0,r);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_CFEPanel_AddComponent(p,uvria_CFESSelectPlayer_ms_pPlayerDialog,0,0,0,false,false);
    uvria_CTeamLineup *l=uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(este->time));
    uvria_CTeamRoles *funcoes=uvria_CTeamManagement_GetRoles(uvria_CTeam_GetTeamMan(este->time));
    int32_t i=uvria_CTeamLineup_GetIndex(l,uvria_CTeamRoles_GetPlayerRole(funcoes,0));
    if(i==0||i>10)i=10;
    uvria_CFETeamTable_NewSelectionEvent(uvria_CFESSelectPlayer_ms_pTeamTable,0,i,0);
    uvria_Info_selecao_3 *j=uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESSelectPlayer_ms_pTeamTable,0);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_CFESSelectPlayer_ms_pPlayerInfo=j;
    uvria_CFESSelectPlayer_ms_iPlayerID=j->id;
    uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFESSelectPlayer_ms_pPlayerDialog,uvria_CFESSelectPlayer_time_id,j,uvria_CFESSelectPlayer_ms_bHomeKit^1,&uvria_CFESSelectPlayer_ms_tBuildKitTextures,NULL,-1,0);
    uvria_CFEPanel_SetTitle(p,uvria_CFESSelectPlayer_ms_pPlayerInfo->sobrenome);
}
static void ajuda(void)
{
    if(((uint32_t)uvria_CFESSelectPlayer_ms_eMode&~1u)==2u&&!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x20)){
        bool controles=uvria_MP_cMyProfile.controles;
        const uvria_letra *titulo=uvria_FTSstring(0x533);
        const uvria_letra *texto=uvria_FTSstring(controles?0xa39:0x554);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x20);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}
/* _ZN16CFESSelectPlayer4InitEPvS0_ @0023f584
*/
void uvria_CFESSelectPlayer_Init(uvria_CFESSelectPlayer_3 *este,uvria_CTeam *time,int32_t modo)
{
    if(uvria_CContext_ms_pThis->direcao==2)return;
    este->time=time;
    uvria_CFESSelectPlayer_ms_eMode=modo;
    paineis(este);
    (void)uvria_CMatchSetup_GetUserSide(0);
    uvria_CFESSelectPlayer_time_id=este->time->id;
    if(uvria_CFESSelectPlayer_ms_eMode==0)equipe_editavel();
    campo_e_uniforme(este);
    menu_edicao(este);
    caixa_jogador(este);
    ajuda();
}

typedef struct uvria_TTeamPlayerLink uvria_TTeamPlayerLink;
typedef struct uvria_CMessageBox uvria_CMessageBox;
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_bLoadGameE) extern bool uvria_CFESSelectPlayer_ms_bLoadGame;
UVRIA_JOGO(g_bUpdatePlayerTable) extern bool uvria_g_bUpdatePlayerTable;
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t botao,bool ativo);
UVRIA_JOGO(_ZN16CFESSelectPlayer17InitLoadingScreenEv) extern void uvria_CFESSelectPlayer_InitLoadingScreen(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN12CFETeamTable22GetSelectedPlayerIndexEi) extern int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_Peca_selecao_3 *este,int32_t coluna);
UVRIA_JOGO(_ZN8CFEPitch17SetHighlightIndexEib) extern void uvria_CFEPitch_SetHighlightIndex(uvria_CFEComponent *este,int32_t i,bool ativo);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time,uvria_TTeamPlayerLink *saida,int32_t indice);
UVRIA_JOGO(_ZN20CFESelectShirtNumber9SetPlayerEP11TPlayerInfoP15TTeamPlayerLink) extern void uvria_CFESelectShirtNumber_SetPlayer(uvria_Info_selecao_3 *jogador,uvria_TTeamPlayerLink *time);
UVRIA_JOGO(_ZN16CFESSelectPlayer14EditShirtNumCBEiPv) extern bool uvria_CFESSelectPlayer_EditShirtNumCB(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN20CFESelectShirtNumber4InitEP11CMessageBox) extern void uvria_CFESelectShirtNumber_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN20CFESelectShirtNumber8ShutdownEv) extern void uvria_CFESelectShirtNumber_Shutdown(void);
UVRIA_JOGO(_ZN20CFESelectShirtNumber6RenderEPv) extern void uvria_CFESelectShirtNumber_Render(void *dados);
UVRIA_JOGO(_ZN20CFESelectShirtNumber7ProcessEv) extern int32_t uvria_CFESelectShirtNumber_Process(void);
UVRIA_JOGO(_ZN22CFEBootsColourSelector8SetBootsEi) extern void uvria_CFEBootsColourSelector_SetBoots(int32_t botas);
UVRIA_JOGO(_ZN16CFESSelectPlayer11EditBootsCBEiPv) extern bool uvria_CFESSelectPlayer_EditBootsCB(int32_t opcao,void *dados);
UVRIA_JOGO(_ZN22CFEBootsColourSelector4InitEP11CMessageBox) extern void uvria_CFEBootsColourSelector_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN22CFEBootsColourSelector8ShutDownEv) extern void uvria_CFEBootsColourSelector_ShutDown(void);
UVRIA_JOGO(_ZN22CFEBootsColourSelector6RenderEPv) extern void uvria_CFEBootsColourSelector_Render(void *dados);
UVRIA_JOGO(_ZN22CFEBootsColourSelector7ProcessEv) extern int32_t uvria_CFEBootsColourSelector_Process(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*cb)(int32_t,void *),void *dados,void (*init)(uvria_CMessageBox *),void (*fim)(void),void (*render)(void *),int32_t (*process)(void),const uvria_letra *texto,int32_t tipo,bool modal);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(_ZN12CFETeamTable10FillTablesEv) extern void uvria_CFETeamTable_FillTables(uvria_Peca_selecao_3 *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN16CFESSelectPlayer13AcceptProcessEiPv) extern bool uvria_CFESSelectPlayer_AcceptProcess(int32_t nao_usado,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN17CFESCustomDataHub12Set3DPlayersEb) extern void uvria_CFESCustomDataHub_Set3DPlayers(bool ativo);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar,bool b,bool c);

static void atualiza_jogador(uvria_CFESSelectPlayer_3 *este)
{
    uvria_CFESSelectPlayer_ms_pPlayerDialog->vt->Process(uvria_CFESSelectPlayer_ms_pPlayerDialog);
    uvria_Peca_selecao_3 *t=uvria_CFESSelectPlayer_ms_pTeamTable;
    if(t->vt->Process(t)) {
        (void)uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESSelectPlayer_ms_pTeamTable,0);
        uvria_Info_selecao_3 *antigo=uvria_CFESSelectPlayer_ms_pPlayerInfo;
        uvria_Info_selecao_3 *novo=uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESSelectPlayer_ms_pTeamTable,0);
        if(antigo!=novo) {
            uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
            uvria_CFESSelectPlayer_ms_pPlayerInfo=novo;
            uvria_CFESSelectPlayer_ms_iPlayerID=novo->id;
            uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFESSelectPlayer_ms_pPlayerDialog,uvria_CFESSelectPlayer_time_id,novo,uvria_CFESSelectPlayer_ms_bHomeKit^1,&uvria_CFESSelectPlayer_ms_tBuildKitTextures,NULL,-1,0);
            uvria_CFEPanel_SetTitle(p,uvria_CFESSelectPlayer_ms_pPlayerInfo->sobrenome);
        }
    }
    if(este->campo){
        este->campo->vt->Process(este->campo);
        for(int32_t i=0;i<11;i++){
            bool ativo=i==uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESSelectPlayer_ms_pTeamTable,0);
            if(!ativo)ativo=i==uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESSelectPlayer_ms_pTeamTable,1);
            uvria_CFEPitch_SetHighlightIndex(este->campo,i,ativo);
        }
    }
}
static void edita_jogador(uvria_CFESSelectPlayer_3 *este)
{
    if(uvria_CFESSelectPlayer_ms_eMode!=0)return;
    uvria_Menu_selecao_3 *m=este->menu;
    if(!m->peca.vt->Process(&m->peca))return;
    int32_t opcao=este->menu->selecao;
    uvria_TTeamPlayerLink *time=uvria_CDataBase_GetTeamLink(uvria_CFESSelectPlayer_time_id,NULL,0);
    if(opcao==2){
        uvria_CFEBootsColourSelector_SetBoots(uvria_CFESSelectPlayer_ms_pPlayerInfo->botas);
        const uvria_letra *titulo=uvria_FTSstring(0x928);
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESSelectPlayer_EditBootsCB,NULL,uvria_CFEBootsColourSelector_Init,uvria_CFEBootsColourSelector_ShutDown,uvria_CFEBootsColourSelector_Render,uvria_CFEBootsColourSelector_Process,titulo,0,true);
    } else if(opcao==1){
        uvria_CFESelectShirtNumber_SetPlayer(uvria_CFESSelectPlayer_ms_pPlayerInfo,time);
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESSelectPlayer_EditShirtNumCB,(void *)1,uvria_CFESelectShirtNumber_Init,uvria_CFESelectShirtNumber_Shutdown,uvria_CFESelectShirtNumber_Render,uvria_CFESelectShirtNumber_Process,NULL,1,true);
    } else if(opcao==0)uvria_FE_ForwardToScreen(0x41,true,este->time,NULL);
}
static void atualiza_lista(uvria_CFESSelectPlayer_3 *este)
{
    if(!uvria_g_bUpdatePlayerTable)return;
    uvria_CTeam *time=este->time;
    int32_t id=time->id;
    uvria_TPlayerInfo *jogadores=time->jogadores;
    uvria_CTeamManagement *tecnico=uvria_CTeam_GetTeamMan(time);
    uvria_CDataBase_ExpandTeam(time,jogadores,NULL,id,tecnico,-1,false,0);
    uvria_CFETeamTable_FillTables(uvria_CFESSelectPlayer_ms_pTeamTable);
    uvria_g_bUpdatePlayerTable=false;
    uvria_Info_selecao_3 *j=uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESSelectPlayer_ms_pTeamTable,0);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_CFEPanel_SetTitle(p,j->sobrenome);
}
static void acoes_de_ajuda(uvria_CFESSelectPlayer_3 *este)
{
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    switch(acao){
        case 0: {
            uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
            /* O primeiro argumento de AcceptProcess não é lido pela original. */
            uvria_CFESSelectPlayer_AcceptProcess(0,p);
            break;
        }
        case 6: {
            bool controles=uvria_MP_cMyProfile.controles;
            const uvria_letra *titulo=uvria_FTSstring(0x533);
            const uvria_letra *texto=uvria_FTSstring(controles?0xa39:0x554);
            uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
            uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x20);
            uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
            break;
        }
        case 1:
            if(uvria_CFESSelectPlayer_ms_eMode==0)uvria_CFESCustomDataHub_Set3DPlayers(true);
            else if(uvria_CFESSelectPlayer_ms_eMode==2)uvria_FE_SetFlowStep(0);
            uvria_FE_BackToScreen(true,false,true);
            break;
    }
}
/* _ZN16CFESSelectPlayer7ProcessEv @00240558
*/
void uvria_CFESSelectPlayer_Process(uvria_CFESSelectPlayer_3 *este)
{
    if(uvria_CFESSelectPlayer_ms_bLoadGame){
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,false);
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,1,false);
        uvria_CFESSelectPlayer_InitLoadingScreen();
    } else {
        uvria_CFEPanelScreen_Process(&este->tela);
        atualiza_jogador(este);
        edita_jogador(este);
        atualiza_lista(este);
    }
    acoes_de_ajuda(este);
}
