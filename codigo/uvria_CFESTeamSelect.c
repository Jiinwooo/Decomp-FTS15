/* Seleção de times: painéis, rolagem e estado compartilhado dos dois jogadores. */
#include "uvria_CFESTeamSelect.h"
#include "uvria_CTeam.h"
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFESTeamSelect15m_pTeamSelectorE) extern uvria_CFEComponent *uvria_CFESTeamSelect_grades[2];
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFECompControl5ClearEv) extern void uvria_CFECompControl_Clear(void);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN14CFESTeamSelect12InitHelpTextEv @002749c0 */
void uvria_CFESTeamSelect_InitHelpText(uvria_CFESTeamSelect *este)
{
    if (!uvria_XNET_bAreLinked) {
        uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
    }
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(0x37),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
}
/* _ZN14CFESTeamSelect15InitCompControlEv @00274a44 */
void uvria_CFESTeamSelect_InitCompControl(uvria_CFESTeamSelect *este)
{
    (void)este;
}
/* _ZN14CFESTeamSelect4ExitEv @002754a4 */
void uvria_CFESTeamSelect_Exit(uvria_CFESTeamSelect *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela); uvria_CFECompControl_Clear();
    for (size_t i=0;i<sizeof uvria_CFESTeamSelect_grades/sizeof *uvria_CFESTeamSelect_grades;++i) {
        uvria_CFEComponent *grade=uvria_CFESTeamSelect_grades[i];
        if (grade) { grade->vt->destroi_e_apaga(grade); uvria_CFESTeamSelect_grades[i]=NULL; }
    }
}
/* _ZN14CFESTeamSelect6RenderEv @00275c68 */
void uvria_CFESTeamSelect_Render(uvria_CFESTeamSelect *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
}
/* _ZN14CFESTeamSelectD0Ev @00275c90 */
void uvria_CFESTeamSelect_destroi_e_apaga(uvria_CFESTeamSelect *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN14CFESTeamSelect12IsFullscreenEv @00275ca0 */
bool uvria_CFESTeamSelect_IsFullscreen(const uvria_CFESTeamSelect *este)
{
    (void)este; return true;
}
typedef struct {
    uint16_t sequencia,temporizador; uint8_t ativo,pronto,confirmado,reservado;
} uvria_Cabecalho_escolha;
typedef struct {
    uvria_Cabecalho_escolha cabecalho; int32_t times[2];
    uint16_t total[2],ataque[2],meio[2],defesa[2];
} uvria_Pacote_escolha;
UVRIA_LAYOUT32(uvria_Pacote_escolha,times,8);
UVRIA_LAYOUT32(uvria_Pacote_escolha,total,0x10);
UVRIA_TAMANHO32(uvria_Pacote_escolha,0x20);
UVRIA_JOGO(g_cTeamSelectLink) extern uvria_Pacote_escolha uvria_g_cTeamSelectLink[2];
UVRIA_JOGO(_ZN14CFESTeamSelect14m_bAllSameSideE) extern bool uvria_CFESTeamSelect_mesmo_lado;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(MP_cMyProfile) extern uint8_t uvria_MP_cMyProfile[1];
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int32_t uvria_CGameSetup_GetPlayerSide(int32_t jogador);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_CFEComponent *grade);
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(void *perfil,int32_t id);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(void *perfil);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket15SetReadyForwardEib) extern void uvria_CXSyncPacket_SetReadyForward(uvria_Cabecalho_escolha *pacote,int32_t jogador,bool pronto);
UVRIA_JOGO(_ZN13CXNetworkGame21GameSetWaitingMessageEb) extern void uvria_CXNetworkGame_GameSetWaitingMessage(bool ativo);
/* _ZN14CFESTeamSelect13AcceptProcessEiPv @002748d4
*/
bool uvria_CFESTeamSelect_AcceptProcess(int32_t escolha,void *dados)
{
    (void)escolha; (void)dados;
    if (uvria_XNET_bAreLinked) (void)uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
    int32_t id=uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESTeamSelect_grades[0]);
    uvria_CMyProfile_SetFavTeamID(uvria_MP_cMyProfile,id<0 ? 0 : id); uvria_CMyProfile_Save(uvria_MP_cMyProfile);
    int32_t jogador=uvria_XNET_iLinkNumber;
    if (!uvria_CFESTeamSelect_mesmo_lado || jogador==0) {
        uvria_CXSyncPacket_SetReadyForward(&uvria_g_cTeamSelectLink[jogador].cabecalho,jogador,true);
        uvria_CXNetworkGame_GameSetWaitingMessage(true);
    }
    return false;
}
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t qual);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN11CFEScroller12ResetOffsetsEv) extern void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEib) extern void uvria_CFEScreen_Scroller_Enable_uma(uvria_CFEScreen *este,int32_t qual,bool ativo);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 passo,float atrito);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este,int32_t qual,float y);
UVRIA_JOGO(_ZN17CFETeamSelectGrid19GetSelectedPositionEv) extern uvria_TRect uvria_CFETeamSelectGrid_GetSelectedPosition(uvria_CFEComponent *grade);
/* _ZN14CFESTeamSelect13SetupScrollerEi @00275218
*/
void uvria_CFESTeamSelect_SetupScroller(uvria_CFESTeamSelect *este,int32_t lado)
{
    uvria_CFEScreen *tela=&este->tela.tela;
    if (!uvria_CFEScreen_Scroller_Get(tela,0)) uvria_CFEScreen_Scroller_Init(tela,2);
    uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,0,0);
    if (lado==1) painel=uvria_CFEPanelScreen_GetPanel(&este->tela,2,0);
    uvria_CFEComponent *area=&painel->peca,*grade=uvria_CFESTeamSelect_grades[lado];
    uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela,lado));
    float altura_grade=uvria_CFEComponent_GetDrawH(grade),altura_painel=uvria_CFEComponent_GetDrawH(area);
    if (!(altura_grade>altura_painel+1.0f)) uvria_CFEScreen_Scroller_Enable_uma(tela,lado,false);
    else {
        uvria_CFEComponent_Scroller_Process_Component(grade);
        float x=uvria_CFEComponent_GetDrawX(area),y=uvria_CFEComponent_GetDrawY(grade);
        float largura=uvria_CFEComponent_GetDrawW(area),altura=uvria_CFEComponent_GetDrawH(grade);
        uvria_CFEScreen_Scroller_SetScrollableArea(tela,lado,x,y,largura,altura-50.0f);
        x=uvria_CFEComponent_GetDrawX(area); y=uvria_CFEComponent_GetDrawY(area);
        largura=uvria_CFEComponent_GetDrawW(area); altura=uvria_CFEComponent_GetDrawH(area);
        uvria_CFEScreen_Scroller_SetTouchableArea(tela,lado,x,y+50.0f,largura,altura-50.0f);
        uvria_CFEComponent_SetScroller(grade,uvria_CFEScreen_Scroller_Get(tela,lado),tela);
        uvria_CXGSVector32x2 viewport={uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight};
        uvria_CFEScreen_Scroller_SetStyle(tela,lado,1,0,viewport,3.0f);
        uvria_CFEScreen_Scroller_SetOffset(tela,lado,0.0f); uvria_CFEScreen_Scroller_Enable_uma(tela,lado,true);
        uvria_TRect posicao=uvria_CFETeamSelectGrid_GetSelectedPosition(grade);
        y=uvria_CFEComponent_GetDrawY(area); altura=uvria_CFEComponent_GetDrawH(area);
        float excesso=(posicao.y+posicao.altura+20.0f)-(y+altura);
        if (excesso>0.0f) uvria_CFEScreen_Scroller_SetOffset(tela,lado,-excesso);
    }
    uvria_CFEComponent_Scroller_Process_Component(grade);
}
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t id);
/* _ZN14CFESTeamSelect11LinkProcessEv @0027553c
*/
void uvria_CFESTeamSelect_LinkProcess(uvria_CFESTeamSelect *este)
{
    (void)este; (void)uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
    for (int32_t lado=0;lado<2;++lado) {
        int32_t id=uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESTeamSelect_grades[lado]);
        uvria_g_cTeamSelectLink[uvria_XNET_iLinkNumber].times[lado]=id;
    }
    for (int32_t lado=0;lado<2;++lado) {
        uvria_CTeam *time=uvria_CDataBase_GetTeamByID(uvria_g_cTeamSelectLink[uvria_XNET_iLinkNumber].times[lado]);
        uvria_Pacote_escolha *pacote=&uvria_g_cTeamSelectLink[uvria_XNET_iLinkNumber];
        uint16_t ataque=(uint16_t)time->ataque,meio=(uint16_t)time->meio,defesa=(uint16_t)time->defesa;
        pacote->total[lado]=(uint16_t)(ataque+meio+defesa);
        pacote->ataque[lado]=ataque; pacote->meio[lado]=meio; pacote->defesa[lado]=defesa;
    }
}
