/* Fechamento do menu principal. */
#include "uvria_CFEPanelScreen.h"
typedef struct { uvria_CFEComponent *itens[5]; } uvria_PaineisMenuPrincipal_2;
typedef struct { uvria_CFEPanelScreen tela; int32_t estado;float centro_y,centro_x,tempo; uvria_PaineisMenuPrincipal_2 *paineis; uvria_CFEComponent *menu;uint8_t desconhecido_104[4];int32_t video; } uvria_MenuPrincipal_2;
UVRIA_LAYOUT32(uvria_MenuPrincipal_2,paineis,0xfc);
UVRIA_LAYOUT32(uvria_MenuPrincipal_2,menu,0x100);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
static void libera_peca(uvria_CFEComponent **p)
{
    if(*p) { (*p)->vt->destroi_e_apaga(*p); *p=NULL; }
}
/* _ZN12CFESMainMenu4ExitEv @0022c9b4 */
void uvria_CFESMainMenu_Exit(uvria_MenuPrincipal_2 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    libera_peca(&este->menu);
    if(!este->paineis) return;
    for(int32_t i=0;i<5;++i) libera_peca(&este->paineis->itens[i]);
    if(este->paineis) uvria_apaga_vetor(este->paineis);
    este->paineis=NULL;
}

typedef struct { uint32_t id; int32_t saldo,pontos; } uvria_LinhaEstatisticaMenu_2;
typedef struct { uvria_letra titulo[256]; int32_t time,total; uvria_LinhaEstatisticaMenu_2 linhas[48]; int32_t estilo; } uvria_StatMenu_2;
typedef struct { uint16_t id; uint8_t outros[4]; uint16_t gols_pro,gols_contra; uint8_t fim[6]; } uvria_LinhaLigaMenu_2;
UVRIA_LAYOUT_FIXO(uvria_StatMenu_2,estilo,0x448);
UVRIA_LAYOUT_FIXO(uvria_LinhaLigaMenu_2,gols_pro,6);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(void *);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(void *,int32_t);
UVRIA_JOGO(_ZN11CTournament12GetTeamGroupEi) extern int32_t uvria_CTournament_GetTeamGroup(void *,int32_t);
UVRIA_JOGO(_ZN12CLeagueTable19GetNumTeamsPerGroupEi) extern uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(uvria_CLeagueTable *,int32_t);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern uvria_LinhaLigaMenu_2 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_CLeagueTable *,int32_t);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int32_t uvria_TLeagueTableEntry_GetNumPoints(uvria_LinhaLigaMenu_2 *);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
/* _ZN12CFESMainMenu25GetManagerModeLeagueTableER5CStati @0022d60c */
bool uvria_CFESMainMenu_GetManagerModeLeagueTable(uvria_StatMenu_2 *stat,int32_t estilo)
{
    if(!uvria_CSeason_GetSpecificTournament(0)) return false;
    void *torneio=uvria_CSeason_GetSpecificTournament(0);
    uvria_CLeagueTable *liga=uvria_CTournament_GetLeagueTable(torneio);
    uvria_CTournament_GetTeamLeaguePos(torneio,uvria_CSeason_GetUserTeamID());
    int32_t grupo=uvria_CTournament_GetTeamGroup(torneio,uvria_CSeason_GetUserTeamID());
    stat->time=uvria_CSeason_GetUserTeamID();
    stat->total=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,grupo);
    int32_t inicio=0;
    for(int32_t i=0;i<grupo;++i) inicio=uvria_CLeagueTable_GetNumTeamsPerGroup(liga,i);
    for(int32_t i=0;i<stat->total;++i) {
        uvria_LinhaLigaMenu_2 *linha=uvria_CLeagueTable_GetLeagueTableEntryByIndex(liga,inicio+i);
        stat->linhas[i].id=linha->id;
        stat->linhas[i].saldo=(int32_t)linha->gols_pro-(int32_t)linha->gols_contra;
        stat->linhas[i].pontos=uvria_TLeagueTableEntry_GetNumPoints(linha);
    }
    uvria_xsprintf_c(stat->titulo,"%s",uvria_FTSstring(0x8e3));
    stat->estilo=estilo;
    return true;
}

#include "uvria_CMatchSetup.h"
typedef struct {uint8_t desconhecido_0[20];int32_t modo;uint8_t desconhecido_18[0x8ba8-24 + UVRIA_PONTEIROS(6)];uint8_t boas_vindas;} uvria_MainMenuPerfil_2;
typedef struct {uint8_t desconhecido[0x84 + UVRIA_PONTEIROS(16)];int32_t direcao;} uvria_MainMenuContexto_2;
UVRIA_JOGO(MP_cMyProfile) extern uvria_MainMenuPerfil_2 uvria_MP_cMyProfile;
UVRIA_JOGO(FE_bPlayedGame) extern bool uvria_FE_bPlayedGame;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_MainMenuContexto_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN12CFESMainMenu12ReinitPanelsEv) extern void uvria_CFESMainMenu_ReinitPanels(uvria_MenuPrincipal_2 *);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *,int32_t,const uvria_letra *);
UVRIA_JOGO(_ZN12CFESMainMenu19ms_bShownVIPMessageE) extern bool uvria_CFESMainMenu_ms_bShownVIPMessage;
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_MainMenuPerfil_2 *,int32_t);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
UVRIA_JOGO(_Z19XNET_ResetInternalsv) extern void uvria_XNET_ResetInternals(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *,int32_t,int32_t,float);
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(uvria_MainMenuPerfil_2 *,int32_t);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN8CFEPanel6SetVipEv) extern void uvria_CFEPanel_SetVip(uvria_CFEPanel *);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN12CFESMainMenu8InitMenuEv) extern void uvria_CFESMainMenu_InitMenu(uvria_MenuPrincipal_2 *);
UVRIA_JOGO(FE_bInitMainMenuStats) extern bool uvria_FE_bInitMainMenuStats;
UVRIA_JOGO(_ZN12CFESMainMenu9InitStatsEv) extern void uvria_CFESMainMenu_InitStats(uvria_MenuPrincipal_2 *);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_MainMenuPerfil_2 *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_MainMenuPerfil_2 *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_MainMenuPerfil_2 *);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t);

UVRIA_JOGO(iGameModeSelectTextIDs) extern const int32_t uvria_iGameModeSelectTextIDs[4];
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *,unsigned,const uvria_letra *,...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_ZN8CCredits34ms_bDisplayingWelcomeCreditsMsgBoxE) extern bool uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox;
UVRIA_JOGO(_ZN12CFESMainMenu12FTSWelcomeCBEiPv) extern bool uvria_CFESMainMenu_FTSWelcomeCB(int32_t,void *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t,int32_t);
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t,int32_t);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int32_t uvria_XSYS_RandomNoSync(int32_t);
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool,int32_t);
UVRIA_JOGO(_ZN8CContext30AttemptToDisplayInterstitialAdEv) extern void uvria_CContext_AttemptToDisplayInterstitialAd(void);
/* _ZN12CFESMainMenu4InitEPvS0_ @0022b5d0 */
void uvria_CFESMainMenu_Init(uvria_MenuPrincipal_2 *este,void *a,void *b)
{
    (void)a;(void)b;
    int32_t modo=uvria_MP_cMyProfile.modo;bool jogou=uvria_FE_bPlayedGame;
    uvria_FE_eMode=0;uvria_CSeason_SetActive(false);
    if(uvria_CContext_ms_pThis->direcao==2) {
        uvria_CFESMainMenu_ReinitPanels(este);
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda,6,NULL);
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda,7,NULL);
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda,8,NULL);
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda,21,NULL);
        return;
    }
    uvria_XNET_ResetInternals();
    uvria_CFEPanelScreen_AddPanel(&este->tela,3,2,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,12,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,4,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);
    if(!uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile,4)) uvria_CFEPanel_SetVip(uvria_CFEPanelScreen_GetPanel(&este->tela,2,1));
    este->estado=0;este->centro_y=uvria_CContext_s_fViewportHeight*0.5f;este->centro_x=uvria_CContext_s_fViewportWidth*0.5f;este->tempo=100.0f;
    uvria_CFESMainMenu_InitMenu(este);
    if(uvria_FE_bInitMainMenuStats) uvria_CFESMainMenu_InitStats(este);
    if(!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,0x200)) {
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,0x200);
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        uvria_letra texto[512];
        uvria_xsnprintf(texto,512,u"Uvria 15   /   %s\n\n%s   /   %s\n%s   /   %s\n\n+%i %s",
            uvria_FTSstring(0x137),
            uvria_FTSstring(uvria_iGameModeSelectTextIDs[0]),uvria_FTSstring(uvria_iGameModeSelectTextIDs[1]),
            uvria_FTSstring(uvria_iGameModeSelectTextIDs[2]),uvria_FTSstring(uvria_iGameModeSelectTextIDs[3]),
            uvria_CConfig_GetVar(13),uvria_FTSstring(0x758));
        uvria_MP_cMyProfile.boas_vindas=1;
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox=true;
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESMainMenu_FTSWelcomeCB,NULL,0,uvria_FTSstring(0x2bf),texto,0,NULL,0,128,false);
    }
    if(modo==1&&!jogou) return;
    if(!uvria_CXGSRewardedVideos_AreAdsAvailable(-1,0)) return;
    bool video=uvria_CConfig_GetShowAdvert(0,5),intersticial=uvria_CConfig_GetShowAdvert(1,5);
    if(video&&intersticial) {video=uvria_XSYS_RandomNoSync(100)<50;intersticial=!video;}
    if(video) {
        if(uvria_SNDFE_Music_pSource) {uvria_SNDFE_Music_Pause();este->video=0;}
        uvria_CContext_DisplayVideoAd(true,0);
    } else if(intersticial) uvria_CContext_AttemptToDisplayInterstitialAd();
}
