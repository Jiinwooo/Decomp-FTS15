/* Confirmação do tutorial. O dado opaco do callback contém o ID numérico do time. */
#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(FE_eMode) extern int uvria_FE_eMode;
UVRIA_JOGO(_ZN10CMyProfile12SetFavTeamIDEi) extern void uvria_CMyProfile_SetFavTeamID(uvria_CMyProfile *,int);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int,int);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*fim)(void));
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int,int,bool,int,int,int,bool);
UVRIA_JOGO(_Z16TRAINING_SetMode13ETrainingType) extern void uvria_TRAINING_SetMode(int);
UVRIA_JOGO(_Z19TRAINING_StateSetupv) extern void uvria_TRAINING_StateSetup(void);
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int,bool);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int);
UVRIA_JOGO(_ZN14CFESTeamSelect13AcceptProcessEiPv) extern bool uvria_CFESTeamSelect_AcceptProcess(int,void *);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int,void *),void *,int,const uvria_letra *,const uvria_letra *,int,uvria_letra *,int,int,bool);
/* _Z20TS_PlayTutorialQueryiPv @002747c0
*/
int uvria_TS_PlayTutorialQuery(int escolha,intptr_t equipe)
{
    if(!escolha){
        int id=(int)equipe;uvria_CMyProfile_SetFavTeamID(&uvria_MP_cMyProfile,id);uvria_CGameSetup_SetTeams(id,id);
        uvria_CMatchSetup_MatchReset();uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
        uvria_CMatchSetup_SetMatchProperties(7,0,false,6,-1,-1,false);uvria_FE_eMode=7;uvria_TRAINING_SetMode(0);
        uvria_TRAINING_StateSetup();uvria_Context_SwitchTo(1,true);
    }else{
        const uvria_letra *titulo=uvria_FTSstring(0x229),*mensagem=uvria_FTSstring(0x6da);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESTeamSelect_AcceptProcess,NULL,0,titulo,mensagem,0,NULL,0,128,false);
    }
    return 0;
}
