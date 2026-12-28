/* Inicialização da tela de carregamento e seleção visual dos uniformes. */
#include "uvria_CMatchSetup.h"
#include "uvria_CFEPanel.h"
#include "uvria_CFETitle.h"
#include "uvria_CFEHelpTextManager.h"
#include "uvria_CFETeamInfo.h"
#include "uvria_CFEKitSelector.h"
#include "uvria_CXGSTexture.h"
typedef struct{
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8aab-0x4a30 + UVRIA_PONTEIROS(52)], lado;
} uvria_JogoCarregamento;
UVRIA_LAYOUT32(uvria_JogoCarregamento,lado,0x8aab);
UVRIA_TAMANHO32(uvria_CFEKitSelector,0x108);
UVRIA_JOGO(tGame) extern uvria_JogoCarregamento uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN14CLoadingScreen10ms_bInitedE) extern bool uvria_CLoadingScreen_ms_bInited;
UVRIA_JOGO(_ZN14CLoadingScreen11ms_bStartedE) extern bool uvria_CLoadingScreen_ms_bStarted;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bNumberTeamsE) extern int32_t uvria_CLoadingScreen_ms_bNumberTeams;
UVRIA_JOGO(_ZN14CLoadingScreen16m_bSimulatePanelE) extern bool uvria_CLoadingScreen_m_bSimulatePanel;
UVRIA_JOGO(_ZN14CLoadingScreen18m_bStarPlayerPanelE) extern bool uvria_CLoadingScreen_m_bStarPlayerPanel;
UVRIA_JOGO(_ZN14CLoadingScreen18ms_cLoadingMessageE) extern char uvria_CLoadingScreen_ms_cLoadingMessage[128];
UVRIA_JOGO(_ZN14CLoadingScreen19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CLoadingScreen_ms_pHelpTextManager;
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pTitleE) extern uvria_CFETitle *uvria_CLoadingScreen_ms_pTitle;
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pPanelE) extern uvria_CFEPanel *uvria_CLoadingScreen_ms_pPanel[7];
UVRIA_JOGO(_ZN14CLoadingScreen12ms_pTeamInfoE) extern uvria_CFETeamInfo *uvria_CLoadingScreen_ms_pTeamInfo[2];
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pKitSelectorE) extern uvria_CFEKitSelector *uvria_CLoadingScreen_ms_pKitSelector;
UVRIA_JOGO(_ZN14CLoadingScreen13ms_pKitRenderE) extern uvria_CXGSTexture *uvria_CLoadingScreen_ms_pKitRender[2];
UVRIA_JOGO(_ZN14CLoadingScreen13ms_fTotalTimeE) extern float uvria_CLoadingScreen_ms_fTotalTime;
UVRIA_JOGO(_ZN14CLoadingScreen10ms_iTeamIDE) extern int32_t uvria_CLoadingScreen_ms_iTeamID;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_fLoadPercentE) extern float uvria_CLoadingScreen_ms_fLoadPercent;
UVRIA_JOGO(_ZN14CLoadingScreen14ms_iHintAndTipE) extern int32_t uvria_CLoadingScreen_ms_iHintAndTip;
UVRIA_JOGO(s_tRectKit) extern uvria_TRect uvria_s_tRectKit[2];
UVRIA_JOGO(g_iNumHintsAndTips_ManagerMode) extern int32_t uvria_g_iNumHintsAndTips_ManagerMode;
UVRIA_JOGO(g_iNumHintsAndTips_General) extern int32_t uvria_g_iNumHintsAndTips_General;
UVRIA_JOGO(iHintsAndTipsText_ManagerMode) extern int32_t uvria_iHintsAndTipsText_ManagerMode[26];
UVRIA_JOGO(iHintsAndTipsText_General) extern int32_t uvria_iHintsAndTipsText_General[21];
UVRIA_JOGO(_ZN14CLoadingScreen8ShutdownEb) extern void uvria_CLoadingScreen_Shutdown(bool);
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN14CLoadingScreen11SetupPanelsEv) extern void uvria_CLoadingScreen_SetupPanels(void);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_ZN18CFEHelpTextManagerD2Ev) extern uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_destroi(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN18CFEHelpTextManagerC2Ev) extern uvria_CFEHelpTextManager *uvria_CFEHelpTextManager_cria(uvria_CFEHelpTextManager *);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *,int32_t,const uvria_letra *,int32_t);
UVRIA_JOGO(_ZN8CFETitleC2Ev) extern uvria_CFETitle *uvria_CFETitle_cria(uvria_CFETitle *);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CLoadingScreen11SetupTablesEv) extern void uvria_CLoadingScreen_SetupTables(void);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *,float,float,float,float);
UVRIA_JOGO(_ZN11CFETeamInfoC1Ev) extern uvria_CFETeamInfo *uvria_CFETeamInfo_cria(uvria_CFETeamInfo *);
UVRIA_JOGO(_ZN11CFETeamInfo4InitEi5TRectbbb) extern void uvria_CFETeamInfo_Init(uvria_CFETeamInfo *,int32_t,uvria_TRect,bool,bool,bool);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
UVRIA_JOGO(_ZN11CFETeamInfo15SetStatsBarsPosEffff) extern void uvria_CFETeamInfo_SetStatsBarsPos(uvria_CFETeamInfo *,float,float,float,float);
UVRIA_JOGO(_ZN14CFEKitSelectorC2Efb) extern uvria_CFEKitSelector *uvria_CFEKitSelector_cria(uvria_CFEKitSelector *,float,bool);
UVRIA_JOGO(_ZN10CGameSetup8GetTeamsERiS0_) extern void uvria_CGameSetup_GetTeams(int32_t *,int32_t *);
UVRIA_JOGO(_ZN14CFEKitSelector8SetTeamsEii) extern void uvria_CFEKitSelector_SetTeams(uvria_CFEKitSelector *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CFEKitSelector7SetKitsEii) extern void uvria_CFEKitSelector_SetKits(uvria_CFEKitSelector *,int32_t,int32_t);
UVRIA_JOGO(_ZN14CLoadingScreen5StartEv) extern void uvria_CLoadingScreen_Start(void);
UVRIA_JOGO(_ZN11CMatchSetup13GetUserTeamIDEi) extern int32_t uvria_CMatchSetup_GetUserTeamID(int32_t);
UVRIA_JOGO(_ZN11CMatchSetup17GetOpponentTeamIDEi) extern int32_t uvria_CMatchSetup_GetOpponentTeamID(int32_t);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t);
UVRIA_JOGO(_ZN14CLoadingScreen12SetMatchInfoEv) extern void uvria_CLoadingScreen_SetMatchInfo(void);
static void prepara_paineis(void)
{
    int32_t n=uvria_CLoadingScreen_ms_bNumberTeams;
    if(n!=1&&n!=2)return;
    for(int32_t i=0;i<n;++i){
        uvria_CFEComponent *p=(uvria_CFEComponent *)uvria_CLoadingScreen_ms_pPanel[i?3:1];
        float x=uvria_CFEComponent_GetDrawX(p),y=uvria_CFEComponent_GetDrawY(p);
        float w=uvria_CFEComponent_GetDrawW(p),h=uvria_CFEComponent_GetDrawH(p);
        uvria_XMATH_SetupRect(&uvria_s_tRectKit[i],x,y,w,h);
    }
}
static void cria_time(int32_t i)
{
    uvria_CFETeamInfo *a=uvria_CLoadingScreen_ms_pTeamInfo[i];
    if(a)a->peca.vt->destroi_e_apaga(&a->peca);
    a=uvria_CFETeamInfo_cria(uvria_novo(sizeof *a,0,0));
    uvria_CLoadingScreen_ms_pTeamInfo[i]=a;
    uvria_CFETeamInfo_Init(a,uvria_tGame.times[uvria_tGame.lado^i].id,uvria_s_tRectKit[i],i==0,true,false);
    int32_t n=uvria_CLoadingScreen_ms_bNumberTeams;
    uvria_CFEPanel_AddComponent(uvria_CLoadingScreen_ms_pPanel[i?3:1],&a->peca,0.0f,5.0f,0,false,false);
    uvria_TRect r=uvria_s_tRectKit[i];
    if(i==0&&n==1)uvria_CFETeamInfo_SetStatsBarsPos(a,8.0f,(r.altura-35.0f)+5.0f,r.largura-40.0f,r.altura-10.0f);
    else uvria_CFETeamInfo_SetStatsBarsPos(a,i?32.0f:43.0f,27.0f,(r.largura-35.0f)-40.0f,r.altura-10.0f);
}
static void uniformes(void)
{
    uvria_CFEKitSelector *s=uvria_CLoadingScreen_ms_pKitSelector;
    if(s)s->peca.vt->destroi_e_apaga(&s->peca);
    uvria_CLoadingScreen_ms_pKitRender[0]=NULL;uvria_CLoadingScreen_ms_pKitRender[1]=NULL;
    s=uvria_CFEKitSelector_cria(uvria_novo(sizeof *s,0,0),uvria_s_tRectKit[0].y,true);
    uvria_CLoadingScreen_ms_pKitSelector=s;
    int32_t a,b;uvria_CGameSetup_GetTeams(&a,&b);
    uvria_CFEKitSelector_SetTeams(s,a,b);
    uvria_CFEKitSelector_SetKits(s,uvria_CMatchSetup_ms_tInfo.uniformes[0],uvria_CMatchSetup_ms_tInfo.uniformes[1]);
    (void)uvria_CFEComponent_GetDrawY(&uvria_CLoadingScreen_ms_pTeamInfo[0]->peca);
    s->paineis[0]=(uvria_CFEComponent *)uvria_CLoadingScreen_ms_pPanel[1];
    s->paineis[1]=(uvria_CFEComponent *)uvria_CLoadingScreen_ms_pPanel[3];
}
static void ajuda_e_titulo(void)
{
    if(uvria_CLoadingScreen_ms_pHelpTextManager)
        uvria_apaga(uvria_CFEHelpTextManager_destroi(uvria_CLoadingScreen_ms_pHelpTextManager));
    uvria_CLoadingScreen_ms_pHelpTextManager=uvria_CFEHelpTextManager_cria(uvria_novo(sizeof(uvria_CFEHelpTextManager),0,0));
    uvria_CFEHelpTextManager_NewHelpText(uvria_CLoadingScreen_ms_pHelpTextManager,0,NULL,-1);
    uvria_CFEHelpTextManager_NewHelpText(uvria_CLoadingScreen_ms_pHelpTextManager,1,NULL,-1);
    uvria_CLoadingScreen_ms_pTitle=uvria_CFETitle_cria(uvria_novo(sizeof(uvria_CFETitle),0,0));
    uvria_CFETitle_Setup_id(uvria_CLoadingScreen_ms_pTitle,uvria_MR_bReplayViewer?0x335:0x2a3,0);
}
/* _ZN14CLoadingScreen4InitEf @001a2fd8
*/
void uvria_CLoadingScreen_Init(float tempo)
{
    if(uvria_CLoadingScreen_ms_bInited)uvria_CLoadingScreen_Shutdown(true);
    uvria_CLoadingScreen_ms_bNumberTeams=uvria_FE_eMode==7?1:2;
    bool torneio=uvria_CMatchSetup_IsAnyTournMode();
    uvria_CLoadingScreen_m_bSimulatePanel=!uvria_CMatchSetup_ms_tInfo.retomada&&torneio&&!uvria_MR_bReplayViewer;
    torneio=uvria_CMatchSetup_IsAnyTournMode();
    uvria_CLoadingScreen_m_bStarPlayerPanel=!uvria_CMatchSetup_ms_tInfo.retomada&&torneio&&!uvria_MR_bReplayViewer;
    uvria_CLoadingScreen_SetupPanels();
    uvria_CLoadingScreen_ms_bInited=true;uvria_CLoadingScreen_ms_bStarted=false;
    (void)uvria_strlcpy(uvria_CLoadingScreen_ms_cLoadingMessage,"",128);
    uvria_CLoadingScreen_ms_cLoadingMessage[127]='\0';
    ajuda_e_titulo();
    uvria_CLoadingScreen_SetupTables();
    prepara_paineis();
    if(uvria_CLoadingScreen_ms_bNumberTeams>0){
        cria_time(0);
        if(uvria_CLoadingScreen_ms_bNumberTeams==2)cria_time(1);
    }
    if(uvria_CLoadingScreen_ms_bNumberTeams==2&&!uvria_CMatchSetup_ms_tInfo.retomada&&!uvria_MR_bReplayViewer)uniformes();
    else uvria_CLoadingScreen_Start();
    uvria_CLoadingScreen_ms_fTotalTime=tempo;
    if(uvria_CLoadingScreen_ms_bNumberTeams<2)uvria_CLoadingScreen_ms_iTeamID=uvria_CMatchSetup_GetUserTeamID(0);
    else if(!uvria_MR_bReplayViewer)uvria_CLoadingScreen_ms_iTeamID=uvria_CMatchSetup_GetOpponentTeamID(uvria_XNET_iLinkNumber);
    else uvria_CLoadingScreen_ms_iTeamID=uvria_CMatchSetup_ms_tInfo.times[0];
    uvria_CLoadingScreen_ms_fLoadPercent=0.0f;
    if((uvria_FE_eMode==3||uvria_FE_eMode==12)&&uvria_XSYS_Random(2)!=0)
        uvria_CLoadingScreen_ms_iHintAndTip=uvria_iHintsAndTipsText_ManagerMode[uvria_XSYS_Random(uvria_g_iNumHintsAndTips_ManagerMode)];
    else uvria_CLoadingScreen_ms_iHintAndTip=uvria_iHintsAndTipsText_General[uvria_XSYS_Random(uvria_g_iNumHintsAndTips_General)];
    if(uvria_CLoadingScreen_ms_bNumberTeams!=1)uvria_CLoadingScreen_SetMatchInfo();
}
