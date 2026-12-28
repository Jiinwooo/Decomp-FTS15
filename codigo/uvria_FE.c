/* Navegação, pilha de telas e fluxos de pós-jogo da interface. */
#include "uvria_CFEScreen.h"
#include "uvria_CMatchSetup.h"
typedef struct {
    uint8_t estado[4];uvria_CFEScreen *telas[16];int32_t ids[16];int32_t proxima,retorno,quantas;
    uint8_t reserva_90[16];float fundo_x,fundo_y;
} uvria_Contexto_FE;
UVRIA_LAYOUT32(uvria_Contexto_FE,telas,4);
UVRIA_LAYOUT32(uvria_Contexto_FE,ids,0x44);
UVRIA_LAYOUT32(uvria_Contexto_FE,quantas,0x8c);
UVRIA_LAYOUT32(uvria_Contexto_FE,fundo_x,0xa0);
typedef struct {int32_t id;uint8_t restante[0x10f8-4 + UVRIA_PONTEIROS(3)];} uvria_Equipe_FE;
typedef struct {
    uint8_t reserva_00[0x2840 + UVRIA_PONTEIROS(35)];uvria_Equipe_FE equipes[2];uint8_t reserva_4a30[0x863c-0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;uint8_t reserva_863d[0x8a91-0x863d + UVRIA_PONTEIROS(19)];uint8_t resultado;
    uint8_t reserva_8a92[0x8aab-0x8a92];uint8_t lado_penaltis,em_penaltis;
    uint8_t reserva_8aad[7];uint8_t gols[2];uint8_t reserva_8ab6[7];uint8_t encerrado,volta_local;
    uint8_t reserva_8abf[0x9350-0x8abf + UVRIA_PONTEIROS(12)];uint8_t penaltis[2];
} uvria_Partida_FE;
UVRIA_LAYOUT32(uvria_Partida_FE,lado_local,0x863c);
UVRIA_LAYOUT32(uvria_Partida_FE,volta_local,0x8abe);
UVRIA_LAYOUT32(uvria_Partida_FE,penaltis,0x9350);
UVRIA_JOGO(tGame) extern uvria_Partida_FE uvria_tGame;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_FE *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext6SwitchEibPvS0_) extern void uvria_CContext_Switch(uvria_Contexto_FE *ctx,int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN8CContext7ForwardEibPvS0_) extern void uvria_CContext_Forward(uvria_Contexto_FE *ctx,int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN8CContext20SetNextForwardScreenEib) extern void uvria_CContext_SetNextForwardScreen(uvria_Contexto_FE *ctx,int32_t tela,bool animar);
UVRIA_JOGO(_ZN8CContext4BackEbbb) extern void uvria_CContext_Back(uvria_Contexto_FE *ctx,bool animar,bool a,bool b);
UVRIA_JOGO(_ZN17CXNetworkGameFlow19GameFlowStepForwardEv) extern void uvria_CXNetworkGameFlow_GameFlowStepForward(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow16GameFlowStepBackEv) extern void uvria_CXNetworkGameFlow_GameFlowStepBack(void);
UVRIA_JOGO(func_0019f990) extern void uvria_FE_AplicaPasso(void);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(FE_iFlowDir) extern int32_t uvria_FE_iFlowDir;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_Z16NISTEST_ShutDownv) extern void uvria_NISTEST_ShutDown(void);
UVRIA_JOGO(_ZN11CMatchSetup9MatchKillEv) extern void uvria_CMatchSetup_MatchKill(void);
/* _Z9FE_SwitchibPvS_ @0019f218 */
void uvria_FE_Switch(int32_t tela,bool animar,void *a,void *b)
{uvria_CContext_Switch(uvria_CContext_ms_pThis,tela,animar,a,b);}
/* _Z14FE_FlowForwardv @0019f92c */
void uvria_FE_FlowForward(void)
{
    if(uvria_XNET_bAreLinked)uvria_CXNetworkGameFlow_GameFlowStepForward();
    else {uvria_FE_iFlowStep=(int32_t)((uint32_t)uvria_FE_iFlowStep+1u);uvria_FE_iFlowDir=1;uvria_FE_AplicaPasso();}
}
/* _Z11FE_FlowBackv @001a08ec */
void uvria_FE_FlowBack(void)
{
    if(uvria_XNET_bAreLinked)uvria_CXNetworkGameFlow_GameFlowStepBack();
    else {uvria_FE_iFlowStep=(int32_t)((uint32_t)uvria_FE_iFlowStep-1u);uvria_FE_iFlowDir=-1;uvria_FE_AplicaPasso();}
}
/* _Z23FE_SetNextForwardScreenib @001a0950 */
void uvria_FE_SetNextForwardScreen(int32_t tela,bool animar)
{uvria_CContext_SetNextForwardScreen(uvria_CContext_ms_pThis,tela,animar);}
/* _Z22FE_SetBackgroundOffsetff @001a0978
*/
void uvria_FE_SetBackgroundOffset(float x,float y)
{
    if(uvria_CContext_s_fHardwareWidth+x>1024)x=1024-uvria_CContext_s_fHardwareWidth;
    if(uvria_CContext_s_fHardwareHeight+y>1024)y=1024-uvria_CContext_s_fHardwareHeight;
    uvria_CContext_ms_pThis->fundo_x=x;uvria_CContext_ms_pThis->fundo_y=y;
}
/* _Z18FE_ForwardToScreenibPvS_ @001a0a30 */
void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b)
{uvria_CContext_Forward(uvria_CContext_ms_pThis,tela,animar,a,b);}
/* _Z12FE_GetScreenv @001a0a74
*/
int32_t uvria_FE_GetScreen(void)
{
    int32_t n=uvria_CContext_ms_pThis->quantas;
    return n>0&&n<=16?uvria_CContext_ms_pThis->ids[n-1]:0;
}
/* _Z16FE_ScreenInStacki @001a0aa0
*/
bool uvria_FE_ScreenInStack(int32_t tela)
{
    const uvria_Contexto_FE *c=uvria_CContext_ms_pThis;
    enum { capacidade=sizeof c->ids/sizeof c->ids[0] };
    for(int32_t i=0;i<=c->quantas&&i<capacidade;++i)if(c->ids[i]==tela)return true;
    return c->quantas==capacidade&&c->proxima==tela;
}
/* _Z15FE_BackToScreenbbb @001a0f14
*/
void uvria_FE_BackToScreen(bool animar,bool a,bool b)
{
    if(uvria_XNET_bAreLinked&&!uvria_tGame.volta_local)uvria_CXNetworkGameFlow_GameFlowStepBack();
    else uvria_CContext_Back(uvria_CContext_ms_pThis,animar,a,b);
}
/* _Z12FE_ResetFlowv @001a0fd8 */
void uvria_FE_ResetFlow(void){uvria_FE_iFlowStep=-1;}
/* _Z14FE_SetFlowStepi @001a0ffc */
void uvria_FE_SetFlowStep(int32_t passo){uvria_FE_iFlowStep=passo;}
/* _Z27FE_NISTestbedEndOfMatchFlowv @001a11c4 */
void uvria_FE_NISTestbedEndOfMatchFlow(void)
{uvria_NISTEST_ShutDown();uvria_CMatchSetup_MatchKill();uvria_CContext_SetNextForwardScreen(uvria_CContext_ms_pThis,1,false);}
#include "uvria_CMyProfile.h"
typedef struct {
    uint8_t reserva_00[0x18];uint32_t ja_contadas;uvria_CProfileStats estatisticas;
    uint8_t reserva_11ec[0x8a88-0x11ec + UVRIA_PONTEIROS(3)];int32_t avaliacao;
    uint8_t reserva_8a8c[0x8ba0-0x8a8c];int32_t recompensa_creditos,recompensa_xp;
    uint8_t reserva_8ba8[8];int32_t status_salvo;uint8_t reserva_8bb4[0x8bd8-0x8bb4];uvria_CProfileGameSettings opcoes;
} uvria_Perfil_FE;
UVRIA_LAYOUT32(uvria_Perfil_FE,estatisticas,0x1c);
UVRIA_LAYOUT32(uvria_Perfil_FE,avaliacao,0x8a88);
UVRIA_LAYOUT32(uvria_Perfil_FE,recompensa_creditos,0x8ba0);
UVRIA_LAYOUT32(uvria_Perfil_FE,status_salvo,0x8bb0);
UVRIA_LAYOUT32(uvria_Perfil_FE,opcoes,0x8bd8);
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_FE uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN11CMatchSetup13GetUserTeamIDEi) extern int32_t uvria_CMatchSetup_GetUserTeamID(int32_t jogador);
UVRIA_JOGO(_ZN13CProfileStats16ProcessPostMatchEiiiiiib) extern void uvria_CProfileStats_ProcessPostMatch(uvria_CProfileStats *perfil,int32_t casa,int32_t fora,int32_t gols_casa,int32_t gols_fora,int32_t penal_casa,int32_t penal_fora,bool mandante);
UVRIA_JOGO(_ZN13CProfileStats16GetCombinedStatsEv) extern uvria_CUserStats uvria_CProfileStats_GetCombinedStats(uvria_CProfileStats *perfil);
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN20CProfileGameSettings23UpdateDynamicDifficultyEi) extern void uvria_CProfileGameSettings_UpdateDynamicDifficulty(uvria_CProfileGameSettings *opcoes,int32_t mudanca);
UVRIA_JOGO(_Z25DisplayReviewRequestPopupv) extern void uvria_DisplayReviewRequestPopup(void);
/* _Z19FE_ProcessPostMatchv @0019f574
*/
void uvria_FE_ProcessPostMatch(void)
{
    uint32_t modo=(uint32_t)uvria_CMatchSetup_ms_tInfo.modo;
    if(modo>11||((1u<<modo)&0xc80u)==0){
        int32_t lado=uvria_XNET_bAreLinked?uvria_XNET_iLinkNumber:uvria_CMatchSetup_GetUserSide(0);
        int32_t casa=0,fora=0;
        if(uvria_tGame.em_penaltis&&uvria_tGame.lado_penaltis<2){unsigned l=uvria_tGame.lado_penaltis;casa=uvria_tGame.penaltis[l];fora=uvria_tGame.penaltis[l^1u];}
        uvria_CProfileStats_ProcessPostMatch(&uvria_MP_cMyProfile.estatisticas,uvria_tGame.equipes[0].id,uvria_tGame.equipes[1].id,uvria_tGame.gols[0],uvria_tGame.gols[1],casa,fora,lado==0);
    }
    uvria_CUserStats total=uvria_CProfileStats_GetCombinedStats(&uvria_MP_cMyProfile.estatisticas);
    uvria_CCredits_ms_bDuringMatchCredits=true;
    if(total.vitorias>2){
        unsigned l=(uvria_tGame.equipes[0].id!=uvria_CMatchSetup_GetUserTeamID(0)),r=l^1u;
        int32_t gols=(int32_t)uvria_tGame.gols[l]-uvria_tGame.gols[r];
        int32_t nota=uvria_CDataBase_GetTeamRating(uvria_tGame.equipes[l].id);
        int32_t outra=uvria_CDataBase_GetTeamRating(uvria_tGame.equipes[r].id);
        int32_t dif=(int32_t)((uint32_t)nota-(uint32_t)outra),div=uvria_CConfig_GetVar(0x85);
        int32_t ajuste=div?(int32_t)((int64_t)dif/div):0;
        uint32_t fator=(uint32_t)uvria_CConfig_GetVar(0x84);
        int32_t mudanca=(int32_t)(((uint32_t)gols-(uint32_t)ajuste)*fator);
        uvria_CProfileGameSettings_UpdateDynamicDifficulty(&uvria_MP_cMyProfile.opcoes,mudanca>0?mudanca/2:mudanca);
    }
}
/* _Z29FE_UpdateSocialFlurryRateGameb @0019f7d4
*/
void uvria_FE_UpdateSocialFlurryRateGame(bool ignorar)
{
    unsigned l=uvria_tGame.lado_local;
    if(l>1||uvria_tGame.lado_penaltis>1)return;
    unsigned r=l^1u,pen=uvria_tGame.lado_penaltis^l;
    bool venceu=uvria_tGame.gols[l]>uvria_tGame.gols[r]||
        (uvria_tGame.gols[l]==uvria_tGame.gols[r]&&uvria_tGame.penaltis[pen]>uvria_tGame.penaltis[pen^1u]);
    if(!venceu||uvria_MP_cMyProfile.avaliacao==0x82a||uvria_tGame.resultado||ignorar)return;
    uint32_t total=0;
    for(unsigned i=1;i<UVRIA_ESTATISTICAS;i++)total+=(uint32_t)uvria_MP_cMyProfile.estatisticas.total[i].vitorias;
    total-=uvria_MP_cMyProfile.ja_contadas;
    if(total==3||total==10||total==25)uvria_DisplayReviewRequestPopup();
}
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_ZN13CXNetworkGame12ms_eGameTypeE) extern int32_t uvria_CXNetworkGame_ms_eGameType;
UVRIA_JOGO(FE_bWasGameOnlineRanked) extern bool uvria_FE_bWasGameOnlineRanked;
UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN13CXNetworkGame26GameUpdateLeaderBoardStatsEi) extern void uvria_CXNetworkGame_GameUpdateLeaderBoardStats(int32_t modo);
UVRIA_JOGO(FE_tTypeOfGame) extern int32_t uvria_FE_tTypeOfGame;
UVRIA_JOGO(FE_iNumMultiplayerMatches) extern int32_t uvria_FE_iNumMultiplayerMatches;
UVRIA_JOGO(FE_bWasGameOnline) extern bool uvria_FE_bWasGameOnline;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog17InitRewardsStructEv) extern void uvria_CFEPostMatchRewardDialog_InitRewardsStruct(void);
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog16ms_iMatchXPTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal;
UVRIA_JOGO(_ZN24CFEPostMatchRewardDialog20ms_iMatchCreditTotalE) extern int32_t uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_Perfil_FE *perfil);
/* _Z23FE_EndOfMatchFlowCommonb @001a101c
*/
void uvria_FE_EndOfMatchFlowCommon(bool ignorar)
{
    if(uvria_CSeason_GetActive()==1&&uvria_CSeason_GetSimmingSeason()==1){uvria_FE_ProcessPostMatch();return;}
    uvria_FE_bWasGameOnlineRanked=uvria_CXNetworkGame_ms_eGameType==1;
    uvria_FE_ProcessPostMatch();
    uvria_CXNetworkGame_GameUpdateLeaderBoardStats(uvria_XNET_bAreLinked&&uvria_CXNetworkGame_GameIsOnline()?8:0);
    if(uvria_XNET_bAreLinked){
        uvria_FE_bWasGameOnline=true;uvria_FE_tTypeOfGame=uvria_CXNetworkGame_ms_eGameType;
        uvria_FE_iNumMultiplayerMatches=(int32_t)((uint32_t)uvria_FE_iNumMultiplayerMatches+1u);
    }else {uvria_FE_UpdateSocialFlurryRateGame(ignorar);uvria_FE_bWasGameOnline=false;}
    if(!uvria_tGame.resultado){
        uvria_CFEPostMatchRewardDialog_InitRewardsStruct();
        uvria_MP_cMyProfile.recompensa_creditos=uvria_CFEPostMatchRewardDialog_ms_iMatchCreditTotal;
        uvria_MP_cMyProfile.recompensa_xp=uvria_CFEPostMatchRewardDialog_ms_iMatchXPTotal;
        (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}
typedef struct {uint8_t inicial[16];int32_t estado;} uvria_StatusSalvo_FE;
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_StatusSalvo_FE uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(FE_bPlayedGame) extern bool uvria_FE_bPlayedGame;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_Z18FE_LogFlurryEventsv) extern void uvria_FE_LogFlurryEvents(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento,bool cronometra);
/* _Z24FE_GenericEndOfMatchFlowv @001a11fc
*/
void uvria_FE_GenericEndOfMatchFlow(void)
{
    uvria_MR_bReplayViewer=false;uvria_FE_bPlayedGame=true;uvria_FE_eMode=10;
    uvria_FE_LogFlurryEvents();uvria_FE_EndOfMatchFlowCommon(false);
    uint32_t modo=(uint32_t)uvria_CMatchSetup_ms_tInfo.modo;
    if(modo==1)uvria_MP_cMyProfile.status_salvo=uvria_CM_tSaveMatchStatus.estado;
    bool terminou=uvria_tGame.encerrado!=0||uvria_tGame.resultado==2, sair=false;
    if(!uvria_CMatchSetup_ms_tInfo.multijogador){
        if(modo==7||uvria_MR_bReplayViewer)sair=true;
        else if(modo==0||modo==1||modo==10){uvria_FootballAnalytics_LogEvent(0x44,false);sair=terminou;}
    }
    int32_t proxima=16;
    if(sair){uvria_CMatchSetup_MatchKill();proxima=1;}else uvria_CFESMatchStats_ms_eMode=1;
    uvria_CContext_SetNextForwardScreen(uvria_CContext_ms_pThis,proxima,false);
}
