/* Rolagem da escolha de equipe. */
#include "uvria_CFEPanelScreen.h"
typedef struct uvria_SeletorEquipe_2 uvria_SeletorEquipe_2;
typedef struct {
    void (*destroi)(uvria_SeletorEquipe_2 *);
    void (*destroi_e_apaga)(uvria_SeletorEquipe_2 *);
    bool (*Process)(uvria_SeletorEquipe_2 *);
} uvria_SeletorEquipeVt_2;
struct uvria_SeletorEquipe_2 {const uvria_SeletorEquipeVt_2 *vt;};
UVRIA_JOGO(_ZN20CFESSingleTeamSelect15m_pTeamSelectorE) extern uvria_SeletorEquipe_2 *uvria_CFESSingleTeamSelect_m_pTeamSelector;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t quantos);
UVRIA_JOGO(_ZN11CFEScroller12ResetOffsetsEv) extern void uvria_CFEScroller_ResetOffsets(uvria_CFEScroller *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t indice,float x,float y,float w,float h);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t indice,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 tamanho,float atrito);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen18Scroller_SetOffsetEif) extern void uvria_CFEScreen_Scroller_SetOffset(uvria_CFEScreen *este,int32_t qual,float y);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEib) extern void uvria_CFEScreen_Scroller_Enable_uma(uvria_CFEScreen *este,int32_t indice,bool habilita);

/* _ZN20CFESSingleTeamSelect13SetupScrollerEv @0027394c
*/
void uvria_CFESSingleTeamSelect_SetupScroller(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen *tela=&este->tela;
    if(!uvria_CFEScreen_Scroller_Get(tela,0)) uvria_CFEScreen_Scroller_Init(tela,1);
    uvria_CFEComponent *painel=(uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este,1,0);
    uvria_CFEComponent *seletor=(uvria_CFEComponent *)uvria_CFESSingleTeamSelect_m_pTeamSelector;
    uvria_CFEScroller_ResetOffsets(uvria_CFEScreen_Scroller_Get(tela,0));
    float altura=uvria_CFEComponent_GetDrawH(seletor);
    float area=uvria_CFEComponent_GetDrawH(painel);
    bool rola=area+1.0f<altura;
    if(rola) {
        uvria_CFEComponent_Scroller_Process_Component(seletor);
        float x=uvria_CFEComponent_GetDrawX(painel);
        float y=uvria_CFEComponent_GetDrawY(seletor);
        float w=uvria_CFEComponent_GetDrawW(painel);
        float h=uvria_CFEComponent_GetDrawH(seletor);
        uvria_CFEScreen_Scroller_SetScrollableArea(tela,0,x,y,w,h-50.0f);
        x=uvria_CFEComponent_GetDrawX(painel);
        y=uvria_CFEComponent_GetDrawY(painel);
        w=uvria_CFEComponent_GetDrawW(painel);
        h=uvria_CFEComponent_GetDrawH(painel);
        uvria_CFEScreen_Scroller_SetTouchableArea(tela,0,x,y+50.0f,w,h-50.0f);
        uvria_CFEComponent_SetScroller(seletor,uvria_CFEScreen_Scroller_Get(tela,0),tela);
        uvria_CFEScreen_Scroller_SetStyle(tela,0,1,0,(uvria_CXGSVector32x2){uvria_CContext_s_fViewportWidth,uvria_CContext_s_fViewportHeight},3.0f);
        uvria_CFEScreen_Scroller_SetOffset(tela,0,0.0f);
    }
    uvria_CFEScreen_Scroller_Enable_uma(tela,0,rola);
    uvria_CFEComponent_Scroller_Process_Component(seletor);
}

UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid11GetLeagueIDEv) extern int32_t uvria_CFETeamSelectGrid_GetLeagueID(uvria_SeletorEquipe_2 *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9GetTeamIDEv) extern int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_SeletorEquipe_2 *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *titulo);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t id,bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect13AcceptProcessEv) extern void uvria_CFESSingleTeamSelect_AcceptProcess(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN20CFESSingleTeamSelect11ms_eTSFlagsE) extern int32_t uvria_CFESSingleTeamSelect_ms_eTSFlags;
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN20CFESSingleTeamSelect26DontAcceptJobOfferCallbackEiPv) extern bool uvria_CFESSingleTeamSelect_DontAcceptJobOfferCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);

/* _ZN20CFESSingleTeamSelect7ProcessEv @00273c18
*/
void uvria_CFESSingleTeamSelect_Process(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_Process(este);
    uvria_SeletorEquipe_2 *g=uvria_CFESSingleTeamSelect_m_pTeamSelector;
    if(g->vt->Process(g)) {
        uvria_CFESSingleTeamSelect_SetupScroller(este);
        int32_t liga=uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
        uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(este,1,0);
        uvria_CFEPanel_SetTitle(p,uvria_FTSstring(liga<0?0x66f:0x1e8));
    }
    int32_t time=uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    uvria_CFEHelpTextManager_SetActive(este->tela.ajuda,0,time>=0);
    int32_t acao=uvria_CFEHelpTextManager_Process(este->tela.ajuda);
    if(acao==0) uvria_CFESSingleTeamSelect_AcceptProcess();
    else if(acao==1) {
        if(uvria_FE_eMode!=12 && uvria_FE_eMode!=3) uvria_FE_FlowBack();
        else if(uvria_CFESSingleTeamSelect_ms_eTSFlags!=64) uvria_FE_BackToScreen(true,false,true);
        else {
            const uvria_letra *titulo=uvria_FTSstring(0x93b);
            const uvria_letra *mensagem=uvria_FTSstring(0x96a);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSingleTeamSelect_DontAcceptJobOfferCallback,NULL,1,titulo,mensagem,0,NULL,0,128,false);
        }
    } else if(acao==6) {
        const uvria_letra *titulo=uvria_FTSstring(0x344);
        const uvria_letra *mensagem=uvria_FTSstring(0x4e8);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }
}

#include "uvria_CMyProfile.h"
typedef struct {int32_t torneio,temporada,tipo;const char *arte;int32_t arvore;} uvria_SingleTournamentInfo_2;
UVRIA_TAMANHO32(uvria_SingleTournamentInfo_2,0x14);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(uvria_CMyProfile *este,int32_t time);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid8GetFlagsEv) extern uint32_t uvria_CFETeamSelectGrid_GetFlags(uvria_SeletorEquipe_2 *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid14GetLeagueIndexEv) extern int32_t uvria_CFETeamSelectGrid_GetLeagueIndex(uvria_SeletorEquipe_2 *este);
UVRIA_JOGO(MC_tSingleTournamentInfo) extern uvria_SingleTournamentInfo_2 uvria_MC_tSingleTournamentInfo[33];
UVRIA_JOGO(sTournamentFlurryNames) extern const uvria_letra *uvria_sTournamentFlurryNames[64];
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento,bool cronometra,const uvria_letra *valor,const uvria_letra *nome);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN7CSeason34SetSingleTournamentLeagueTreeIndexEi) extern void uvria_CSeason_SetSingleTournamentLeagueTreeIndex(int32_t indice);
UVRIA_JOGO(_ZN7CSeason13ReadStartYearE9ESeasonID) extern void uvria_CSeason_ReadStartYear(int32_t temporada);
UVRIA_JOGO(_ZN7CSeason12SetStartYearEi) extern void uvria_CSeason_SetStartYear(int32_t ano);
UVRIA_JOGO(_ZN7CSeason12GetStartYearEv) extern int32_t uvria_CSeason_GetStartYear(void);
UVRIA_JOGO(_ZN7CSeason9NewSeasonEib9ESeasonIDiiibb) extern void uvria_CSeason_NewSeason(int32_t semente,bool gerente,int32_t temporada,int32_t indice,int32_t time,int32_t tipo,bool a,bool b);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t indice);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern uint8_t uvria_CTournament_GetNumStartingTeams(void *torneio);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament16SetStartingTeamsEPthibP19TTournamentTeamStathb) extern void uvria_CTournament_SetStartingTeams(void *torneio,uint16_t *times,uint8_t total,int32_t time,bool flag,void *estatisticas,uint8_t n,bool b);

/* _ZN20CFESSingleTeamSelect21SetupSingleTournamentEv @00274454
*/
void uvria_CFESSingleTeamSelect_SetupSingleTournament(void)
{
    int32_t time=uvria_CFETeamSelectGrid_GetTeamID(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    uvria_CMyProfile_SetFavTeamID(&uvria_MP_cMyProfile,time);
    (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    uint32_t flags=uvria_CFETeamSelectGrid_GetFlags(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    int32_t torneio,temporada,tipo;
    if(!(flags&0x200u)) {
        int32_t liga=uvria_CFETeamSelectGrid_GetLeagueIndex(uvria_CFESSingleTeamSelect_m_pTeamSelector);
        torneio=uvria_MC_tSingleTournamentInfo[liga].torneio;
        temporada=uvria_MC_tSingleTournamentInfo[liga].temporada;
        tipo=uvria_MC_tSingleTournamentInfo[liga].tipo;
    } else {torneio=47;temporada=9;tipo=4;}
    uvria_letra texto[128];
    uvria_xstrcpy(texto,uvria_sTournamentFlurryNames[torneio]);
    uvria_FootballAnalytics_LogEvent_valor(0x45,false,texto,uvria_aEvents[69]);
    int32_t semente=uvria_XSYS_Random(100);
    int32_t liga=uvria_CFETeamSelectGrid_GetLeagueIndex(uvria_CFESSingleTeamSelect_m_pTeamSelector);
    uvria_CSeason_SetSingleTournamentLeagueTreeIndex(uvria_MC_tSingleTournamentInfo[liga].arvore);
    uvria_CSeason_ReadStartYear(temporada);
    int32_t indice=0;
    uint32_t desloc=(uint32_t)torneio-37u;
    if(torneio==63) {uvria_CSeason_SetStartYear(2014);(void)uvria_CSeason_GetStartYear();}
    else if(torneio==47) {
        static const int32_t grupo[4]={1,0,3,2};
        uvria_CSeason_SetStartYear(2017);
        int32_t ano=uvria_CSeason_GetStartYear();
        int32_t r=ano%4;
        if((uint32_t)r<4u) indice=grupo[r];
    } else {
        if(torneio==37) uvria_CSeason_SetStartYear(2015);
        else if(desloc<=10u && ((0x2a8u>>desloc)&1u)) uvria_CSeason_SetStartYear(2014);
        int32_t ano=uvria_CSeason_GetStartYear();
        if(desloc<=9u && ((0x2a9u>>desloc)&1u) && (uint32_t)(ano%4)<4u) indice=3-ano%4;
    }
    uvria_CSeason_NewSeason(semente,false,temporada,indice,time,tipo,false,true);
    if(uvria_FE_eMode==4) {
        void *t=uvria_CSeason_GetSpecificTournament(1);
        uint8_t total=uvria_CTournament_GetNumStartingTeams(t);
        uint16_t times[32]={0xcd,0xd6,0xdb,0xd7,0xc9,200,0xed,0xea,0xe7,0xd1,0xdd,0xec,0xcc,0xde,0x155,0xca,0xcb,0xdf,0xd2,0xef,0xd9,0x186,0xe6,0xda,199,0xcf,0xd3,0xf2,0xd4,0xfa,0x100,0xe3};
        int32_t usuario=uvria_CSeason_GetUserTeamID();
        uvria_CTournament_SetStartingTeams(t,times,total,usuario,true,NULL,total,true);
    }
}
