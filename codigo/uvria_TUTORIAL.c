/* Escolhas do tutorial, preferências do perfil e controles da partida. */
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
typedef struct {uint8_t modo,alternativa,passes,chutes,teclado;} uvria_ControleTutorial;
typedef struct {uint8_t inicio[0x14 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t desconhecido_6c[0x8640-0x6c + UVRIA_PONTEIROS(49)];uvria_ControleTutorial *controle;} uvria_PartidaTutorial;
UVRIA_LAYOUT32(uvria_PartidaTutorial,controle,0x8640);
UVRIA_JOGO(tGame) extern uvria_PartidaTutorial uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN21CHudCompTutorialPopup31ms_iChooseControlMethodCallbackE) extern int uvria_CHudCompTutorialPopup_ms_iChooseControlMethodCallback;
UVRIA_JOGO(G_iTutorialMessageMode) extern int uvria_G_iTutorialMessageMode;
UVRIA_JOGO(SYSIGM_bStartScreenSet) extern uint8_t uvria_SYSIGM_bStartScreenSet;
UVRIA_JOGO(SYSIGM_iStartScreen) extern int uvria_SYSIGM_iStartScreen;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN9CGameLoop5PauseEi10EPauseTypeb) extern void uvria_CGameLoop_Pause(int,int,bool);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN10CGameSetup21GetFixedPlayerControlEi) extern bool uvria_CGameSetup_GetFixedPlayerControl(int);
UVRIA_JOGO(_Z19COMM_StopCommentaryv) extern void uvria_COMM_StopCommentary(void);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int,int,int,bool);
UVRIA_JOGO(_Z29SNDGAME_Commentary_SetEnabledb) extern void uvria_SNDGAME_Commentary_SetEnabled(bool);

/* _Z32TUTORIAL_ViewSkipInDepthControlsiPv @002896a0
*/
int uvria_TUTORIAL_ViewSkipInDepthControls(int escolha,void *contexto)
{
    (void)contexto;
    if(escolha==0 || escolha==1){
        uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0;uvria_G_iTutorialMessageMode=17;
        if(escolha==0){
            uvria_SYSIGM_iStartScreen=9;uvria_SYSIGM_bStartScreenSet=1;
            if(!uvria_CGameLoop_IsPaused())uvria_CGameLoop_Pause(0,0,true);
        }
    }
    return 1;
}

/* _Z36TUTORIAL_ChooseControlMethodCallbackiPv @00289784
 * Uma troca de modo dentro da segunda gravação do perfil é necessária para a chamada alternativa.
*/
int uvria_TUTORIAL_ChooseControlMethodCallback(int escolha,void *contexto)
{
    (void)contexto;uvria_CMyProfile *p=&uvria_MP_cMyProfile;
    if(escolha==0 || escolha==1){
        p->opcoes.desconhecido_70=(uint8_t)escolha;
        if(escolha==1)p->opcoes.desconhecido_38=3;else if(!uvria_CGameSetup_GetFixedPlayerControl(0))p->opcoes.desconhecido_38=0;
        uvria_CMyProfile_Save(p);
        if(uvria_CMatchSetup_ms_tInfo.modo!=7){
            uvria_CHudCompTutorialPopup_ms_iChooseControlMethodCallback=escolha?0:1;
            if(escolha)p->teclado.viu_toque=true;else p->teclado.viu_botoes=true;
            uvria_CMyProfile_Save(p);
            if(escolha && uvria_CMatchSetup_ms_tInfo.modo==7){uvria_COMM_StopCommentary();uvria_SNDGAME_Commentary_SetEnabled(false);}
        }else{
            uvria_G_iTutorialMessageMode=3;uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0;
            uvria_COMM_StopCommentary();uvria_COMM_PlayCommentary(201,64,-1,false);
        }
    }
    if(uvria_tGame.controle){
        *uvria_tGame.controle=(uvria_ControleTutorial){p->opcoes.desconhecido_70,p->opcoes.desconhecido_71,p->opcoes.desconhecido_72,p->opcoes.desconhecido_73,p->opcoes.desconhecido_74};
    }
    return 1;
}
