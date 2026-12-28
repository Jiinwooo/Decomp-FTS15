/* Ciclo de uma partida: jogadores, mensagens, pausa e atualização. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSAudio_SoundPlayer.h"

typedef struct {
    uint8_t inicio_do_item[0x90 + UVRIA_PONTEIROS(1)];
    bool ativo, cena;
    uint8_t desconhecido_2[0x2];
} uvria_ControleLoop_2;
UVRIA_TAMANHO32(uvria_ControleLoop_2,0x94);

typedef struct {
    int32_t quadro;
    uint8_t desconhecido_4[0x10 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *escalacao[2][11];
    uint8_t desconhecido_6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8644 - 0x4a30 + UVRIA_PONTEIROS(34)];
    uvria_ControleLoop_2 controles[4];
    uint8_t desconhecido_8894[0x89fc - 0x8894 + UVRIA_PONTEIROS(14)];
    bool espera_cena;
    uint8_t desconhecido_89fd;
    bool pode_salvar;
    uint8_t desconhecido_89ff;
    int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x8a38-0x8a08];
    int32_t passo_fase;
    uint8_t desconhecido_8a3c[0x8aa5-0x8a3c];
    bool inicializando;
    uint8_t desconhecido_8aa6[5];
    uint8_t lado;
    bool modo_especial;
    uint8_t desconhecido_8aad[3];
    int32_t bloqueio;
    uint8_t gols[2];
    uint8_t desconhecido_8ab6[6];
    bool flag_fim_a,flag_fim_b,rodando,flag_fim_c;
    uint8_t desconhecido_8ac0[0x9158-0x8ac0 + UVRIA_PONTEIROS(11)];
    uvria_CPlayer *jogador_mao;
    uint8_t desconhecido_915c[0x9206-0x915c];
    uint16_t espera_mensagem;
    int16_t mensagem;
} uvria_TGame_Loop_2;
UVRIA_LAYOUT32(uvria_TGame_Loop_2,times[0].jogadores,0x392c);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,escalacao,0x14);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,controles,0x8644);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,lado,0x8aab);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,gols,0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,jogador_mao,0x9158);
UVRIA_LAYOUT32(uvria_TGame_Loop_2,mensagem,0x9208);

UVRIA_JOGO(tGame) extern uvria_TGame_Loop_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN7CPlayer11SetupGoallyEiP11TPlayerInfo) extern void uvria_CPlayer_SetupGoally(uvria_CPlayer *este,int time,uvria_TPlayerInfo *info);
UVRIA_JOGO(_ZN7CPlayer11SetupPlayerEiiP11TPlayerInfo) extern void uvria_CPlayer_SetupPlayer(uvria_CPlayer *este,int time,int numero,uvria_TPlayerInfo *info);

/* _ZN9CGameLoop16ResetTeamPlayersEv @0028cd94
*/
void uvria_CGameLoop_ResetTeamPlayers(void)
{
    for (int time=0;time<2;++time)
        for (int i=0;i<uvria_tGame.times[time].total_jogadores;++i) {
            uvria_TPlayerInfo *j=&uvria_tGame.times[time].jogadores[i];
            j->desconhecido_6c[0]=j->desconhecido_6c[1]=j->desconhecido_6c[2]=0;
            j->substituicao=0;
            if (i<11) uvria_tGame.escalacao[time][i]->trava_estado=false;
        }
}

/* _ZN9CGameLoop19PlayerObjectsUpdateEv @0028c310
*/
void uvria_CGameLoop_PlayerObjectsUpdate(void)
{
    for (int time=0;time<2;++time) {
        uvria_CPlayer_SetupGoally(uvria_tGame.escalacao[time][0],time,&uvria_tGame.times[time].jogadores[0]);
        for (int i=1;i<11;++i) uvria_CPlayer_SetupPlayer(uvria_tGame.escalacao[time][i],time,i,&uvria_tGame.times[time].jogadores[i]);
    }
}

UVRIA_JOGO(_Z16NIS_GetActLengthv) extern int uvria_NIS_GetActLength(void);
UVRIA_JOGO(_ZN12CGraphicsHUD13HudMessageSetE12EGameHudCompPKwS2_b11EHudTexture) extern void uvria_CGraphicsHUD_HudMessageSet(int comp,const uvria_letra *titulo,const uvria_letra *texto,bool casa,int textura);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int texto);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a,const uvria_letra *b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int reacao);

/* _ZN9CGameLoop14GameMessageSetEiPKwS1_iib @0028c120
*/
void uvria_CGameLoop_GameMessageSet(int mensagem,const uvria_letra *titulo,const uvria_letra *texto,int time,int tempo,bool b)
{
    (void)tempo; (void)b;
    if (uvria_tGame.espera_mensagem && uvria_tGame.mensagem==mensagem) return;
    int espera=420;
    if (uvria_NIS_GetActLength()!=-1 && uvria_NIS_GetActLength()>420) espera=uvria_NIS_GetActLength();
    uvria_tGame.espera_mensagem=(uint16_t)espera;
    uvria_tGame.mensagem=(int16_t)mensagem;
    int comp=8, textura=5;
    switch (mensagem) {
    case 0:comp=21;textura=4;break;
    case 1:case 2:case 3:case 4:case 5:case 6:break;
    case 9:textura=3;break;
    case 10:textura=2;break;
    case 14:comp=21;textura=1;break;
    case 15:textura=0;break;
    default:
        uvria_CGraphicsHUD_HudMessageSet(22,titulo,texto,time==0,6);
        if (uvria_xstrcmp(titulo,uvria_FTSstring(0x33f))!=0 && uvria_tGame.lado==time && uvria_XSYS_Random(2)==0) uvria_SNDGAME_Crowd_PlayReaction(16);
        return;
    }
    uvria_CGraphicsHUD_HudMessageSet(comp,titulo,texto,time==0,textura);
}

UVRIA_JOGO(_ZN9CGameLoop9s_bPausedE) extern bool uvria_CGameLoop_s_bPaused;
UVRIA_JOGO(_ZN9CGameLoop19s_iPauserLinkNumberE) extern int32_t uvria_CGameLoop_s_iPauserLinkNumber;
UVRIA_JOGO(_ZN9CGameLoop12s_ePauseTypeE) extern int32_t uvria_CGameLoop_s_ePauseType;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z11SYSIGM_Initv) extern void uvria_SYSIGM_Init(void);
UVRIA_JOGO(_ZN24CXNetworkKeyShareManager17KeyShareSetActiveEbb) extern void uvria_CXNetworkKeyShareManager_KeyShareSetActive(bool a,bool b);
UVRIA_JOGO(_Z13SNDGAME_Pauseb) extern void uvria_SNDGAME_Pause(bool narracao);

/* _ZN9CGameLoop5PauseEi10EPauseTypeb @0028bcdc */
void uvria_CGameLoop_Pause(int jogador,int tipo,bool narracao)
{
    uvria_tGame.espera_mensagem=0;
    uvria_tGame.mensagem=-1;
    uvria_CGraphicsHUD_HudMessageSet(23,NULL,NULL,false,6);
    uvria_CGameLoop_s_bPaused=true;
    uvria_CGameLoop_s_iPauserLinkNumber=jogador;
    uvria_CGameLoop_s_ePauseType=tipo;
    uvria_SYSIGM_Init();
    if (uvria_XNET_bAreLinked) uvria_CXNetworkKeyShareManager_KeyShareSetActive(false,false);
    uvria_SNDGAME_Pause(narracao);
}

UVRIA_JOGO(_Z16Context_SwitchToib) extern void uvria_Context_SwitchTo(int contexto,bool b);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14DataShareClearEb) extern void uvria_CXNetworkDataShareManager_DataShareClear(bool a);
UVRIA_JOGO(_Z11XCTRL_Resetv) extern void uvria_XCTRL_Reset(void);
UVRIA_JOGO(_Z26CM_DeleteCurrentMatchStatev) extern void uvria_CM_DeleteCurrentMatchState(void);
UVRIA_JOGO(_ZN11CMatchSetup8MatchEndEhh) extern void uvria_CMatchSetup_MatchEnd(uint8_t a,uint8_t b);

/* _ZN9CGameLoop6FinishEv @0028bddc
*/
void uvria_CGameLoop_Finish(void)
{
    uvria_tGame.rodando=false;
    uvria_Context_SwitchTo(0,true);
    uvria_tGame.flag_fim_a=false;
    if (uvria_tGame.fase!=10 && uvria_CMatchSetup_ms_tInfo.modo!=10 && !uvria_tGame.modo_especial) uvria_tGame.flag_fim_b=true;
    uvria_tGame.fase=10;
    uvria_tGame.flag_fim_c=false;
    uvria_CGameLoop_s_iPauserLinkNumber=-1;
    for (int i=0;i<4;++i) uvria_tGame.controles[i].ativo=false;
    uvria_CGameLoop_s_bPaused=false;
    if (uvria_XNET_bAreLinked) {
        uvria_CXNetworkKeyShareManager_KeyShareSetActive(true,false);
        uvria_CXNetworkDataShareManager_DataShareClear(true);
    } else uvria_XCTRL_Reset();
    uvria_CM_DeleteCurrentMatchState();
    uvria_CMatchSetup_MatchEnd(uvria_tGame.gols[uvria_tGame.lado],uvria_tGame.gols[uvria_tGame.lado^1]);
}

UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
void uvria_CGameLoop_RunLogic(void);

typedef struct { uint8_t desconhecido_0[0xe4]; } uvria_CBall_Loop_2;
UVRIA_JOGO(cBall) extern uvria_CBall_Loop_2 uvria_cBall;
UVRIA_JOGO(_Z27SNDGAME_ResetSfxBeingPlayedv) extern void uvria_SNDGAME_ResetSfxBeingPlayed(void);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN7CReplay4PlayEv) extern void uvria_CReplay_Play(void);
UVRIA_JOGO(_Z24GC_ControllerGetInputAllb) extern void uvria_GC_ControllerGetInputAll(bool a);
UVRIA_JOGO(_Z12STAT_Processv) extern void uvria_STAT_Process(void);
UVRIA_JOGO(_Z11NIS_Processv) extern void uvria_NIS_Process(void);
UVRIA_JOGO(_Z16GL_ShootoutLogicv) extern void uvria_GL_ShootoutLogic(void);
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool a);
UVRIA_JOGO(_Z10EX_Processv) extern void uvria_EX_Process(void);
UVRIA_JOGO(_Z17GL_UpdatePlayModev) extern void uvria_GL_UpdatePlayMode(void);
UVRIA_JOGO(_Z17GM_CalcPlayerDistv) extern void uvria_GM_CalcPlayerDist(void);
UVRIA_JOGO(_Z30GM_CalcPlayerBallInterceptionsi) extern void uvria_GM_CalcPlayerBallInterceptions(int a);
UVRIA_JOGO(_Z19GL_OfficialsProcessb) extern void uvria_GL_OfficialsProcess(bool a);
UVRIA_JOGO(_Z23GC_SelectPlayerCheckAllv) extern void uvria_GC_SelectPlayerCheckAll(void);
UVRIA_JOGO(_Z19GL_GameLogicProcessv) extern void uvria_GL_GameLogicProcess(void);
UVRIA_JOGO(_ZN14CPlayerManager18UpdatePlayersLogicEv) extern void uvria_CPlayerManager_UpdatePlayersLogic(void);
UVRIA_JOGO(_ZN5CBall19CheckBallCollisionsEv) extern void uvria_CBall_CheckBallCollisions(uvria_CBall_Loop_2 *este);
UVRIA_JOGO(_ZN5CBall11UpdateFrameEv) extern void uvria_CBall_UpdateFrame(uvria_CBall_Loop_2 *este);
UVRIA_JOGO(_ZN5CBall11CheckEventsEv) extern void uvria_CBall_CheckEvents(uvria_CBall_Loop_2 *este);
UVRIA_JOGO(_ZN14CPlayerManager13UpdatePlayersEv) extern void uvria_CPlayerManager_UpdatePlayers(void);
UVRIA_JOGO(_ZN5CBall16UpdateBallInHandEv) extern void uvria_CBall_UpdateBallInHand(uvria_CBall_Loop_2 *este);
UVRIA_JOGO(_ZN7CReplay11RecordFrameEv) extern void uvria_CReplay_RecordFrame(void);
UVRIA_JOGO(_Z12COMM_Processv) extern void uvria_COMM_Process(void);
UVRIA_JOGO(_Z20CAM_SetAllViewPointsb) extern void uvria_CAM_SetAllViewPoints(bool a);
UVRIA_JOGO(_Z13CAM_UpdateAllv) extern void uvria_CAM_UpdateAll(void);
UVRIA_JOGO(_Z12TIME_Processv) extern void uvria_TIME_Process(void);
UVRIA_JOGO(_ZN9CGameLoop10PauseCheckEv) extern void uvria_CGameLoop_PauseCheck(void);

/* _ZN9CGameLoop8RunLogicEv @0028b514
*/
void uvria_CGameLoop_RunLogic(void)
{
    uvria_tGame.quadro=(int32_t)((uint32_t)uvria_tGame.quadro+1);
    uvria_SNDGAME_ResetSfxBeingPlayed();
    if (uvria_CReplay_Playing()) {
        uvria_CReplay_Play();
        uvria_GC_ControllerGetInputAll(false);
        return;
    }
    uvria_STAT_Process();
    uvria_NIS_Process();
    uvria_GL_ShootoutLogic();
    if (uvria_CMatchSetup_ms_tInfo.modo==7) uvria_TRAINING_Init(false);
    if (uvria_CMatchSetup_ms_tInfo.modo==12) uvria_EX_Process();
    if (uvria_tGame.bloqueio) return;
    uvria_GL_UpdatePlayMode();
    uvria_GM_CalcPlayerDist();
    uvria_GM_CalcPlayerBallInterceptions(-1);
    uvria_GL_OfficialsProcess(false);
    uvria_GC_SelectPlayerCheckAll();
    uvria_GC_ControllerGetInputAll(true);
    uvria_GL_GameLogicProcess();
    uvria_CPlayerManager_UpdatePlayersLogic();
    if (uvria_tGame.espera_cena && !uvria_NIS_Active(true)) {
        uvria_CAM_UpdateAll(); return;
    }
    uvria_CBall_CheckBallCollisions(&uvria_cBall);
    uvria_CBall_UpdateFrame(&uvria_cBall);
    uvria_CBall_CheckEvents(&uvria_cBall);
    uvria_CPlayerManager_UpdatePlayers();
    uvria_CBall_UpdateBallInHand(&uvria_cBall);
    uvria_CReplay_RecordFrame();
    uvria_COMM_Process();
    uvria_CAM_SetAllViewPoints(false);
    uvria_CAM_UpdateAll();
    uvria_TIME_Process();
    uvria_tGame.jogador_mao=NULL;
    uvria_CGameLoop_PauseCheck();
}

UVRIA_JOGO(SNDGAME_bInitialised) extern bool uvria_SNDGAME_bInitialised;
UVRIA_JOGO(SNDFE_Music_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN9CGameLoop19s_bSelectingCaptainE) extern bool uvria_CGameLoop_s_bSelectingCaptain;
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN9CFEScreen25StopMusicPlayerTransitionEv) extern void uvria_CFEScreen_StopMusicPlayerTransition(void);
UVRIA_JOGO(_Z12SNDGAME_Initv) extern void uvria_SNDGAME_Init(void);
UVRIA_JOGO(_Z13REWIND_Updateb) extern void uvria_REWIND_Update(bool a);
UVRIA_JOGO(_Z24CM_SaveCurrentMatchStatev) extern void uvria_CM_SaveCurrentMatchState(void);
UVRIA_JOGO(_Z14GFXFADE_FadeIn9EFadeType) extern void uvria_GFXFADE_FadeIn(int tipo);
UVRIA_JOGO(_Z15SNDGAME_Processv) extern void uvria_SNDGAME_Process(void);

/* _ZN9CGameLoop3RunEv @0028ba88
*/
void uvria_CGameLoop_Run(void)
{
    uvria_tGame.rodando=true;
    if (!uvria_SNDGAME_bInitialised) {
        if (uvria_SNDFE_Music_pSource) {
            uvria_SNDFE_Music_Pause();
            uvria_CFEScreen_StopMusicPlayerTransition();
        }
        uvria_SNDGAME_Init();
    }
    uvria_REWIND_Update(true);
    if (uvria_tGame.pode_salvar && !uvria_NIS_Active(true)) {
        int fase=uvria_tGame.fase;
        bool especial=uvria_tGame.modo_especial;
        if (!uvria_tGame.subfase) {
            if (especial || ((unsigned)fase<=15 && (0x8240u&(1u<<fase)))) uvria_CM_SaveCurrentMatchState();
        } else if (especial && fase==5 && uvria_tGame.subfase==1 && uvria_tGame.passo_fase==0) uvria_CM_SaveCurrentMatchState();
    }
    uvria_CGameLoop_RunLogic();
    if (uvria_tGame.subfase==1 || uvria_NIS_Active(false) || uvria_CReplay_Playing()) uvria_GFXFADE_FadeIn(0);
    if (!uvria_CGameLoop_s_bSelectingCaptain && !uvria_CGameLoop_s_bPaused) uvria_SNDGAME_Process();
}
