/* Mudança do esquema de controles e apresentação de suas instruções. */
#include "uvria_CMyProfile.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMessageBox.h"
typedef struct {uint8_t modo,alternativa,passes,chutes,teclado;} uvria_ControleTutorial_3;
typedef struct {uint8_t inicio[0x14 + UVRIA_PONTEIROS(3)];void *jogadores[22];uint8_t d6c[0x8640-0x6c + UVRIA_PONTEIROS(49)];uvria_ControleTutorial_3 *controle;} uvria_PartidaTutorial_3;
UVRIA_JOGO(tGame) extern uvria_PartidaTutorial_3 uvria_tGame;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(G_iTutorialMessageMode) extern int uvria_G_iTutorialMessageMode;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_CMyProfile *p);
UVRIA_JOGO(_ZN10CGameSetup21GetFixedPlayerControlEi) extern bool uvria_CGameSetup_GetFixedPlayerControl(int t);
UVRIA_JOGO(_Z19COMM_StopCommentaryv) extern void uvria_COMM_StopCommentary(void);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int,int,int,bool);
UVRIA_JOGO(_Z29SNDGAME_Commentary_SetEnabledb) extern void uvria_SNDGAME_Commentary_SetEnabled(bool b);
UVRIA_JOGO(_Z16TRAINING_SetMode13ETrainingType) extern void uvria_TRAINING_SetMode(int t);
UVRIA_JOGO(_Z29TRAINING_SetForceFreeTrainingv) extern void uvria_TRAINING_SetForceFreeTraining(void);
UVRIA_JOGO(_Z32TUTORIAL_ViewSkipInDepthControlsiPv) extern bool uvria_TUTORIAL_ViewSkipInDepthControls(int n,void *p);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_Resposta_caixa resposta,void *p,uvria_Abrir_caixa abrir,uvria_Fechar_caixa fechar,uvria_Desenho_caixa desenhar,uvria_Processo_caixa processo,const uvria_letra *texto,int flags,bool modal);
UVRIA_JOGO(_ZN18CFEOneTouchControl4InitEP11CMessageBox) extern void uvria_CFEOneTouchControl_Init(uvria_CMessageBox *c);
UVRIA_JOGO(_ZN18CFEOneTouchControl8ShutdownEv) extern void uvria_CFEOneTouchControl_Shutdown(void);
UVRIA_JOGO(_ZN18CFEOneTouchControl6RenderEPv) extern void uvria_CFEOneTouchControl_Render(void *p);
UVRIA_JOGO(_ZN18CFEOneTouchControl7ProcessEv) extern int uvria_CFEOneTouchControl_Process(void);
UVRIA_JOGO(_ZN20CFEVirtualPadControl4InitEP11CMessageBox) extern void uvria_CFEVirtualPadControl_Init(uvria_CMessageBox *c);
UVRIA_JOGO(_ZN20CFEVirtualPadControl8ShutdownEv) extern void uvria_CFEVirtualPadControl_Shutdown(void);
UVRIA_JOGO(_ZN20CFEVirtualPadControl6RenderEPv) extern void uvria_CFEVirtualPadControl_Render(void *p);
UVRIA_JOGO(_ZN20CFEVirtualPadControl7ProcessEv) extern int uvria_CFEVirtualPadControl_Process(void);
static void uvria_tutorial_aplica_3(void){
    if(uvria_tGame.controle){
        uvria_CProfileGameSettings *p=&uvria_MP_cMyProfile.opcoes;
        *uvria_tGame.controle=(uvria_ControleTutorial_3){p->desconhecido_70,p->desconhecido_71,p->desconhecido_72,p->desconhecido_73,p->desconhecido_74};
    }
}
static void uvria_tutorial_avanca_3(void){
    uvria_G_iTutorialMessageMode=17;uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0;
    if(uvria_CMatchSetup_ms_tInfo.modo==7){uvria_COMM_StopCommentary();uvria_SNDGAME_Commentary_SetEnabled(false);}
}
static void uvria_tutorial_treino_3(void){
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);uvria_CMatchSetup_ms_tInfo.tipo_jogo=6;uvria_G_iTutorialMessageMode=3;
    uvria_TRAINING_SetMode(0);uvria_TRAINING_SetForceFreeTraining();uvria_COMM_StopCommentary();uvria_COMM_PlayCommentary(201,64,-1,false);uvria_CMatchSetup_ms_tInfo.mudanca_dificuldade=0;
}
static void uvria_tutorial_caixa_3(bool toque){
    const uvria_letra *txt=uvria_FTSstring(0xa1a);
    if(toque)uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_TUTORIAL_ViewSkipInDepthControls,NULL,uvria_CFEOneTouchControl_Init,uvria_CFEOneTouchControl_Shutdown,uvria_CFEOneTouchControl_Render,uvria_CFEOneTouchControl_Process,txt,1,true);
    else uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_TUTORIAL_ViewSkipInDepthControls,NULL,uvria_CFEVirtualPadControl_Init,uvria_CFEVirtualPadControl_Shutdown,uvria_CFEVirtualPadControl_Render,uvria_CFEVirtualPadControl_Process,txt,1,true);
    if(toque)uvria_MP_cMyProfile.teclado.viu_toque=true;else uvria_MP_cMyProfile.teclado.viu_botoes=true;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}
/* _Z36TUTORIAL_SwitchControlMethodCallbackiPv @002899b4
*/
bool uvria_TUTORIAL_SwitchControlMethodCallback(int escolha,void *p){
    (void)p;uvria_CMyProfile *perfil=&uvria_MP_cMyProfile;
    if(escolha==0){perfil->desconhecido_8b9d=0;uvria_tutorial_avanca_3();return true;}
    if(escolha!=1)return true;
    uint8_t toque=perfil->opcoes.desconhecido_70=1-perfil->opcoes.desconhecido_70;
    if(!toque){
        if(!uvria_CGameSetup_GetFixedPlayerControl(0))perfil->opcoes.desconhecido_38=0;
        uvria_CMyProfile_Save(perfil);
        if(uvria_CMatchSetup_ms_tInfo.modo!=7||perfil->teclado.viu_tutorial){
            if(!perfil->teclado.viu_botoes)uvria_tutorial_caixa_3(false);
            else{uvria_CMyProfile_Save(perfil);uvria_tutorial_avanca_3();}
        }else uvria_tutorial_treino_3();
    }else{
        perfil->opcoes.desconhecido_38=3;uvria_CMyProfile_Save(perfil);
        if(perfil->teclado.viu_toque){uvria_CMyProfile_Save(perfil);uvria_tutorial_avanca_3();}
        else if(uvria_CMatchSetup_ms_tInfo.modo!=7)uvria_tutorial_caixa_3(true);
        else uvria_tutorial_treino_3();
    }
    uvria_tutorial_aplica_3();return true;
}
