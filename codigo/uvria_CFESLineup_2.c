/* Montagem da tabela de escalação e painéis. */
#include "uvria_CFESLineup.h"
#include "uvria_CTeam.h"
typedef struct {void (*destroi)(uvria_CFEComponent *);void (*destroi_e_apaga)(uvria_CFEComponent *);bool (*Process)(uvria_CFEComponent *);void (*Render)(uvria_CFEComponent *);void (*SetW)(uvria_CFEComponent *,float);void (*SetH)(uvria_CFEComponent *,float);float (*GetXOffset)(uvria_CFEComponent *);float (*GetYOffset)(uvria_CFEComponent *);} uvria_VTLineup_2;
typedef struct {
    const uvria_VTLineup_2 *vt;uvria_TRect desenho;uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;
    bool ativo;uint8_t desconhecido_1d[3];uvria_CFEPanel *painel;
    uvria_TPoint copias[8];bool desenhando_copias;uint8_t desconhecido_65[3];
    int32_t ancora,desvio_x,desvio_y;uvria_TRect toque,desenho_inicial,toque_inicial;
} uvria_CompLineup_2;
UVRIA_LAYOUT32(uvria_CompLineup_2,ativo,0x1c);
UVRIA_TAMANHO32(uvria_CompLineup_2,0xa4);
typedef struct {int32_t tipo,indice;uvria_TPlayerInfo *jogador;int32_t linha,coluna;} uvria_SelecaoLineup_2;
typedef struct {
    uvria_CompLineup_2 peca;uvria_CompLineup_2 *tabelas[4];bool mostrar[4];
    uint32_t flags;uvria_CTeam *time;uvria_CTeamManagement *tecnico;
    uvria_SelecaoLineup_2 selecao[2];int32_t ativa;bool unica,stats,alterada,desconhecido_f3;
} uvria_TabelaLineup_2;
UVRIA_TAMANHO32(uvria_TabelaLineup_2,0xf4);
typedef struct {uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)];bool em_partida;} uvria_JogoLineup_2;
UVRIA_JOGO(tGame) extern uvria_JogoLineup_2 uvria_tGame;
UVRIA_JOGO(_ZN10CFESLineup8ms_pTeamE) extern uvria_CTeam *uvria_CFESLineup_time;
UVRIA_JOGO(_ZN10CFESLineup13ms_pTeamTableE) extern uvria_TabelaLineup_2 *uvria_CFESLineup_tabela;
UVRIA_JOGO(_ZN10CFESLineup15ms_uPlayerCountE) extern uint32_t uvria_CFESLineup_ms_uPlayerCount;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(FE_eMode) extern uint32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFETeamTableC2EP5CTeamjbb) extern uvria_TabelaLineup_2 *uvria_CFETeamTable_cria(uvria_TabelaLineup_2 *,uvria_CTeam *,uint32_t,bool,bool);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel17NullAllComponentsEv) extern void uvria_CFEPanel_NullAllComponents(uvria_CFEPanel *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN8CFETable12SetTitleRectEffff) extern void uvria_CFETable_SetTitleRect(uvria_CompLineup_2 *,float,float,float,float);
/* _ZN10CFESLineup11SetupTablesEv @0026d614
*/
void uvria_CFESLineup_SetupTables(uvria_CFESLineup *este)
{
    uvria_CFESLineup_ms_uPlayerCount=uvria_CFESLineup_time->total_jogadores;
    if(uvria_CFESLineup_tabela) {
        uvria_CompLineup_2 *p=&uvria_CFESLineup_tabela->peca;p->vt->destroi_e_apaga((uvria_CFEComponent *)p);
    }
    uint32_t flags=uvria_CFESLineup_modo_tecnico==1?0x67u:0x4fu;
    if(uvria_FE_eMode<13&&((1u<<uvria_FE_eMode)&0x1038u)&&uvria_CSeason_GetIsManagerMode()&&!uvria_tGame.em_partida&&uvria_CFESLineup_modo_tecnico==1) flags|=0x100u;
    uvria_CFESLineup_tabela=uvria_CFETeamTable_cria(uvria_novo(sizeof(uvria_TabelaLineup_2),0,0),uvria_CFESLineup_time,flags,false,true);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CFEPanel_NullAllComponents(p);uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x255));
    uvria_CompLineup_2 *tab=uvria_CFESLineup_tabela->tabelas[0];
    void (*seth)(uvria_CFEComponent *,float)=tab->vt->SetH;
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    seth((uvria_CFEComponent *)tab,(h-20.0f)-1.0f);
    uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[0],0,20.0f,0,true,false);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,0);
    uvria_CFEPanel_NullAllComponents(p);uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x28e));
    uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[1],0,20.0f,0,true,false);
    tab=uvria_CFESLineup_tabela->tabelas[2];
    if(tab) {
        h=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[1]);
        uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)tab,0,h+20.0f,0,true,false);
    }
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,1);uvria_CFEPanel_NullAllComponents(p);
    if(uvria_CFESLineup_tabela->tabelas[3]) {
        uvria_CFEPanel_AddComponent(p,(uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[3],0,0,0,true,true);
        uvria_CFETable_SetTitleRect(uvria_CFESLineup_tabela->tabelas[3],-1,-1,-1,14);
        h=uvria_CFEComponent_GetDrawH(&p->peca);
        tab=uvria_CFESLineup_tabela->tabelas[3];
        tab->vt->SetH((uvria_CFEComponent *)tab,(float)(int32_t)(h+1.0f));
        if(uvria_CFESLineup_tabela->tabelas[3]) uvria_CFESLineup_tabela->tabelas[3]->ativo=false;
    }
}

#include "uvria_CFE3DPlayer_2.h"
typedef struct {uint8_t desconhecido_0[0x2c];uint8_t duracao;uint8_t desconhecido_2d[7];uint8_t transferivel,emprestado;uint8_t desconhecido_36[10];} uvria_EstadoLineup_2;
UVRIA_TAMANHO_FIXO(uvria_EstadoLineup_2,0x40);
typedef struct {uint8_t desconhecido_0[9 + UVRIA_PONTEIROS(1)];bool bloqueada;uint8_t desconhecido_a[0x30-0xa + UVRIA_PONTEIROS(3)];const char *imagem;uint8_t desconhecido_34[4];} uvria_OpcaoLineup_2;
typedef struct {uvria_CFEComponent peca;uint8_t desconhecido_a4[0xbc-0xa4];uint8_t *alteradas;uint8_t desconhecido_c0[8];uvria_OpcaoLineup_2 *opcoes;uvria_CFEPanel **paineis;uint8_t desconhecido_d0[8];} uvria_MenuLineup_2;
UVRIA_LAYOUT32(uvria_MenuLineup_2,opcoes,0xc8);
UVRIA_JOGO(_ZN10CFESLineup22ms_tTableSelectionInfoE) extern uvria_SelecaoLineup_2 uvria_CFESLineup_ms_tTableSelectionInfo;
UVRIA_JOGO(_ZN10CFESLineup17ms_pCurrentPlayerE) extern uvria_TPlayerInfo *uvria_CFESLineup_jogador;
UVRIA_JOGO(_ZN10CFESLineup22ms_pCurrentPlayerStateE) extern uvria_EstadoLineup_2 *uvria_CFESLineup_estado;
UVRIA_JOGO(_ZN10CFESLineup16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESLineup_dialogo;
UVRIA_JOGO(_ZN10CFESLineup20ms_tBuildKitTexturesE) extern uvria_KitTexturas_2 uvria_CFESLineup_texturas;
UVRIA_JOGO(_ZN10CFESLineup12m_pPanelMenuE) extern uvria_MenuLineup_2 *uvria_CFESLineup_painel_menu;
UVRIA_JOGO(_ZN12CFETeamTable22GetSelectedPlayerIndexEi) extern int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_TabelaLineup_2 *,int32_t);
UVRIA_JOGO(_ZN12CFETeamTable16GetSelectionInfoEi) extern const uvria_SelecaoLineup_2 *uvria_CFETeamTable_GetSelectionInfo(uvria_TabelaLineup_2 *,int32_t);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *,int32_t);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoLineup_2 *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *,int32_t);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *,int32_t,uvria_TPlayerInfo *,int32_t,uvria_KitTexturas_2 *,void *,int32_t,int32_t);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int32_t);
typedef struct {uint8_t desconhecido_0[0x24];uvria_letra nome[16];} uvria_NomeLineup_2;
static void bloqueia(uvria_MenuLineup_2 *m,int32_t i,bool b)
{
    m->opcoes[i].bloqueada=b;m->paineis[i]->desconhecido_155[0]=b;
}
/* _ZN10CFESLineup13ProcessTablesEP14CFEPanelScreenb @00270648
*/
bool uvria_CFESLineup_ProcessTables(uvria_CFEPanelScreen *tela,bool forcar)
{
    int32_t antes=uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela,0);
    uvria_CompLineup_2 *p=&uvria_CFESLineup_tabela->peca;
    bool mudou=p->vt->Process((uvria_CFEComponent *)p);
    int32_t atual=uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela,0);
    uvria_CFESLineup_ms_tTableSelectionInfo=*uvria_CFETeamTable_GetSelectionInfo(uvria_CFESLineup_tabela,0);
    if(!((atual!=antes&&atual!=-1)||(atual>=0&&forcar))) return mudou;
    uvria_CFESLineup_jogador=uvria_CTeam_GetPlayerInfo(uvria_CFESLineup_time,atual);
    uvria_CTeamManagement *tecnico=uvria_CTeam_GetTeamMan(uvria_CFESLineup_time);
    uvria_CFESLineup_estado=uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico,uvria_CFESLineup_jogador->id);
    if(uvria_CFESLineup_dialogo) {
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        uvria_CFEComponent *d=uvria_CFESLineup_dialogo;
        int32_t time=uvria_CSeason_GetUserTeamID();
        uvria_CFEPlayerInfoDialog_SetupPlayer(d,time,uvria_CFESLineup_jogador,0,&uvria_CFESLineup_texturas,NULL,-1,0);
    }
    uvria_MenuLineup_2 *m=uvria_CFESLineup_painel_menu;
    uvria_EstadoLineup_2 *e=uvria_CFESLineup_estado;
    if(m) {
        bloqueia(m,0,e->emprestado||e->duracao>=5||e->transferivel);
        bloqueia(m,1,e->emprestado!=0);
    }
    if(uvria_CDataBase_IsTeamInternational(uvria_CFESLineup_time->id)&&(m=uvria_CFESLineup_painel_menu)) bloqueia(m,2,true);
    int32_t modo=uvria_CFESLineup_modo_tecnico;
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(tela,1,0);
    uvria_CFEPanel_SetTitle(painel,modo==1?((uvria_NomeLineup_2 *)uvria_CFESLineup_jogador)->nome:NULL);
    return mudou;
}

#include "uvria_CMyProfile.h"
typedef struct {uvria_CFEPanelScreen tela;uint8_t desconhecido_ec[0x100-0xec];bool inicializada;uint8_t estado[5],desconhecido_106[2];void *animacao;} uvria_InitLineup_2;
UVRIA_LAYOUT32(uvria_InitLineup_2,inicializada,0x100);
UVRIA_LAYOUT32(uvria_InitLineup_2,animacao,0x108);
typedef struct {uint8_t desconhecido_0[0x1c];int32_t resolucao;} uvria_GfxLineup_2;
typedef struct {uint32_t desconhecido_0;uint8_t opcoes[88 + UVRIA_PONTEIROS(1)];} uvria_TexOpLineup_2;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_GfxLineup_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_TexOpLineup_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib) extern void uvria_CGfxKits_LoadKitTeamTextures(void *,uvria_KitTexturas_2 *,const void *,int32_t,int32_t,bool);
UVRIA_JOGO(_ZN14CFEPanelScreen15DeleteAllPanelsEv) extern void uvria_CFEPanelScreen_DeleteAllPanels(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *,const uvria_letra *,int32_t);
UVRIA_JOGO(_ZN10CFESLineup10SetupPitchEv) extern void uvria_CFESLineup_SetupPitch(uvria_InitLineup_2 *);
UVRIA_JOGO(_ZN10CFESLineup16SetupTacticsMenuEv) extern void uvria_CFESLineup_SetupTacticsMenu(uvria_InitLineup_2 *);
UVRIA_JOGO(_ZN10CFESLineup14SetupRolesMenuEv) extern void uvria_CFESLineup_SetupRolesMenu(uvria_InitLineup_2 *);
UVRIA_JOGO(_ZN12CFETeamTable17NewSelectionEventE16eFETeamTableTypeii) extern void uvria_CFETeamTable_NewSelectionEvent(uvria_TabelaLineup_2 *,int32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN10CFESLineup17SetupPlayerDialogEi) extern void uvria_CFESLineup_SetupPlayerDialog(uvria_InitLineup_2 *,int32_t);
UVRIA_JOGO(_ZN10CFESLineup12SetupButtonsEv) extern void uvria_CFESLineup_SetupButtons(uvria_InitLineup_2 *);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *,uint32_t,int32_t,int32_t,uvria_CXGSVector32x2,float);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *,uvria_CFEScroller *,uvria_CFEScreen *);
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN10CFESLineup4InitEPvS0_ @0026d178
*/
void uvria_CFESLineup_Init(uvria_InitLineup_2 *este,uvria_CTeam *time,void *extra)
{
    (void)extra;
    if(time) uvria_CFESLineup_time=time;
    uvria_CFEPanelScreen_DeleteAllPanels(&este->tela);
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f);
    if(uvria_CFESLineup_modo_tecnico==0) uvria_CFEPanelScreen_AddPanel(&este->tela,6,2,1.0f);
    else {uvria_CFEPanelScreen_AddPanel(&este->tela,6,1,1.0f);uvria_CFEPanelScreen_AddPanel(&este->tela,6,4,0.2f);}
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    uvria_CFETitle_Setup_texto(titulo,uvria_FTSstring(0x13a),-1);
    uvria_CGfxKits_LoadKitTeamTextures(uvria_CFESLineup_time,&uvria_CFESLineup_texturas,&uvria_g_tGlobalTexLoadOptions.opcoes,uvria_GFXSPEC_pSpecification->resolucao/2,3,false);
    uvria_CFESLineup_SetupTables((uvria_CFESLineup *)este);
    if(uvria_CFESLineup_modo_tecnico==0) {
        uvria_CFESLineup_SetupPitch(este);uvria_CFESLineup_SetupTacticsMenu(este);
        memset(este->estado,0,sizeof este->estado);uvria_CFESLineup_SetupRolesMenu(este);
    } else {
        uvria_CFETeamTable_NewSelectionEvent(uvria_CFESLineup_tabela,0,0,0);
        uvria_CFESLineup_SetupPlayerDialog(este,0);uvria_CFESLineup_SetupButtons(este);
    }
    uvria_CFEScreen *t=&este->tela.tela;
    if(uvria_CFESLineup_tabela->tabelas[2]) {
        uvria_CFEScreen_Scroller_Init(t,1);
        float x=uvria_CFEComponent_GetDrawX((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        float y=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        float w=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        float h=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        uvria_CFEScreen_Scroller_SetScrollableArea(t,0,x,y,w,h+20.0f);
        x=uvria_CFEComponent_GetDrawX((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        y=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        w=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        float py=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,3,0));
        float ph=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,3,0));
        float ty=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2]);
        uvria_CFEScreen_Scroller_SetTouchableArea(t,0,x,y,w,((py+ph)-ty)-1.0f);
        uvria_CFEScreen_Scroller_SetStyle(t,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
        uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CFESLineup_tabela->tabelas[2];
        uvria_CFEComponent_SetScroller(p,uvria_CFEScreen_Scroller_Get(t,0),t);
    }
    este->inicializada=true;
    int32_t modo=uvria_CFESLineup_modo_tecnico;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    uvria_CFEPanel_SetTitle(p,modo==1?((uvria_NomeLineup_2 *)uvria_CFESLineup_jogador)->nome:NULL);
    if(uvria_CMatchSetup_IsAnyTournMode()&&!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x4000)&&uvria_CSeason_GetIsManagerMode()&&uvria_CFESLineup_modo==0) {
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x4000);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        const uvria_letra *a=uvria_FTSstring(0x7d),*b=uvria_FTSstring(0xad4);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,a,b,0,NULL,0,0x80,false);
    }
}
