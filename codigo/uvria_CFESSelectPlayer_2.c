/* Seleção do jogador e visualização do modelo. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFE3DPlayer_2.h"
#include "uvria_CFEPitch_2.h"
typedef struct { uvria_CFEPanelScreen tela; uvria_CTeam *time; uvria_CFEPitch_2 *campo; uvria_CFEComponent *extra; } uvria_SelecaoJogador_2;
UVRIA_LAYOUT32(uvria_SelecaoJogador_2,campo,0xf0);
UVRIA_JOGO(_ZN16CFESSelectPlayer16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pPlayerDialog;
UVRIA_JOGO(_ZN16CFESSelectPlayer13ms_pTeamTableE) extern uvria_CFEComponent *uvria_CFESSelectPlayer_ms_pTeamTable;
UVRIA_JOGO(_ZN16CFESSelectPlayer20ms_tBuildKitTexturesE) extern uvria_KitTexturas_2 uvria_CFESSelectPlayer_ms_tBuildKitTextures;
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_KitTexturas_2 *);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *);
static void libera(uvria_CFEComponent **p)
{
    if(*p) { (*p)->vt->destroi_e_apaga(*p); *p=NULL; }
}
/* _ZN16CFESSelectPlayer4ExitEv @00240168
*/
void uvria_CFESSelectPlayer_Exit(uvria_SelecaoJogador_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    libera(&uvria_CFESSelectPlayer_ms_pPlayerDialog);
    libera(&uvria_CFESSelectPlayer_ms_pTeamTable);
    if(este->campo) { este->campo->peca.vt->destroi_e_apaga(&este->campo->peca); este->campo=NULL; }
    libera(&este->extra);
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESSelectPlayer_ms_tBuildKitTextures);
}
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(uvria_CFEScreen *);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *,int32_t,bool);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *,uvria_TRect *);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *);
/* _ZN16CFESSelectPlayer8Render3DEv @00240b1c */
void uvria_CFESSelectPlayer_Render3D(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera(&este->tela);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    bool ativo=uvria_CMessageBoxHandler_GetActive();
    if(!ativo) {
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,1,0);
        uvria_TRect r=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)p);
        uvria_CFEPlayerInfoDialog_Render3D(uvria_CFESSelectPlayer_ms_pPlayerDialog,&r);
    }
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch,-1,true);
    if(!ativo) uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFESSelectPlayer_ms_pPlayerDialog);
}

#include "uvria_CMatchSetup.h"
#include "uvria_CSeasonInfo.h"
typedef struct { uint8_t desconhecido_0[0x8c48 + UVRIA_PONTEIROS(6)]; uint8_t opcoes[4],flag; } uvria_PerfilCarregamento_2;
typedef struct { uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)]; uvria_CTeam times[2]; uint8_t desconhecido_4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)]; uint8_t lado; } uvria_GameCarregamento_2;
UVRIA_LAYOUT32(uvria_GameCarregamento_2,lado,0x863c);
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilCarregamento_2 uvria_MP_cMyProfile;
UVRIA_JOGO(tGame) extern uvria_GameCarregamento_2 uvria_tGame;
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *,bool);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_TSeasonMatchScoreInfo *);
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int32_t uvria_CGameSetup_GetPlayerSide(int32_t);
UVRIA_JOGO(_ZN10CGameSetup23GetFixedPlayerControlIDEi) extern int32_t uvria_CGameSetup_GetFixedPlayerControlID(int32_t);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int32_t,const uvria_TControlSettings *);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t);
UVRIA_JOGO(_ZN14CLoadingScreen15RemoveMatchInfoEv) extern void uvria_CLoadingScreen_RemoveMatchInfo(void);
UVRIA_JOGO(_ZN14CLoadingScreen17RemoveExtraPanelsEv) extern void uvria_CLoadingScreen_RemoveExtraPanels(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int32_t,bool);
/* _ZN16CFESSelectPlayer17InitLoadingScreenEv @0023f3f0 */
void uvria_CFESSelectPlayer_InitLoadingScreen(void)
{
    uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo,false);
    uvria_CSeason_GenerateCurrentTurnScores(NULL);
    uvria_CCredits_ms_bDuringMatchCredits=false;
    uvria_TControlSettings controle={0};
    controle.lado=uvria_CGameSetup_GetPlayerSide(0);
    controle.controle=uvria_CGameSetup_GetFixedPlayerControlID(controle.lado);
    for(int32_t i=0;i<4;++i) controle.opcoes[i]=uvria_MP_cMyProfile.opcoes[i];
    controle.desconhecido_8=uvria_MP_cMyProfile.flag;
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(uvria_CSeason_GetUserTeamID()!=uvria_tGame.times[0].id,&controle);
    uvria_FE_SetFlowStep(uvria_CSeason_GetIsManagerMode()?6:5);
    uvria_CLoadingScreen_RemoveMatchInfo();
    uvria_CLoadingScreen_RemoveExtraPanels();
    uvria_Context_SwitchTo(1,true);
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPitchC1Ev) extern uvria_CFEPitch_2 *uvria_CFEPitch_cria(uvria_CFEPitch_2 *);
UVRIA_JOGO(_ZN8CFEPitch5SetupEP5CTeamfbb) extern void uvria_CFEPitch_Setup(uvria_CFEPitch_2 *,uvria_CTeam *,float,bool,bool);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN16CFESSelectPlayer10SetupPitchEv @0023ffb0
*/
void uvria_CFESSelectPlayer_SetupPitch(uvria_SelecaoJogador_2 *este)
{
    if(este->campo) este->campo->peca.vt->destroi_e_apaga(&este->campo->peca);
    este->campo=uvria_CFEPitch_cria(uvria_novo(sizeof(uvria_CFEPitch_2),0,0));
    uvria_CFEPitch_Setup(este->campo,&uvria_tGame.times[uvria_tGame.lado],100.0f,true,false);
    este->campo->marca_ac=false;
    este->campo->marca_ad=false;
    este->campo->marca_af=false;
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,1,1);
    uvria_CFEComponent *p=&este->campo->peca;
    float w=uvria_CFEComponent_GetDrawW(p);
    float h=uvria_CFEComponent_GetDrawH(&este->campo->peca);
    uvria_CFEPanel_AddComponent(painel,p,w*-0.5f,h*-0.5f,3,false,false);
}

typedef struct { uint16_t id; uint8_t desconhecido_2[0x55-2]; uint8_t camisa; uint8_t desconhecido_56[0x74-0x56]; } uvria_FichaCamisa_2;
UVRIA_LAYOUT_FIXO(uvria_FichaCamisa_2,camisa,0x55);
UVRIA_TAMANHO_FIXO(uvria_FichaCamisa_2,0x74);
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern uvria_FichaCamisa_2 *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_iPlayerIDE) extern int32_t uvria_CFESSelectPlayer_ms_iPlayerID;
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;
UVRIA_JOGO(_ZN20CFESelectShirtNumber15ms_pOtherPlayerE) extern uvria_FichaCamisa_2 *uvria_CFESelectShirtNumber_ms_pOtherPlayer;
typedef struct {int32_t id; uint8_t desconhecido_4[0x1470-4];} uvria_EquipeEdicao_2;
UVRIA_JOGO(g_tEditingTeam) extern uvria_EquipeEdicao_2 uvria_g_tEditingTeam;
UVRIA_JOGO(g_bUpdatePlayerTable) extern bool uvria_g_bUpdatePlayerTable;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReloadKitsE) extern bool uvria_CFESCustomDataHub_ms_bReloadKits;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18UpdateAtlasTextureEv) extern void uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFEComponent *);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uint8_t *uvria_CDataBase_GetTeamSpecificData(int32_t,int32_t,void *,int32_t);
UVRIA_JOGO(_ZN12CFETeamTable23UpdateSelectedPlayerRowEv) extern void uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFETeamTable9GetPlayerEi) extern uvria_FichaCamisa_2 *uvria_CFETeamTable_GetPlayer(uvria_CFEComponent *,int32_t);
UVRIA_JOGO(_ZN12CFETeamTable9UpdateRowEiiP11TPlayerInfo) extern void uvria_CFETeamTable_UpdateRow(uvria_CFEComponent *,int32_t,int32_t,uvria_FichaCamisa_2 *);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *);


bool uvria_CFESSelectPlayer_EditShirtNumCB(int32_t opcao,void *dados)
{
    (void)dados;
    if(opcao==1) {
        uvria_CFESSelectPlayer_ms_pPlayerInfo->camisa=(uint8_t)uvria_CFESelectShirtNumber_numero;
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESSelectPlayer_ms_pPlayerDialog);
        uvria_g_bUpdatePlayerTable=true;
        uvria_CFESCustomDataHub_ms_bReloadKits=true;
    } else if(opcao==0) {
        uint8_t numero=(uint8_t)uvria_CFESelectShirtNumber_numero;
        uint8_t *camisa=uvria_CDataBase_GetTeamSpecificData(uvria_g_tEditingTeam.id,uvria_CFESSelectPlayer_ms_iPlayerID,NULL,0);
        uvria_CFESSelectPlayer_ms_pPlayerInfo->camisa=numero;
        *camisa=numero;
        uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFESSelectPlayer_ms_pTeamTable);
        uvria_FichaCamisa_2 *outro=uvria_CFESelectShirtNumber_ms_pOtherPlayer;
        if(outro) {
            int32_t indice=-1;
            for(int32_t i=0;i<32;++i) {
                if(uvria_CFETeamTable_GetPlayer(uvria_CFESSelectPlayer_ms_pTeamTable,i)->id==outro->id) { indice=i;break; }
            }
            int32_t grupo=0;
            if(indice>=18){grupo=2;indice-=18;}
            else if(indice>10){grupo=1;indice-=11;}
            uvria_CFETeamTable_UpdateRow(uvria_CFESSelectPlayer_ms_pTeamTable,grupo,indice,outro);
        }
        uvria_CDataBase_Save(NULL);
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESSelectPlayer_ms_pPlayerDialog);
        uvria_CFESCustomDataHub_ms_bReloadKits=true;
    }
    return false;
}

typedef struct {int32_t tipo,indice;uvria_TPlayerInfo *jogador;int32_t linha,coluna;} uvria_SelecaoTabelaJogador_2;
typedef struct {uvria_CFEComponent peca;uvria_CFEComponent *titulares,*reservas,*extras,*stats;uint8_t mostrar[4];uint32_t flags;uvria_CTeam *time;uvria_CTeamManagement *tecnico;uvria_SelecaoTabelaJogador_2 selecao[2];int32_t ativa;uint8_t unica,mostra_stats,alterada,desconhecido_f3;} uvria_TabelaSelecaoJogador_2;
UVRIA_TAMANHO32(uvria_TabelaSelecaoJogador_2,0xf4);
UVRIA_JOGO(_ZN12CFETeamTableC2EP5CTeamjbb) extern uvria_TabelaSelecaoJogador_2 *uvria_CFETeamTable_cria(uvria_TabelaSelecaoJogador_2 *,uvria_CTeam *,uint32_t,bool,bool);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN8CFETable12SetTitleRectEffff) extern void uvria_CFETable_SetTitleRect(uvria_CFEComponent *,float,float,float,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *,uint32_t,float,float,float,float);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *,uint32_t,int32_t,int32_t,uvria_CXGSVector32x2,float);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *,uvria_CFEScroller *,uvria_CFEScreen *);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
/* _ZN16CFESSelectPlayer11SetupTablesEv @0023fb88
*/
void uvria_CFESSelectPlayer_SetupTables(uvria_SelecaoJogador_2 *este)
{
    uvria_TabelaSelecaoJogador_2 *t=uvria_novo(sizeof *t,0,0);
    t=uvria_CFETeamTable_cria(t,este->time,0x6f,false,true);
    uvria_CFESSelectPlayer_ms_pTeamTable=&t->peca;
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    uvria_CFEPanel_AddComponent(p,t->titulares,0,20.0f,0,true,false);
    void (*seth)(uvria_CFEComponent *,float)=t->titulares->vt->SetH;
    seth(t->titulares,(uvria_CFEComponent_GetDrawH(&p->peca)-20.0f)-1.0f);
    float x=uvria_CFEComponent_GetDrawX(&p->peca),y=uvria_CFEComponent_GetDrawY(&p->peca),w=uvria_CFEComponent_GetDrawW(&p->peca);
    uvria_CFETable_SetTitleRect(t->titulares,x+1.0f,y,w-1.0f,-1.0f);
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x255));
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,3,0);
    uvria_CFEPanel_AddComponent(p,t->reservas,0,20.0f,0,true,false);
    x=uvria_CFEComponent_GetDrawX(&p->peca);y=uvria_CFEComponent_GetDrawY(&p->peca);w=uvria_CFEComponent_GetDrawW(&p->peca);
    uvria_CFETable_SetTitleRect(t->reservas,x+1.0f,y,w-1.0f,-1.0f);
    uvria_CFEPanel_SetTitle(p,uvria_FTSstring(0x28e));
    if(t->extras) {
        float h=uvria_CFEComponent_GetDrawH(t->reservas)+20.0f;
        uvria_CFEPanel_AddComponent(p,t->extras,0,h,0,true,false);
        x=uvria_CFEComponent_GetDrawX(&p->peca);w=uvria_CFEComponent_GetDrawW(&p->peca);
        uvria_CFETable_SetTitleRect(t->extras,x+1.0f,-1.0f,w-1.0f,-1.0f);
        if(t->extras) {
            uvria_CFEScreen *tela=&este->tela.tela;
            uvria_CFEScreen_Scroller_Init(tela,1);
            x=uvria_CFEComponent_GetDrawX(t->extras);y=uvria_CFEComponent_GetDrawY(t->extras);w=uvria_CFEComponent_GetDrawW(t->extras);h=uvria_CFEComponent_GetDrawH(t->extras);
            uvria_CFEScreen_Scroller_SetScrollableArea(tela,0,x,y,w,h+20.0f);
            x=uvria_CFEComponent_GetDrawX(t->extras);y=uvria_CFEComponent_GetDrawY(t->extras);w=uvria_CFEComponent_GetDrawW(t->extras);
            float py=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,3,0));
            float ph=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela,3,0));
            float ey=uvria_CFEComponent_GetDrawY(t->extras);
            uvria_CFEScreen_Scroller_SetTouchableArea(tela,0,x,y,w,((py+ph)-ey)-1.0f);
            uvria_CXGSVector32x2 tamanho={uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight};
            uvria_CFEScreen_Scroller_SetStyle(tela,0,1,0,tamanho,3.0f);
            uvria_CFEComponent_SetScroller(t->extras,uvria_CFEScreen_Scroller_Get(tela,0),tela);
        }
    }
}
