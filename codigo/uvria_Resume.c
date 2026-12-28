/* Restaura a tela e o fluxo do tipo de partida que foi salvo. */
#include "uvria_CMyProfile.h"
typedef struct {int reservado,tipo,temporada,campos[2],banco;} uvria_EstadoRetomada;
typedef struct {uint8_t configuracao[0x10b8];void *tecnicos[4];uint8_t restante[0x10fc-0x10c8];uvria_CProfileFeats *conquistas;} uvria_InfoRetomada;
UVRIA_LAYOUT32(uvria_InfoRetomada,conquistas,0x10fc);
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_EstadoRetomada uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_InfoRetomada uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(FE_eMode) extern int uvria_FE_eMode;
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int,bool);
UVRIA_JOGO(_ZN11CMatchSetup10SetResumedEb) extern void uvria_CMatchSetup_SetResumed(bool);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int,bool);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);
UVRIA_JOGO(_Z28MCU_TournamentEndOfMatchFlowv) extern void uvria_MCU_TournamentEndOfMatchFlow(void);
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*fim)(void));
UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int,bool);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_Z26CM_DeleteCurrentMatchStatev) extern void uvria_CM_DeleteCurrentMatchState(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int,bool,void *,void *);
/* _Z19ResumeMatchCallbackiPv @00244350
*/
int uvria_ResumeMatchCallback(int escolha,void *dados)
{
    (void)dados;if(escolha)return 0;
    uvria_CDataBase_Init(uvria_CM_tSaveMatchStatus.banco,false);uvria_CMatchSetup_SetResumed(true);
    int tipo=uvria_CM_tSaveMatchStatus.tipo;
    if(tipo==2 || tipo==3){
        if(uvria_CSeason_Load(uvria_CM_tSaveMatchStatus.temporada,false)){
            uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_MCU_TournamentEndOfMatchFlow);
            uvria_FE_eMode=tipo==2?3:5;uvria_FE_SetFlowStep(tipo==2?5:4);uvria_FE_FlowForward();
        }else{uvria_CM_DeleteCurrentMatchState();uvria_FE_ForwardToScreen(1,true,NULL,NULL);}
    }else if((unsigned)tipo<=1){
        uvria_CSeason_SetActive(false);uvria_CMatchSetup_ms_tInfo.conquistas=&uvria_MP_cMyProfile.conquistas;
        uvria_MP_cMyProfile.conquistas.conquistas.desconhecido_4=1;
        uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
        if(uvria_CM_tSaveMatchStatus.tipo==1)uvria_FE_eMode=2;
        uvria_Context_SwitchTo(1,true);
    }
    return 0;
}
