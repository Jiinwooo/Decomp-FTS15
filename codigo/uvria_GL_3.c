/* Estados de jogo, arbitragem e posições de reinício. */
#include "uvria_GL_3.h"
UVRIA_JOGO(tGame) extern uvria_PartidaGL_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGL_3 uvria_cBall;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z23GL_BookingUpdateSentOffv) extern void uvria_GL_BookingUpdateSentOff(void);
UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_BolaGL_3 *bola);
UVRIA_JOGO(_Z17GM_CalcPlayerDistv) extern void uvria_GM_CalcPlayerDist(void);
UVRIA_JOGO(_Z15GL_ResetPlayersb) extern void uvria_GL_ResetPlayers(bool total);
UVRIA_JOGO(_Z23AITEAM_ProcessBehaviourb) extern void uvria_AITEAM_ProcessBehaviour(bool total);
UVRIA_JOGO(_ZN14CPlayerManager21PositionPlayersAtDestEv) extern void uvria_CPlayerManager_PositionPlayersAtDest(void);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool imediato,uvria_ControlePartida_3 *controle,int numero);
UVRIA_JOGO(_Z17GL_OfficialsSetupv) extern void uvria_GL_OfficialsSetup(void);
UVRIA_JOGO(_ZN14CPlayerManager13LookAtBallAllEb) extern void uvria_CPlayerManager_LookAtBallAll(bool agora);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_AtletaGL_3 *j,int estado,int quadro,int arg);
UVRIA_JOGO(_ZN7CPlayer21NewPlayerStateDataNISEiiii) extern void uvria_CPlayer_NewPlayerStateDataNIS(uvria_AtletaGL_3 *j,int estado,int acao,int a,int b);
/* _Z20GL_KickOffSetPlayersv @002d50c4
 * PLY_ACT_OK: retorno bool, somente 0 e 1 são representáveis.
*/
void uvria_GL_KickOffSetPlayers(void){
    int cobrador=uvria_XSYS_Random(2)+9,original=uvria_tGame.lado;
    if(uvria_CMatchSetup_ms_tInfo.modo==7)uvria_tGame.lado=0;
    int adversario=uvria_tGame.placar[1-uvria_tGame.lado],gols=uvria_tGame.placar[uvria_tGame.lado];
    uvria_GL_BookingUpdateSentOff();uvria_cBall.posicao=(uvria_TPoint){0,0};uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);
    for(int i=0;i<2;i++){uvria_GM_CalcPlayerDist();uvria_GL_ResetPlayers(true);uvria_AITEAM_ProcessBehaviour(false);uvria_CPlayerManager_PositionPlayersAtDest();}
    if(!uvria_tGame.disputa&&uvria_tGame.grupos[uvria_tGame.lado].total){
        uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[uvria_tGame.lado].lista[0],10);
        if(uvria_tGame.grupos[uvria_tGame.lado].total>1)uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[uvria_tGame.lado].lista[1],9);
    }
    uvria_GL_OfficialsSetup();uvria_CPlayerManager_LookAtBallAll(true);
    for(int time=0;time<2;time++)for(int k=0;k<11;k++){
        uvria_AtletaGL_3 *j=uvria_tGame.jogadores[time][k];if(j->expulso)continue;
        int sorteio;
        if(time==uvria_tGame.lado && k>=9){
            if(k==cobrador&&adversario<gols)sorteio=4;
            else sorteio=uvria_XSYS_Random(100)<=30?1:2;
        }else if(uvria_XSYS_Random(100)<=30)sorteio=0;else sorteio=uvria_XSYS_Random(4)+1;
        if(!sorteio)uvria_CPlayer_NewPlayerStateX(j,0,-1,0);
        else if(uvria_PLY_ACT_OK(j)==1)uvria_CPlayer_NewPlayerStateDataNIS(j,6,sorteio==4?4:sorteio==1?2:3,0,0);
        j=uvria_tGame.jogadores[time][k];j->estado_ia=0;uvria_tGame.form[time].pos[k]=(uvria_TPoint){j->posicao.x,j->posicao.y};
    }
    uvria_tGame.lado=original;
}

UVRIA_JOGO(_Z17GL_OffsideTriggeri) extern void uvria_GL_OffsideTrigger(int numero);
/* _Z16GL_OffsideUpdatev @002c48e8
*/
void uvria_GL_OffsideUpdate(void){
    volatile uvria_PartidaGL_3 *g=&uvria_tGame;volatile uvria_TMatchSetupInfo *s=&uvria_CMatchSetup_ms_tInfo;
    if(g->contador!=0){if(--g->contador==0)uvria_GL_OffsideTrigger(g->registro_numero);return;}
    for(int lado=0;lado<2;lado++){
        int j=g->marcado[lado];
        if(g->jogadores[lado][j]->dist_bola>=4096||uvria_cBall.rapidez_plana>=5340||uvria_cBall.altura>=32768)continue;
        if(g->lado!=lado&&g->lado_toque!=lado)continue;
        if(g->tempo_a==g->posse||s->modo==7||s->modo==12)continue;
        if(lado==0){if(g->fase!=1||g->modo!=1)continue;}else if(g->modo!=1||g->fase!=1)continue;
        if(g->disputa||g->contador!=0)continue;
        int dist=g->dist_linha[lado][j];
        if(lado==0?dist>16384:dist< -16384){g->registro_lado=lado;g->registro_numero=j;g->contador=30;}
    }
}

UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_AtletaGL_3 *j,uvria_TPoint destino);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_AtletaGL_3 *j,int passo);
UVRIA_JOGO(_Z22GM_PlayerLimitDistanceP7CPlayeri) extern void uvria_GM_PlayerLimitDistance(uvria_AtletaGL_3 *j,int distancia);
UVRIA_JOGO(_ZN14CPlayerManager12AvoidPlayersEv) extern void uvria_CPlayerManager_AvoidPlayers(void);
static int uvria_mod_gl_3(int n){return n<0?(int)(0u-(unsigned)n):n;}
/* _Z21GL_PenaltyMovePlayersv @002b14dc
*/
void uvria_GL_PenaltyMovePlayers(void){
    int lado=uvria_tGame.lado,deslocamento=0;uvria_AtletaGL_3 *goleiro=uvria_tGame.jogadores[1-lado][0];
    if(uvria_tGame.fase>0){unsigned orientacao=goleiro->posicao.y<0?-1u:1u;deslocamento=uvria_XMATH_Clamp((unsigned)uvria_tGame.mira_penalti.x*orientacao*(-64u),-0x5555,0x5555);}
    if(uvria_tGame.lado==1){uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[0][0],(uvria_TPoint){deslocamento,-0x1b7000});uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[1][0],(uvria_TPoint){0,0x128000});}
    else{uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[1][0],(uvria_TPoint){deslocamento,0x1b7000});uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[0][0],(uvria_TPoint){0,-0x128000});}
    if(goleiro->estado==0&&goleiro->queda!=8)uvria_CPlayer_NewPlayerStateX(goleiro,0,-1,8);
    for(int time=0;time<2;time++)for(int k=1;k<11;k++){
        uvria_AtletaGL_3 *j=uvria_tGame.jogadores[time][k];lado=uvria_tGame.lado;
        if(lado==time && k==uvria_tGame.numero)continue;
        if((int)j->dist_tomada>=0x52aaa){
            int x=j->posicao.x,y=j->posicao.y;
            if(!(lado==0&&y>0x125556)&&!(lado==1&&x> -0xb0000&&x<0xb0000&&y< -0x125556)){uvria_CPlayer_Stop(j,-1);continue;}
        }
        uvria_GM_PlayerLimitDistance(j,0x52aaa);int x=j->destino.x,y=j->destino.y;
        if(uvria_mod_gl_3(y)>0x125556)y=uvria_tGame.lado==1?-0x125556:0x125556;
        if(uvria_mod_gl_3(x)<0x20000)x=x>0?0x20000:-0x20000;
        uvria_CPlayer_SetMoveDest_ponto(j,(uvria_TPoint){x,y});
    }
    uvria_CPlayerManager_AvoidPlayers();
}

#include "uvria_CNISScene.h"
UVRIA_JOGO(_Z18GL_OpenPlayProcessv) extern void uvria_GL_OpenPlayProcess(void);
void uvria_GL_GoalKickProcess(void);
void uvria_GL_GoalkeepersBallProcess(void);
void uvria_GL_FreeKickProcess(void);
void uvria_GL_PenaltyProcess(void);
UVRIA_JOGO(_Z17GL_KickOffProcessv) extern void uvria_GL_KickOffProcess(void);
void uvria_GL_CornerProcess(void);
UVRIA_JOGO(_Z17GL_ThrowInProcessv) extern void uvria_GL_ThrowInProcess(void);
UVRIA_JOGO(_Z17GL_EndHalfProcessv) extern void uvria_GL_EndHalfProcess(void);
UVRIA_JOGO(_Z15GL_ShootoutInitv) extern void uvria_GL_ShootoutInit(void);
UVRIA_JOGO(_Z14GL_IdleProcessv) extern void uvria_GL_IdleProcess(void);
void uvria_GL_CheckFoulAdvantage(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern uint8_t uvria_NIS_Active(bool cena);
UVRIA_JOGO(_Z21NIS_AllowReplayRecordv) extern bool uvria_NIS_AllowReplayRecord(void);
UVRIA_JOGO(_ZN7CReplay15s_bRecordReplayE) extern bool uvria_CReplay_s_bRecordReplay;
UVRIA_JOGO(_ZN14CPlayerManager17PlayersSlowToWalkEv) extern void uvria_CPlayerManager_PlayersSlowToWalk(void);
UVRIA_JOGO(_ZN14CPlayerManager17SetPlayersWalkingEb) extern void uvria_CPlayerManager_SetPlayersWalking(bool anda);
UVRIA_JOGO(_Z26SUB_SubstitutionCPUProcessb) extern void uvria_SUB_SubstitutionCPUProcess(bool ja);
UVRIA_JOGO(_Z27NISCallback_AddedTimeFinishi) extern void uvria_NISCallback_AddedTimeFinish(int modo);
UVRIA_JOGO(_Z28NISCallback_AddedTimeProcessP9CNISScenei) extern void uvria_NISCallback_AddedTimeProcess(uvria_CNISScene *cena,int modo);
UVRIA_JOGO(_Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb) extern void uvria_NIS_Start(int tipo,void (*inicio)(int),void (*processa)(uvria_CNISScene *,int),int indice,bool a,bool b);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int id);
UVRIA_JOGO(_Z20SUB_SubstitutionLoopv) extern void uvria_SUB_SubstitutionLoop(void);
UVRIA_JOGO(_Z23GC_SelectPlayerReSelectbP11TController) extern void uvria_GC_SelectPlayerReSelect(bool troca,uvria_ControlePartida_3 *controle);
UVRIA_JOGO(_Z18GDIFF_AdjustSprintv) extern void uvria_GDIFF_AdjustSprint(void);
/* _Z19GL_GameLogicProcessv @002c80e4
*/
void uvria_GL_GameLogicProcess(void){
    if(!uvria_NIS_Active(false))uvria_tGame.pos_camera=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
    if(uvria_NIS_Active(true)==1){uvria_CReplay_s_bRecordReplay=uvria_NIS_AllowReplayRecord();return;}
    uvria_CReplay_s_bRecordReplay=true;
    switch(uvria_tGame.modo){
    case 1:uvria_GL_OpenPlayProcess();break;case 2:uvria_GL_GoalKickProcess();break;case 3:uvria_GL_GoalkeepersBallProcess();break;
    case 4:uvria_GL_FreeKickProcess();break;case 5:uvria_GL_PenaltyProcess();break;case 6:case 15:uvria_GL_KickOffProcess();break;
    case 7:uvria_GL_CornerProcess();break;case 8:uvria_GL_ThrowInProcess();break;case 9:case 10:uvria_GL_EndHalfProcess();break;
    case 14:uvria_GL_ShootoutInit();break;case 17:uvria_GL_IdleProcess();break;}
    int m=uvria_tGame.modo,f=uvria_tGame.fase;
    if((m==1&&f==2)||(f==0&&m!=15&&m!=1&&m!=6&&uvria_tGame.tempo<180))uvria_CPlayerManager_PlayersSlowToWalk();
    else if(f==0&&m!=1&&m!=3&&m!=6)uvria_CPlayerManager_SetPlayersWalking(true);
    if(uvria_CMatchSetup_ms_tInfo.modo!=7&&uvria_CMatchSetup_ms_tInfo.modo!=10&&uvria_tGame.modo!=10){
        uvria_SUB_SubstitutionCPUProcess(false);m=uvria_tGame.modo;f=uvria_tGame.fase;
        if(!uvria_tGame.selecao&&((m==6&&f==0&&!uvria_tGame.bloqueio)||(f==1&&((unsigned)m>14||((1u<<m)&0x462a)==0)))){
            if(!uvria_tGame.aviso_tempo&&uvria_tGame.tempo_extra<0&&uvria_tGame.minutos_extra>0){
                uvria_NIS_Start(15,uvria_NISCallback_AddedTimeFinish,uvria_NISCallback_AddedTimeProcess,-1,false,false);if(uvria_CMatchSetup_ms_tInfo.modo!=7)uvria_SNDGAME_Crowd_PlayReaction(15);uvria_tGame.aviso_tempo=1;
            }
            uvria_SUB_SubstitutionLoop();
        }
    }
    m=uvria_tGame.modo;
    if(uvria_tGame.selecao&&m!=5&&m!=14&&!uvria_tGame.disputa&&uvria_tGame.tempo>59&&(m!=1||uvria_tGame.tempo>119||(int)((uvria_cBall.posicao.y<0?-1u:1u)*uvria_cBall.velocidade.y)<0)){
        uvria_tGame.selecao=0;uvria_GC_SelectPlayerReSelect(false,uvria_tGame.grupos[1-uvria_tGame.lado].lista[0]);
    }
    uvria_GL_CheckFoulAdvantage();uvria_GDIFF_AdjustSprint();uvria_tGame.posse+=1u;uvria_tGame.idade+=1u;
}

UVRIA_JOGO(_ZN7CReplay5ResetEb) extern void uvria_CReplay_Reset(bool tudo);
void uvria_GL_PenaltySetPlayers(void);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_AtletaGL_3 *j,bool parada);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_AtletaGL_3 *j,int x,int y,int z);
UVRIA_JOGO(_Z30CTRL_GetTeamControlActiveCounti) extern int uvria_CTRL_GetTeamControlActiveCount(int time);
UVRIA_JOGO(_Z21GC_ControlsRotateTeami) extern void uvria_GC_ControlsRotateTeam(int lado);
UVRIA_JOGO(_Z17GC_ControlsRotatev) extern void uvria_GC_ControlsRotate(void);
UVRIA_JOGO(_Z11GL_NewSceneb) extern void uvria_GL_NewScene(bool inicio);
static void uvria_penalti_rotaciona_3(void){
    for(int n=0;n<2;n++){
        int lado=uvria_tGame.vez^n;
        while(uvria_CTRL_GetTeamControlActiveCount(lado)>1){
            lado=uvria_tGame.vez^n;if(uvria_tGame.ordem_penaltis[n]==uvria_tGame.grupos[lado].lista[0]->origem)break;
            uvria_GC_ControlsRotateTeam(lado);lado=uvria_tGame.vez^n;
        }
    }
    if(uvria_tGame.rotacoes>1){uvria_GC_ControlsRotate();int lado=uvria_tGame.vez;
        uvria_tGame.ordem_penaltis[0]=uvria_tGame.grupos[lado].lista[0]->origem;uvria_tGame.ordem_penaltis[1]=uvria_tGame.grupos[lado^1].lista[0]->origem;}
}
/* _Z14GL_PenaltyInitv @002d9150
*/
void uvria_GL_PenaltyInit(void){
    uvria_CReplay_Reset(true);uvria_tGame.centro_controle=(uvria_TPoint){240,120};uvria_tGame.chutou=0;uvria_tGame.mira_penalti=(uvria_TPoint){0,0};
    uvria_tGame.origem_penalti=(uvria_TPoint){0,0};uvria_tGame.escala_penalti=(uvria_TPoint){240,288};uvria_tGame.penalti_anterior=0;uvria_tGame.forca_penalti=48;
    uvria_tGame.selecao=1;uvria_tGame.comando_a=uvria_tGame.comando_b=0;int lado=uvria_tGame.lado;
    uvria_tGame.cobrador_lado=lado;uvria_tGame.goleiro_lado=1-lado;uvria_tGame.cobrador_numero=uvria_tGame.numero;uvria_tGame.marcador_visivel=1;uvria_tGame.espera_penalti=0;
    uvria_tGame.efeito=lado?1:-1;uvria_tGame.bola_parada=(uvria_TPoint){0,lado?-0x158000:0x158000};
    uvria_cBall.posicao=(uvria_TPoint){0,uvria_tGame.bola_parada.y};uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);uvria_GL_PenaltySetPlayers();uvria_GL_OfficialsSetup();
    uvria_AtletaGL_3 *g=uvria_tGame.jogadores[uvria_tGame.goleiro_lado][0];uvria_CPlayer_SetStateStand(g,false);
    uvria_CPlayer_SetPos(g,0,uvria_tGame.cobrador_lado?-0x1b8000:0x1b8000,g->posicao.z);
    uvria_tGame.alvo_penalti=(uvria_TPoint3D){0,uvria_tGame.cobrador_lado?-0x1b8000:0x1b8000,0xaaaa};
    uvria_CPlayerManager_LookAtBallAll(true);if(uvria_tGame.disputa)uvria_penalti_rotaciona_3();
    uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[1-uvria_tGame.lado].lista[0],0);
    uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.grupos[uvria_tGame.lado].lista[0],uvria_tGame.cobrador_numero);
    if(!uvria_tGame.disputa&&uvria_CMatchSetup_ms_tInfo.modo!=12)uvria_GL_NewScene(true);
}

#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z32TRAINING_StateInFreeKickTrainingv) extern bool uvria_TRAINING_StateInFreeKickTraining(void);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
/* _Z19GL_FreeKickIsDirect6TPoint @002d1ec0
*/
void uvria_GL_FreeKickIsDirect(uvria_TPoint ponto){
    int y=uvria_G_vGoalPos[1-uvria_tGame.lado].y;
    uvria_tGame.direto=uvria_mod_gl_3((unsigned)ponto.y-y)<0x168000;
    if(uvria_CMatchSetup_ms_tInfo.modo==7){bool treino=uvria_TRAINING_StateInFreeKickTraining();if(!uvria_MP_cMyProfile.opcoes.desconhecido_1c&&treino)uvria_tGame.direto=1;}
    uvria_tGame.direto_anterior=uvria_tGame.direto;uvria_tGame.plano_falta=0;int outro=1-uvria_tGame.lado;
    uvria_tGame.fora_barreira=uvria_tGame.jogadores[outro][0]->expulso;
    for(int j=1;j<11;j++)if(uvria_tGame.jogadores[outro][j]->expulso)++uvria_tGame.fora_barreira;
    int esq=uvria_XMATH_ArcTan((unsigned)ponto.y-uvria_G_vGoalPos[outro].y,-0x20000u-ponto.x);
    int dir=uvria_XMATH_ArcTan((unsigned)ponto.y-uvria_G_vGoalPos[1-uvria_tGame.lado].y,0x20000u-ponto.x);
    int abertura=uvria_mod_gl_3((int)((0x2000u-esq+dir)&0x3fff)-0x2000);
    int n=(abertura+12)/192;if(n<1)n=1;if(n>5)n=5;uvria_tGame.barreira=n;
    uvria_tGame.passo_barreira=n>2&&uvria_XSYS_Random(256)>128;
    int max=10-uvria_tGame.fora_barreira;if((int)uvria_tGame.barreira>max)uvria_tGame.barreira=max;
}

UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int prioridade,int jogador,bool urgente);
UVRIA_JOGO(_Z22LOG_SetPieceMarkerInitv) extern void uvria_LOG_SetPieceMarkerInit(void);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uintptr_t uvria_GC_PlayerIsControlled(int time,int numero);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_ControlePartida_3 *uvria_GC_GetPlayerControllerFromPlayer(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z21GC_IsExclusiveControlP11TController) extern bool uvria_GC_IsExclusiveControl(uvria_ControlePartida_3 *controle);
UVRIA_JOGO(_Z23GC_ShootoutCheckControlv) extern void uvria_GC_ShootoutCheckControl(void);
UVRIA_JOGO(_Z25GC_PenaltyControlPlatformv) extern void uvria_GC_PenaltyControlPlatform(void);
UVRIA_JOGO(_Z22GL_ShootoutMovePlayersb) extern void uvria_GL_ShootoutMovePlayers(bool ja);
UVRIA_JOGO(_Z24LOG_SetPieceCheckControlv) extern void uvria_LOG_SetPieceCheckControl(void);
UVRIA_JOGO(_Z33LOG_SetPiecePositionPlayerForKickb) extern void uvria_LOG_SetPiecePositionPlayerForKick(bool ja);
UVRIA_JOGO(_Z14GC_TakePenaltyv) extern bool uvria_GC_TakePenalty(void);
UVRIA_JOGO(_Z18LOG_SetPieceFinishv) extern void uvria_LOG_SetPieceFinish(void);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo,int time,bool novo);
UVRIA_JOGO(_ZN11CMatchSetup18GetAutoReplayFoulsEv) extern bool uvria_CMatchSetup_GetAutoReplayFouls(void);
UVRIA_JOGO(_ZN7CReplay7SetTypeE11EReplayType) extern void uvria_CReplay_SetType(int tipo);
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);
UVRIA_JOGO(_Z25LOG_SetPieceInitKickTaker10EKickTakeri) extern void uvria_LOG_SetPieceInitKickTaker(int tipo,int jogador);
static void uvria_penalti_preparar_3(void){
    if(uvria_tGame.entrou)++uvria_tGame.rodada;uvria_tGame.lado=uvria_tGame.fase_chute;
    if(uvria_tGame.disputa){uvria_tGame.lado=1;uvria_GL_NewPlayModeState(1);return;}
    if(uvria_tGame.tempo==120){if(uvria_CMatchSetup_GetAutoReplayFouls()&&uvria_tGame.replay_falta)uvria_CReplay_SetType(2);}
    else if(uvria_tGame.tempo>120){uvria_cBall.posicao=(uvria_TPoint){uvria_tGame.bola_parada.x,uvria_tGame.bola_parada.y};uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);uvria_GL_NewPlayModeState(1);}
    uvria_tGame.bola_parada=(uvria_TPoint){0,uvria_tGame.lado==1?-0x158000:0x158000};
    if(!uvria_tGame.disputa)uvria_LOG_SetPieceInitKickTaker(0,-1);uvria_GL_PenaltyMovePlayers();
}
static void uvria_penalti_posicionar_3(void){
    if(uvria_tGame.entrou){uvria_GL_PenaltyInit();if(!uvria_tGame.disputa)uvria_COMM_PlayCommentary(130,64,-1,false);uvria_tGame.marcador_visivel=1;uvria_LOG_SetPieceMarkerInit();}
    uvria_CPlayerManager_SetPlayersWalking(true);
    if(!(uvria_GC_PlayerIsControlled(1-uvria_tGame.lado,0)&&uvria_GC_PlayerIsControlled(uvria_tGame.lado,uvria_tGame.cobrador_numero)&&
        uvria_GC_IsExclusiveControl(uvria_GC_GetPlayerControllerFromPlayer(uvria_tGame.jogadores[1-uvria_tGame.lado][0]))&&
        uvria_GC_IsExclusiveControl(uvria_GC_GetPlayerControllerFromPlayer(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.cobrador_numero]))))uvria_GC_ShootoutCheckControl();
    uvria_GC_PenaltyControlPlatform();uvria_AITEAM_ProcessBehaviour(false);
    if(!uvria_tGame.disputa){uvria_LOG_SetPieceCheckControl();uvria_GL_PenaltyMovePlayers();}else uvria_GL_ShootoutMovePlayers(false);
    uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_CBall_Stop(&uvria_cBall);uvria_cBall.posicao=(uvria_TPoint){0,uvria_tGame.cobrador_lado?-0x158000:0x158000};uvria_cBall.altura=4096;
}
static void uvria_penalti_chutar_3(void){
    uvria_CPlayerManager_SetPlayersWalking(false);uvria_GC_PenaltyControlPlatform();uvria_AITEAM_ProcessBehaviour(false);
    if(!uvria_tGame.disputa)uvria_GL_PenaltyMovePlayers();else uvria_GL_ShootoutMovePlayers(false);
    uvria_tGame.marcador_visivel=0;uvria_tGame.efeito=0;
    uvria_tGame.angulo_chute=uvria_XMATH_ArcTan((unsigned)uvria_tGame.alvo_penalti.y-uvria_cBall.posicao.y,(unsigned)uvria_tGame.alvo_penalti.x-uvria_cBall.posicao.x);
    if(uvria_GC_TakePenalty()){uvria_LOG_SetPieceFinish();uvria_tGame.tempo_previo=uvria_tGame.tempo_a=uvria_tGame.tempo_b=uvria_tGame.tempo_c=0;uvria_GL_NewPlayMode(1,uvria_tGame.lado,true);uvria_tGame.fase=1;}
}
/* _Z17GL_PenaltyProcessv @002d95e8
*/
void uvria_GL_PenaltyProcess(void){
    switch(uvria_tGame.fase){case 0:uvria_penalti_preparar_3();break;case 1:uvria_penalti_posicionar_3();break;case 2:uvria_penalti_chutar_3();break;}
}

UVRIA_JOGO(_ZN7CReplay26RemovePreviousOffsideFlagsEv) extern void uvria_CReplay_RemovePreviousOffsideFlags(void);
UVRIA_JOGO(_ZN7CReplay14s_iReplayFlagsE) extern uint8_t uvria_CReplay_s_iReplayFlags;
static void uvria_impedimento_equipe_3(int time){
    int bola=uvria_cBall.posicao.y,limite=uvria_tGame.linha[time];
    if(time==0?limite<bola:limite>bola)uvria_tGame.linha[time]=bola;
    uvria_tGame.linha_registrada[time]=uvria_tGame.linha[time];uvria_tGame.quadro_impedimento[time]=uvria_tGame.quadro;
    for(int j=0;j<11;j++){
        uvria_AtletaGL_3 *atleta=uvria_tGame.jogadores[time][j];
        int dist=(unsigned)atleta->posicao.y-uvria_tGame.linha[time];uvria_tGame.dist_linha[time][j]=dist;
        uvria_tGame.historico_pos[time][j]=(uvria_TPoint){atleta->posicao.x,atleta->posicao.y};
        if(time==0?dist>0x4000:dist< -0x4000){uvria_CReplay_RemovePreviousOffsideFlags();uvria_CReplay_s_iReplayFlags|=2;}
    }
    uvria_tGame.bola_no_impedimento[time]=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};
}
/* _Z15GL_OffsideSetupi @002c51e8
*/
void uvria_GL_OffsideSetup(int lado){
    if(uvria_tGame.contador)return;
    for(int t=0;t<2;t++){
        if(lado==1-t||uvria_tGame.modo==8||!uvria_CMatchSetup_ms_tInfo.impedimentos){for(int j=0;j<11;j++)uvria_tGame.dist_linha[t][j]=t?32768:-32768;}
        else if(uvria_tGame.lado==t)uvria_impedimento_equipe_3(t);
    }
    int t=uvria_tGame.lado;uvria_tGame.dist_linha[t][uvria_tGame.numero]=t?32768:-32768;
}

UVRIA_JOGO(_Z16TRAINING_GetModev) extern int uvria_TRAINING_GetMode(void);
static int uvria_orienta_linha_3(int time,int y){return time?y:(int)(0u-(unsigned)y);}
static void uvria_calcula_linha_3(int time){
    uvria_tGame.extremo[time]=0;uvria_tGame.dist_defesa[1-time]=0xffffff;uvria_tGame.dist_ataque[1-time]=0xffffff;
    for(int i=1;i<11;i++){
        uvria_AtletaGL_3 *p=uvria_tGame.jogadores[time][i];if(p->expulso)continue;
        int y=p->posicao.y;if(time?y>uvria_tGame.extremo[time]:y<uvria_tGame.extremo[time]){uvria_tGame.ultimo_defensor[time]=i;uvria_tGame.extremo[time]=y;}
    }
    int base=uvria_cBall.posicao.y;if(time?base<0:base>0)base=0;
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&!uvria_TRAINING_GetMode())base+=(unsigned)(time?0xa0000:-0xa0000);
    if(uvria_tGame.modo==8)base=time?0x1b8000:-0x1b8000;
    int primeiro=base,segundo=base;
    for(int i=0;i<11;i++){
        uvria_AtletaGL_3 *p=uvria_tGame.jogadores[time][i];if(p->expulso)continue;int z=p->posicao.y,ordem=uvria_orienta_linha_3(time,z);
        if(ordem>uvria_orienta_linha_3(time,primeiro)){segundo=primeiro;primeiro=z;}
        else if(ordem>uvria_orienta_linha_3(time,segundo))segundo=z;
    }
    uvria_tGame.linha[1-time]=uvria_XMATH_Clamp(segundo,-0x1b8000,0x1b8000);
}
/* _Z20GL_CalculateBackLinev @002c56f8
*/
void uvria_GL_CalculateBackLine(void){
    if(uvria_tGame.contador||(uvria_tGame.modo==4&&uvria_tGame.fase==0))return;
    uvria_calcula_linha_3(1);uvria_calcula_linha_3(0);
}

static void uvria_posiciona_cobrador_3(void){
    for(int t=0;t<2;t++){
        uvria_CPlayer_NewPlayerStateX(uvria_tGame.jogadores[t][0],0,-1,8);
        for(int j=0;j<11;j++)uvria_CPlayer_SetStateStand(uvria_tGame.jogadores[t][j],false);
    }
    int t=uvria_tGame.lado;uvria_AtletaGL_3 *g=uvria_tGame.jogadores[1-t][0];uvria_CPlayer_SetPos(g,0,-0x1b7000,g->posicao.z);
    g=uvria_tGame.jogadores[uvria_tGame.lado][0];uvria_CPlayer_SetPos(g,-0xc0000,-0x1a8000,g->posicao.z);
    t=uvria_tGame.lado;g=uvria_tGame.jogadores[t][uvria_tGame.numero];
    if(uvria_tGame.grupos[t].lista[0]->origem==4)uvria_CPlayer_SetPos(g,uvria_tGame.bola_parada.x,(unsigned)uvria_tGame.bola_parada.y+0x30000,g->posicao.z);
    else uvria_CPlayer_SetPos(g,-0x120000,0,g->posicao.z);
    uvria_cBall.posicao.x=0;uvria_cBall.posicao.y=-0x158000;uvria_CBall_Stop(&uvria_cBall);
}
/* _Z21GL_ShootoutSetPlayersb @002cd178
 * Defeito da original: o cursor inicial -1 seleciona o byte anterior à fila, ainda dentro do estado da partida. Referenciamos esse mesmo campo.
*/
void uvria_GL_ShootoutSetPlayers(bool inicio){
    if(inicio)uvria_posiciona_cobrador_3();
    int time=uvria_tGame.vez!=0,k=uvria_tGame.cursores[time];
    int poupado=k<0?(time?uvria_tGame.fila_cobradores[0][10]:uvria_tGame.cursores[1]):uvria_tGame.fila_cobradores[time][k];
    for(int linha=0;linha<2;linha++){
        int t=uvria_tGame.vez?linha:1-linha;
        for(int j=1;j<=10;j++)if(t!=1||poupado!=j){
            uvria_AtletaGL_3 *p=uvria_tGame.jogadores[t][j];uvria_CPlayer_SetPos(p,j*(linha?-0x8000:0x8000),0,p->posicao.z);
        }
    }
}

UVRIA_JOGO(_ZN7CPlayer11SetMoveDestEii) extern void uvria_CPlayer_SetMoveDest(uvria_AtletaGL_3 *j,int x,int y);
UVRIA_JOGO(_ZN7CPlayer10CheckAvoidEP6TPointii) extern void uvria_CPlayer_CheckAvoid(uvria_AtletaGL_3 *j,uvria_TPoint *pos,int distancia,int velocidade);
UVRIA_JOGO(_ZN7CPlayer15GetMoveDistanceEv) extern int uvria_CPlayer_GetMoveDistance(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int de,int ate,int minimo,int maximo);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_AtletaGL_3 *j,int ritmo);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_AtletaGL_3 *j,uvria_TPoint alvo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_AtletaGL_3 *j,int rot);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_AtletaGL_3 *j,int rot,bool ja);
UVRIA_JOGO(_ZN9CGameLoop13ExcludePlayerEP7CPlayerb) extern void uvria_CGameLoop_ExcludePlayer(uvria_AtletaGL_3 *j,bool fora);
static void uvria_arbitro_destino_3(uvria_AtletaGL_3 *p){
    int modo=uvria_tGame.modo;uvria_TPoint alvo;
    if(uvria_tGame.selecao||modo==5||modo==14){alvo=(uvria_TPoint){p->posicao.x<0?-0x50000:0x50000,uvria_cBall.posicao.y>0?0x158000:-0x158000};}
    else switch(modo){
        case 2:case 3:alvo=(uvria_TPoint){0,0};break;
        case 4:{int x=uvria_tGame.bola_parada.x;alvo.x=(unsigned)x+(x<0?0xa0000:-0xa0000);alvo.y=uvria_XMATH_Clamp((unsigned)uvria_tGame.bola_parada.y+(1u-2u*uvria_tGame.lado)*0x50000,-0x128000,0x128000);break;}
        case 6:case 15:alvo=(uvria_TPoint){-0x40000,0x40000u-0x80000u*uvria_tGame.lado};break;
        case 7:alvo=(uvria_TPoint){uvria_cBall.posicao.x>0?0xb0000:-0xb0000,uvria_tGame.lado?-0x128000:0x128000};break;
        case 8:alvo=(uvria_TPoint){uvria_tGame.bola_parada.x/2,(int)(2u*uvria_tGame.bola_parada.y)/3};break;
        case 9:alvo=uvria_cBall.posicao;break;case 10:alvo=(uvria_TPoint){p->posicao.x,p->posicao.y};break;
        default:{
            if(modo==1&&uvria_tGame.fase==2)return;
            if(p->dist_tomada-0x78000u<=0x28000){uvria_CPlayer_Stop(p,-1);return;}
            alvo.y=uvria_XMATH_Clamp((int)(15u*uvria_cBall.posicao.y)/16,-0x130000,0x130000);
            int x=uvria_cBall.projecao.x;alvo.x=(unsigned)x+((x<=0x78000&&(x< -0x78000||x<p->posicao.x))?0x8c000:-0x8c000);
            uvria_CPlayer_SetMoveDest_ponto(p,alvo);uvria_CPlayer_CheckAvoid(p,&uvria_cBall.projecao,0x78000,0x1800);uvria_CPlayer_CheckAvoid(p,&uvria_cBall.posicao,0x78000,0x1800);return;
        }
    }
    uvria_CPlayer_SetMoveDest_ponto(p,alvo);
}
static void uvria_ritmo_oficial_3(uvria_AtletaGL_3 *p,int teto){
    int ritmo=0;if(uvria_tGame.modo==1&&uvria_tGame.fase==1)ritmo=uvria_XMATH_InterpolateClamp(uvria_CPlayer_GetMoveDistance(p)/1024,64,teto,0,4096);
    uvria_CPlayer_SetUrgency(p,ritmo);
}
static void uvria_gesto_bandeira_3(uvria_AtletaGL_3 *anterior){
    int modo=uvria_tGame.modo;
    if(modo==2||(modo==4&&uvria_tGame.falta_indireta)){
        if(uvria_tGame.fase==0&&uvria_tGame.entrou){int n=uvria_cBall.posicao.y<0;uvria_AtletaGL_3 *p=uvria_tGame.oficiais[n];uvria_CPlayer_SetRot(p,n?0x3000:0x1000,false);uvria_CPlayer_NewPlayerStateX(p,19,-1,14);}
    }else if(modo==7||modo==8){
        if(modo==7&&uvria_tGame.fase!=0){if(uvria_PLY_ACT_OK(anterior)==1){int n=uvria_cBall.posicao.x>=0;uvria_AtletaGL_3 *p=uvria_tGame.oficiais[n];
            p->posicao.x=n?0x150000:-0x150000;uvria_CPlayer_SetMoveDest(p,p->posicao.x,n?-0x1c0000:0x1c0000);}return;}
        int n=uvria_cBall.posicao.x>=0,lado=uvria_tGame.fase_chute,rot=n?0x3000:0x1000;uvria_AtletaGL_3 *p=uvria_tGame.oficiais[n];uvria_CPlayer_SetFace(p,rot);
        if(modo==7){uvria_CPlayer_SetRot(p,rot,false);if((n^lado)!=1&&uvria_tGame.tempo==2)uvria_CPlayer_NewPlayerStateX(p,19,-1,((n^lado)^1)+10);}
        else{if(uvria_tGame.fase==0&&uvria_tGame.entrou)uvria_CPlayer_NewPlayerStateX(p,19,-1,(lado^n^1)+12);if(p->estado==19)uvria_CPlayer_SetRot(p,rot,false);}
    }
}
/* _Z19GL_OfficialsProcessb @002c3ea8
*/
void uvria_GL_OfficialsProcess(bool forcar){
    if(!forcar&&uvria_NIS_Active(false))return;
    uvria_AtletaGL_3 *p=uvria_tGame.arbitro;uvria_arbitro_destino_3(p);uvria_ritmo_oficial_3(p,1600);
    for(int n=0;n<2;n++){
        p=uvria_tGame.oficiais[n];uvria_TPoint pos={n?0x130000:-0x130000,uvria_tGame.extremo[1-n]};
        uvria_ritmo_oficial_3(p,640);uvria_CPlayer_SetFace_ponto(p,uvria_cBall.posicao);
        if(uvria_XMATH_Distance(&pos,&uvria_cBall.posicao)<65536)pos.y=(unsigned)uvria_cBall.posicao.y+(n?-65536:65536);
        uvria_CPlayer_SetMoveDest_ponto(p,pos);
    }
    uvria_gesto_bandeira_3(p);p=uvria_tGame.arbitro;if(!p->estado&&uvria_tGame.disputa)p->animacao=41;
    if(uvria_CMatchSetup_ms_tInfo.modo==7||uvria_CMatchSetup_ms_tInfo.modo==12){uvria_CGameLoop_ExcludePlayer(p,false);for(int i=0;i<2;i++)uvria_CGameLoop_ExcludePlayer(uvria_tGame.oficiais[i],false);}
}

extern void *memcpy(void *destino,const void *origem,size_t tamanho);
UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_CTeam *uvria_CTeam_cria(uvria_CTeam *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_Z14STAT_SwapTeamsv) extern void uvria_STAT_SwapTeams(void);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement13SetOwnerCTeamEP5CTeam) extern void uvria_CTeamManagement_SetOwnerCTeam(uvria_CTeamManagement *este,uvria_CTeam *time);
UVRIA_JOGO(_ZN14TFormationInfoaSERKS_) extern uvria_InfoTaticaGL_3 *uvria_TFormationInfo_Atribuir(uvria_InfoTaticaGL_3 *este,const uvria_InfoTaticaGL_3 *origem);
UVRIA_JOGO(_Z20AITEAM_FormationIniti) extern void uvria_AITEAM_FormationInit(int time);
UVRIA_JOGO(_ZN7CPlayer17NewPlayerStateGenEi) extern void uvria_CPlayer_NewPlayerStateGen(uvria_AtletaGL_3 *j,int estado);
UVRIA_JOGO(_ZN9CGameLoop19PlayerObjectsUpdateEv) extern void uvria_CGameLoop_PlayerObjectsUpdate(void);
UVRIA_JOGO(_Z18GL_ValidatePlayersv) extern void uvria_GL_ValidatePlayers(void);
UVRIA_JOGO(_Z10CPUAI_Initv) extern void uvria_CPUAI_Init(void);
static void uvria_troca_par_gl_3(uint8_t p[2]){uint8_t v=p[0];p[0]=p[1];p[1]=v;}
static void uvria_copia_tatica_gl_3(uvria_InfoTaticaGL_3 *d,const uvria_InfoTaticaGL_3 *s){
    memcpy(d->cabecalho,s->cabecalho,sizeof d->cabecalho);
    for(int i=0;i<11;i++)memcpy(d->postos[i].dados,s->postos[i].dados,sizeof d->postos[i].dados);
    memcpy(d->esquema,s->esquema,sizeof d->esquema);memcpy(d->instrucoes,s->instrucoes,sizeof d->instrucoes);memcpy(d->ajustes,s->ajustes,sizeof d->ajustes);
}
static void uvria_troca_tatica_gl_3(void){
    uvria_FormacaoGL_3 *a=&uvria_tGame.form[0],*b=&uvria_tGame.form[1];int plano=a->plano;uint16_t estilo=a->estilo;
    a->plano=b->plano;a->estilo=b->estilo;b->plano=plano;b->estilo=estilo;
    uvria_InfoTaticaGL_3 temp;uvria_TFormationInfo_Atribuir(&temp,&a->tatica);uvria_copia_tatica_gl_3(&a->tatica,&b->tatica);uvria_TFormationInfo_Atribuir(&b->tatica,&temp);
    uvria_AITEAM_FormationInit(0);uvria_AITEAM_FormationInit(1);
}
static void uvria_troca_elencos_gl_3(void){
    for(int i=0;i<11;i++){
        uvria_AtletaGL_3 *a=uvria_tGame.jogadores[0][i],*b=uvria_tGame.jogadores[1][i];int x=a->posicao.x,y=a->posicao.y;
        uvria_CPlayer_SetPos(a,b->posicao.x,b->posicao.y,a->posicao.z);b=uvria_tGame.jogadores[1][i];uvria_CPlayer_SetPos(b,x,y,b->posicao.z);
        a=uvria_tGame.jogadores[0][i];int estado=a->estado;uvria_CPlayer_NewPlayerStateGen(a,uvria_tGame.jogadores[1][i]->estado);uvria_CPlayer_NewPlayerStateGen(uvria_tGame.jogadores[1][i],estado);
    }
    uvria_GrupoControles_3 grupo=uvria_tGame.grupos[0];uvria_tGame.grupos[0]=uvria_tGame.grupos[1];uvria_tGame.grupos[1]=grupo;
    for(int t=0;t<2;t++)for(int i=0;i<uvria_tGame.grupos[t].total;i++){
        uvria_ControlePartida_3 *c=uvria_tGame.grupos[t].lista[i];c->lado=t;c->ordem=i;
        if(c->fixo!=-1){c->numero=0;uvria_GC_SelectPlayerControlSetToPlayer(2,true,c,c->fixo);}
    }
}
/* _Z12GL_SwapTeamsb @002c2430
*/
void uvria_GL_SwapTeams(bool replay){
    uvria_CTeam temp;uvria_CTeam_cria(&temp);uvria_STAT_SwapTeams();if(replay)uvria_CReplay_Reset(true);
    uvria_tGame.vez^=1;memcpy(&temp,&uvria_tGame.times[0],sizeof temp);memcpy(&uvria_tGame.times[0],&uvria_tGame.times[1],sizeof temp);memcpy(&uvria_tGame.times[1],&temp,sizeof temp);
    for(int t=0;t<2;t++)uvria_CTeamManagement_SetOwnerCTeam(uvria_CTeam_GetTeamMan(&uvria_tGame.times[t]),&uvria_tGame.times[t]);
    uvria_troca_par_gl_3(uvria_tGame.placar);for(int i=0;i<3;i++)uvria_troca_par_gl_3(uvria_tGame.placar_extra[i]);uvria_troca_par_gl_3(uvria_tGame.gols_disputa);
    uvria_troca_tatica_gl_3();uvria_troca_elencos_gl_3();uvria_tGame.lado_local^=1;uvria_CGameLoop_PlayerObjectsUpdate();uvria_GL_ValidatePlayers();
    for(int t=0;t<2;t++)uvria_tGame.goleiros[t]=uvria_tGame.jogadores[t][0];
    uvria_CPUAI_Init();uvria_CTeam_destroi(&temp);
}

#include "uvria_CBallProj.h"
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(_ZN9CBallProj10EnsureProjEi) extern void uvria_CBallProj_EnsureProj(uvria_CBallProj *p,int quadros);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool ja);
UVRIA_JOGO(_Z24GL_ShootoutCheckFinishedv) extern bool uvria_GL_ShootoutCheckFinished(void);
UVRIA_JOGO(_Z25GL_ShootTakersHaveBeenSetv) extern bool uvria_GL_ShootTakersHaveBeenSet(void);
UVRIA_JOGO(_ZN9CGameLoop16GameMessageClearEv) extern void uvria_CGameLoop_GameMessageClear(void);
UVRIA_JOGO(_Z23NISCallback_OutroFinishi) extern void uvria_NISCallback_OutroFinish(int fase);
UVRIA_JOGO(_ZN10CHighlight5QSaveEi) extern void uvria_CHighlight_QSave(int tipo);
UVRIA_JOGO(_ZN10CGfxPlayer12SwapTeamKitsEv) extern void uvria_CGfxPlayer_SwapTeamKits(void);
static int8_t uvria_avanca_disputa_3(int8_t fase){return (fase<1)-fase;}
static int8_t uvria_recua_disputa_3(int8_t fase){return (fase>0)-fase;}
static bool uvria_disputa_bola_fora_3(void){
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,60);
    int fut=uvria_cBallProj.amostras[((int)((unsigned)uvria_cBallProj.primeiro+60))%320].velocidade.y;
    const volatile uvria_BolaGL_3 *bola=&uvria_cBall;
    if(bola->posicao.y< -0x1b8000&&uvria_mod_gl_3(bola->posicao.x)>0x20000)return true;
    if(fut>0&&bola->velocidade.y>0)return true;
    int x=bola->posicao.x,vx=bola->velocidade.x;
    if((x>0x20000&&vx>0)||(x< -0x20000&&vx<0))return true;
    const volatile uvria_PartidaGL_3 *partida=&uvria_tGame;
    if(partida->tempo>90)return true;int modo=partida->modo;return modo==3||modo==2||modo==15;
}
static bool uvria_disputa_ensaia_fim_3(void){
    if(uvria_tGame.rodada>=10)return true;uint8_t rodada=uvria_tGame.rodada+1;
    uvria_tGame.rotacoes=uvria_avanca_disputa_3(uvria_tGame.rotacoes);uvria_tGame.rodada+=2;bool fim=uvria_GL_ShootoutCheckFinished();uvria_tGame.rodada=rodada;
    if(!fim){int t=uvria_tGame.cobrador_lado;++uvria_tGame.gols_disputa[t];fim=uvria_GL_ShootoutCheckFinished();--uvria_tGame.gols_disputa[uvria_tGame.cobrador_lado];
        if(!fim){++uvria_tGame.gols_disputa[1-uvria_tGame.cobrador_lado];fim=uvria_GL_ShootoutCheckFinished();--uvria_tGame.gols_disputa[1-uvria_tGame.cobrador_lado];}}
    uvria_tGame.rotacoes=uvria_recua_disputa_3(uvria_tGame.rotacoes);--uvria_tGame.rodada;return fim;
}
static void uvria_disputa_ultima_3(void){
    uvria_tGame.acabou_disputa=1;uvria_NIS_Start(10,uvria_NISCallback_OutroFinish,0,-1,false,false);uvria_CHighlight_QSave(160);
    uvria_COMM_PlayCommentary(136,90,-1,false);uvria_tGame.selecao=0;uvria_tGame.prorrogacao=0;
    if(uvria_CMatchSetup_ms_tInfo.modo!=10)uvria_GL_NewPlayMode(10,0,true);
}
/* _Z16GL_ShootoutLogicv @002cc7b8
*/
void uvria_GL_ShootoutLogic(void){
    int8_t fase0=uvria_tGame.rotacoes;uint8_t salvos[2][8];for(int t=0;t<2;t++)for(int j=0;j<8;j++)salvos[t][j]=255;
    const volatile uvria_PartidaGL_3 *le=&uvria_tGame;
    if(!le->disputa||le->modo==10||uvria_NIS_Active(true))return;
    if(uvria_tGame.acabou_disputa){uvria_CGameLoop_SetToFinish(true);return;}
    uvria_GL_ShootoutSetPlayers(false);int modo=uvria_tGame.modo;bool gol=modo==1&&uvria_tGame.fase==2;
    if(gol||(modo!=5&&uvria_disputa_bola_fora_3())){
        int k=uvria_mod_gl_3((int8_t)uvria_tGame.rotacoes);
        if(k&&(!gol||le->comando_a))uvria_tGame.resultado_disputa[uvria_tGame.vez^1][k-1]=gol;
        ++uvria_tGame.conta_disputa;if(!gol&&uvria_tGame.modo==3)uvria_GL_NewPlayMode(1,uvria_tGame.lado,true);
        memcpy(salvos,uvria_tGame.resultado_disputa,sizeof salvos);
        if(uvria_tGame.conta_disputa==10){int8_t f=uvria_avanca_disputa_3(uvria_tGame.rotacoes);uvria_tGame.rotacoes=f;
            if(uvria_GL_ShootoutCheckFinished())uvria_tGame.selecao=0;uvria_tGame.rotacoes=uvria_recua_disputa_3(f);
            if(uvria_tGame.selecao){uvria_NIS_Start(9,0,0,-1,false,false);return;}
        }else if(uvria_tGame.conta_disputa>10)uvria_tGame.selecao=0;
    }
    if(uvria_tGame.selecao||uvria_tGame.modo==5)return;
    if(uvria_tGame.rotacoes==6){for(int t=0;t<2;t++)for(int j=0;j<5;j++)uvria_tGame.resultado_disputa[t][j]=uvria_tGame.resultado_disputa[t][j+1];uvria_tGame.rotacoes=5;}
    uvria_CGameLoop_GameMessageClear();uvria_tGame.bola_parada=(uvria_TPoint){0,-0x158000};int8_t atual=uvria_avanca_disputa_3(uvria_tGame.rotacoes);uvria_tGame.rotacoes=atual;
    if(uvria_GL_ShootoutCheckFinished()){uvria_disputa_ultima_3();return;}
    bool pronto=uvria_GL_ShootTakersHaveBeenSet();
    if(pronto){uvria_TPlayerInfo *elenco=uvria_tGame.times[0].jogadores;int t=uvria_tGame.vez^1,camisa;
        do{int k=++uvria_tGame.cursores[t];if(k>10)uvria_tGame.cursores[t]=k=0;
            camisa=uvria_tGame.fila_cobradores[t][k];uvria_tGame.numero=camisa;
        }while(elenco[camisa].desconhecido_6c[2]==2||uvria_tGame.times[1].jogadores[camisa].desconhecido_6c[2]==2);
    }else{atual=fase0;memcpy(uvria_tGame.resultado_disputa,salvos,sizeof salvos);uvria_tGame.rotacoes=fase0;}
    int faltam=6-uvria_mod_gl_3(atual);if(faltam<1)faltam=1;
    uvria_tGame.comando_a=0;uvria_tGame.entrou=0;uvria_tGame.conta_disputa=0;
    int a=uvria_tGame.gols_disputa[0],b=uvria_tGame.gols_disputa[1];
    uvria_COMM_PlayCommentary(b-a==faltam?138:a+1-b>faltam-(atual<0)?139:130,64,-1,false);
    if(pronto)uvria_GL_NewPlayMode(5,1,true);
    if(uvria_tGame.inverte_uniforme){uvria_GL_SwapTeams(true);uvria_CGfxPlayer_SwapTeamKits();}
    uvria_tGame.lado=1;uvria_GL_ShootoutSetPlayers(true);
    if(uvria_disputa_ensaia_fim_3()){uvria_cBall.posicao=(uvria_TPoint){0,-0x158000};uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);uvria_NIS_Start(8,0,0,-1,false,false);}
}

UVRIA_JOGO(_Z10GL_SetFoulP7CPlayerS0_iii6TPoint) extern void uvria_GL_SetFoul(uvria_AtletaGL_3 *infrator,uvria_AtletaGL_3 *vitima,int lado,int jogador,int adversario,uvria_TPoint pos);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int id);
UVRIA_JOGO(_ZN9CGameLoop14GameMessageSetEiPKwS1_iib) extern void uvria_CGameLoop_GameMessageSet(int tipo,const uvria_letra *a,const uvria_letra *b,int x,int y,bool ja);
static void uvria_volta_falta_3(void){
    uvria_COMM_PlayCommentary(45,80,-1,false);
    uvria_GL_SetFoul(uvria_tGame.infrator,uvria_tGame.vitima,uvria_tGame.falta_lado,uvria_tGame.falta_jogador,uvria_tGame.falta_adversario,uvria_tGame.falta_pos);
}
static void uvria_avisa_vantagem_3(void){
    const uvria_letra *texto=uvria_FTSstring(1229);uvria_CGameLoop_GameMessageSet(14,texto,0,-1,-1,true);
}
/* _Z21GL_CheckFoulAdvantagev @002c1a58
*/
void uvria_GL_CheckFoulAdvantage(void){
    if(!uvria_tGame.vantagem)return;--uvria_tGame.vantagem;int t=uvria_tGame.falta_lado;
    if(uvria_tGame.modo==1){if(uvria_tGame.fase==2){uvria_tGame.vantagem=0;return;}}
    else{if(t!=uvria_tGame.lado){uvria_tGame.vantagem=0;return;}uvria_volta_falta_3();}
    if(uvria_tGame.vantagem>=391)return;
    if(uvria_tGame.vantagem==360)uvria_avisa_vantagem_3();
    uvria_CBallProj_EnsureProj(&uvria_cBallProj,90);if(uvria_cBall.quadros_livres<=29)return;
    uvria_TPoint3D futuro=uvria_cBallProj.amostras[((int)((unsigned)uvria_cBallProj.primeiro+90))%320].posicao;
    if(uvria_mod_gl_3(futuro.y)>0x1b8000&&uvria_mod_gl_3(futuro.x)<0xa0000)return;
    if(uvria_mod_gl_3(uvria_tGame.falta_pos.x)<0xb0000&&(int)((2u*t-1)*uvria_tGame.falta_pos.y)>0x128000)uvria_volta_falta_3();
    t=uvria_tGame.falta_lado;if(t==uvria_tGame.lado_toque&&uvria_tGame.tipo_toque!=11){uvria_volta_falta_3();t=uvria_tGame.falta_lado;}
    if((int)((unsigned)uvria_tGame.tempo_bola_equipe[t]+30)<uvria_tGame.tempo_bola_equipe[1-t]){uvria_volta_falta_3();t=uvria_tGame.falta_lado;}
    if(t!=uvria_tGame.lado_toque){
        if(uvria_tGame.tipo_toque==8&&uvria_tGame.posse<2&&uvria_tGame.jogadores[uvria_tGame.lado_toque][uvria_tGame.numero_toque]->posse){
            uvria_avisa_vantagem_3();uvria_COMM_PlayCommentary(44,80,-1,false);uvria_tGame.vantagem=0;return;
        }
        if(!uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero]->posse&&uvria_tGame.reinicio[1-t].ativo&&uvria_tGame.reinicio[1-t].numero==uvria_tGame.falta_adversario)uvria_volta_falta_3();
    }
    if(!uvria_tGame.vantagem)uvria_volta_falta_3();
}
#include "uvria_GA_3.h"
UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int lado,int camisa);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_AnimGA_3 *uvria_CPlayer_GetAnimData(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z25GL_GoallyAssistWithPlayerP6TPoint) extern void uvria_GL_GoallyAssistWithPlayer(uvria_TPoint *p);
UVRIA_JOGO(_Z25GC_GoalkeepersBallControlv) extern void uvria_GC_GoalkeepersBallControl(void);
UVRIA_JOGO(_ZN7CPlayer16NewPlayerStateXFEiiii) extern void uvria_CPlayer_NewPlayerStateXF(uvria_AtletaGL_3 *j,int e,int d,int p,int flags);
UVRIA_JOGO(_ZN7CPlayer14GetActionPointEP8TPoint3D) extern void uvria_CPlayer_GetActionPoint(uvria_AtletaGL_3 *j,uvria_TPoint3D *p);
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_ChuteGoleiro_3 *p);
UVRIA_JOGO(_ZN12CAnimManager16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_AtletaGL_3 *j,int mao);
UVRIA_JOGO(_Z24GL_GoalkeeperCheckInAreav) extern bool uvria_GL_GoalkeeperCheckInArea(void);
UVRIA_JOGO(_Z25GM_PlayerLimitDistanceDirP7CPlayeriiP6TPoint) extern void uvria_GM_PlayerLimitDistanceDir(uvria_CPlayer_3 *j,int raio,int dir,uvria_TPoint *p);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z14GL_GoallyResetv) extern void uvria_GL_GoallyReset(void);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z24GPA_GoalkeeperActionKickP7CPlayer) extern void uvria_GPA_GoalkeeperActionKick(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z31GPA_GoalkeeperActionDribbleInitP7CPlayer) extern void uvria_GPA_GoalkeeperActionDribbleInit(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z25GPA_GoalkeeperActionThrowP7CPlayer) extern void uvria_GPA_GoalkeeperActionThrow(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z11GL_SetTouchiib9EKickTypePKc) extern void uvria_GL_SetTouch(int t,int n,bool j,int tipo,const char *texto);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *p);
UVRIA_JOGO(_Z24COMM_PlayCommentaryDelayi9ECommTypeiib) extern void uvria_COMM_PlayCommentaryDelay(int atraso,int tipo,int prioridade,int jogador,bool imediato);
UVRIA_JOGO(_Z17GC_ControllerZeroP11TControllerb) extern void uvria_GC_ControllerZero(uvria_ControlePartida_3 *c,bool total);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_AtletaGL_3 *j,int a,int b,int c);
static void uvria_maos_goleiro_3(uvria_AtletaGL_3 *j,int mao){uvria_TPoint3D p=uvria_CAnimManager_GetHandsPosition(j,mao);uvria_cBall.posicao=(uvria_TPoint){p.x,p.y};uvria_cBall.altura=p.z;}
static int uvria_soma_gl_3(int a,int b){return (int)((unsigned)a+b);}
static int uvria_sub_gl_3(int a,int b){return (int)((unsigned)a-b);}
static void uvria_goleiro_recebe_3(uvria_AtletaGL_3 *j){
    uvria_TPoint3D p=uvria_CAnimManager_GetHandsPosition(j,3);uvria_AITEAM_ProcessBehaviour(false);uvria_GL_GoallyAssistWithPlayer(0);uvria_CPlayerManager_AvoidPlayers();
    if(j->posicao.y>0x1b8000)j->posicao.y=uvria_soma_gl_3(j->posicao.y,0x1b8000)>>1;
    if(j->posicao.y< -0x1b8000)j->posicao.y=uvria_sub_gl_3(j->posicao.y,0x1b8000)>>1;
    uvria_CBall_Stop(&uvria_cBall);uvria_cBall.posicao.x+=(unsigned)(uvria_sub_gl_3(p.x,uvria_cBall.posicao.x)/2);uvria_cBall.posicao.y+=(unsigned)(uvria_sub_gl_3(p.y,uvria_cBall.posicao.y)/2);uvria_cBall.altura+=(unsigned)(uvria_sub_gl_3(p.z,uvria_cBall.altura)/2);
    if(uvria_GL_GoalkeeperCheckInArea())return;uvria_CPlayer_Stop(j,j->rot);
    for(int i=0;i<uvria_tGame.grupos[1-uvria_tGame.lado].total;i++)uvria_GM_PlayerLimitDistanceDir(uvria_tGame.grupos[1-uvria_tGame.lado].lista[i]->jogador,0x50000,1-2*uvria_tGame.lado,0);
    if(!uvria_PLY_RUN_OK(j)&&j->estado)return;
    uvria_CPlayer_Stop(j,uvria_tGame.lado?0:0x2000);uvria_tGame.bola_parada=(uvria_TPoint){j->posicao.x,j->posicao.y};uvria_tGame.efeito=0;uvria_GL_GoallyReset();
    if(j->estado||j->queda!=3)uvria_CPlayer_NewPlayerStateX(j,0,-2,3);if(!uvria_tGame.disputa)uvria_GL_NewPlayModeState(1);else uvria_tGame.selecao=0;
}
static void uvria_goleiro_espera_3(uvria_AtletaGL_3 *j){
    uvria_AITEAM_ProcessBehaviour(false);
    if(uvria_tGame.tempo<10&&!j->estado){int r=((unsigned)j->rot+0x2000-(1-j->time)*0x2000)&0x3fff;
        if(uvria_mod_gl_3(r-0x2000)<0x800){int sorte=uvria_XSYS_Random(70);if(sorte<50)uvria_CPlayer_SetReaction(j,9,sorte<10?3:sorte<20?4:sorte<30?5:sorte<40?6:7,0);uvria_tGame.tempo=10;}}
    if(j->estado==15)uvria_tGame.tempo=10;
    uvria_GL_GoallyAssistWithPlayer(0);uvria_CPlayerManager_AvoidPlayers();uvria_GC_SelectPlayerEnsurePlayerControlled(uvria_tGame.lado,0);uvria_LOG_SetPieceCheckControl();
    uvria_CPlayer_Stop(j,uvria_tGame.lado?0:0x2000);uvria_GC_GoalkeepersBallControl();int mao=3;
    if(!j->estado&&j->queda!=3)uvria_CPlayer_NewPlayerStateX(j,0,-2,3);
    if(j->estado==15){const uvria_AnimGA_3 *a=uvria_CPlayer_GetAnimData(j);
        if(a->qtd_pontos==2){if(j->quadro>=a->pontos[0].quadro&&j->quadro<a->pontos[1].quadro){if(a->pontos[0].quadro>uvria_sub_gl_3(j->quadro,j->passo))uvria_cBall.velocidade.z=-(uvria_cBall.altura/9);return;}}
        else mao=(a->bandeiras&0x100)?2:(a->bandeiras&0x80)?1:3;}
    uvria_maos_goleiro_3(j,mao);uvria_CBall_Stop(&uvria_cBall);
}
static void uvria_goleiro_solta_3(uvria_AtletaGL_3 *j){
    uvria_tGame.espera_penalti=30;
    if(uvria_tGame.efeito==1){if(uvria_CPlayer_GetActionTime(j)>24)uvria_maos_goleiro_3(j,3);else uvria_GPA_GoalkeeperActionKick(j);return;}
    if(uvria_tGame.efeito==2){
        if(uvria_tGame.tempo<10){uvria_GPA_GoalkeeperActionDribbleInit(j);uvria_GL_SetTouch(uvria_tGame.lado,0,true,10,"GK Drop ball");uvria_tGame.tempo=10;uvria_cBall.velocidade.y=(1-2*uvria_tGame.lado)*512;}
        else if(uvria_cBall.altura>0x7fff)uvria_tGame.espera_penalti=30;else uvria_GL_NewPlayMode(1,uvria_tGame.lado,true);return;}
    const uvria_AnimGA_3 *a=uvria_CPlayer_GetAnimData(j);
    if(uvria_soma_gl_3(j->quadro,j->passo)<a->pontos[0].quadro){a=uvria_CPlayer_GetAnimData(j);int mao=(a->bandeiras&0x180)==0x180?3:(a->bandeiras&0x100)?2:1;
        uvria_maos_goleiro_3(j,mao);uvria_CBall_Stop(&uvria_cBall);uvria_CPlayer_SetRot(j,j->rot_controle,false);return;}uvria_GPA_GoalkeeperActionThrow(j);
}
static void uvria_escolhe_lancamento_3(uvria_AtletaGL_3 *j,bool chute){
    int flags=chute?(((j->pe|2)==2)?0x1000002:0x800002):2;int borda=0x128000;
    for(int i=0;;i++){if(chute)uvria_CPlayer_NewPlayerStateXF(j,18,-1,0,flags);
        else{int ang=j->rot_controle,modulo=uvria_XMATH_Mag(&j->chute.plano);int q=(int)((unsigned)modulo+(int)(((int64_t)modulo*(-0x3ba33021))>>32));
            uvria_CPlayer_NewPlayerStateXF(j,17,ang,(q>>10)+(q<0),flags);}
        uvria_CPlayer_GetAnimData(j);uvria_TPoint3D p;uvria_CPlayer_GetActionPoint(j,&p);
        if(uvria_mod_gl_3(p.y)>=borda||i>=32)break;flags&=~2;borda-=0x400;
    }
    if(!chute){uvria_CPlayer_SetRot(j,j->rot_controle,false);uvria_COMM_PlayCommentaryDelay(45,101,64,-1,false);return;}
    if(uvria_XSYS_Random(100)<10){int m=uvria_XMATH_Mag3D(&j->chute);if(m>=0x4e3a)uvria_COMM_PlayCommentaryDelay(90,63,64,-1,false);else if(m<=0x3e93)uvria_COMM_PlayCommentaryDelay(90,64,64,-1,false);}
}
static void uvria_goleiro_aciona_3(uvria_AtletaGL_3 *j){
    if(uvria_tGame.entrou)uvria_tGame.bola_parada=uvria_cBall.posicao;uvria_AITEAM_ProcessBehaviour(true);uvria_GL_GoallyAssistWithPlayer(0);uvria_GC_GoalkeepersBallControl();uvria_CPlayer_Stop(j,j->rot);
    uvria_AtletaGL_3 *perto=uvria_tGame.pressao[1-uvria_tGame.lado];
    int x=uvria_sub_gl_3(perto->posicao.x,j->posicao.x)/1024,y=uvria_sub_gl_3(perto->posicao.y,j->posicao.y)/1024;
    if((int)((unsigned)x*x+(unsigned)y*y)<0x6400&&uvria_tGame.tempo<4)uvria_tGame.tempo=4;
    if(uvria_tGame.tempo>4){uvria_goleiro_solta_3(j);return;}
    uvria_tGame.lado_posse=uvria_tGame.lado;uvria_tGame.dono_bola=j;
    if(uvria_tGame.efeito==2){uvria_CPlayer_NewPlayerStateX(j,0,-1,1);uvria_GL_SetTouch(uvria_tGame.lado,0,true,10,"GK Drop ball");j->posse=1;}
    else if(uvria_tGame.efeito==1||uvria_tGame.efeito==0)uvria_escolhe_lancamento_3(j,uvria_tGame.efeito==1);
    uvria_GC_ControllerZero(uvria_tGame.grupos[uvria_tGame.lado].lista[0],false);uvria_tGame.tempo=5;
}
/* _Z25GL_GoalkeepersBallProcessv @002d375c
 * Mutação y<0 para y<1 na escolha do limite é inócua: ela só executa após abs(y)>0x1b8000, portanto y nunca é zero.
*/
void uvria_GL_GoalkeepersBallProcess(void){
    uvria_tGame.lado=uvria_tGame.fase_chute;uvria_tGame.numero=0;uvria_tGame.marcado[uvria_tGame.lado]=0;uvria_tGame.proximo[uvria_tGame.lado]=0;
    uvria_GC_SelectPlayerEnsurePlayerControlled(uvria_tGame.lado,0);uvria_AtletaGL_3 *j=uvria_tGame.goleiros[uvria_tGame.lado];int y=uvria_cBall.posicao.y;
    if(uvria_mod_gl_3(y)>0x1b8000){int limite=y<0?-0x1b8000:0x1b8000;uvria_cBall.posicao.y=limite;j->posicao.y+=(unsigned)uvria_sub_gl_3(limite,y);}
    uvria_CPlayer_GetAnimData(j);switch(uvria_tGame.fase){case 0:uvria_goleiro_recebe_3(j);break;case 1:uvria_goleiro_espera_3(j);break;case 2:uvria_goleiro_aciona_3(j);break;}
}

UVRIA_JOGO(_Z24AIGAME_SetPlayersToZonesb) extern void uvria_AIGAME_SetPlayersToZones(bool todos);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *direcao,int distancia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_AtletaGL_3 *j,uvria_TPoint alvo);
static void uvria_acerta_distancia_penalti_3(uvria_AtletaGL_3 *j){
    int x=j->posicao.x,y=j->posicao.y;
    if((unsigned)x+0xaffffu<0x15ffffu){
        if(!uvria_tGame.lado&&y>0x125556)j->posicao.y=y=0x125556;
        else if(uvria_tGame.lado&&y< -0x125556)j->posicao.y=y=-0x125556;
    }
    int dx=(int)((unsigned)uvria_cBall.posicao.x-x)/256,dy=(int)((unsigned)uvria_cBall.posicao.y-y)/256;
    int quadrado=(int)((unsigned)dx*dx+(unsigned)dy*dy);
    double raiz=sqrt((double)(float)quadrado);
    j->dist_tomada=256u*(raiz==raiz?(int)raiz:0);
    if(j->dist_tomada<0x52aaa){
        uvria_TPoint v={(int)((unsigned)j->posicao.x-uvria_cBall.posicao.x),(int)((unsigned)j->posicao.y-uvria_cBall.posicao.y)};
        uvria_XMATH_Normalize(&v,0x52aaa);uvria_CPlayer_SetPos(j,(unsigned)v.x+uvria_cBall.posicao.x,(unsigned)v.y+uvria_cBall.posicao.y,j->posicao.z);
    }
}
static void uvria_posiciona_goleiros_penalti_3(void){
    for(int t=0;t<2;t++)uvria_CPlayer_NewPlayerStateX(uvria_tGame.jogadores[t][0],4,-2,40);
    if(!uvria_tGame.disputa){
        uvria_AIGAME_SetPlayersToZones(true);for(int i=0;i<uvria_tGame.grupos[1-uvria_tGame.lado].total;i++){
            uvria_CPlayer_3 *c=uvria_tGame.grupos[1-uvria_tGame.lado].lista[i]->jogador;
            uvria_CPlayer_SetPos((uvria_AtletaGL_3*)(void*)c,0,(1-2*uvria_tGame.lado)*0x128000-0x10000,c->posicao.z);
        }
    }
    int t=uvria_tGame.lado==1?0:1;uvria_AtletaGL_3 *g=uvria_tGame.jogadores[t][0];
    uvria_CPlayer_SetPos(g,0,t?0x1b7000:-0x1b7000,g->posicao.z);uvria_CPlayer_NewPlayerStateX(uvria_tGame.jogadores[t][0],0,-1,8);
}
/* _Z20GL_PenaltySetPlayersv @002b18c8
*/
void uvria_GL_PenaltySetPlayers(void){
    uvria_posiciona_goleiros_penalti_3();for(int t=0;t<2;t++)for(int j=1;j<11;j++)uvria_acerta_distancia_penalti_3(uvria_tGame.jogadores[t][j]);
    if(uvria_tGame.cartao>15){int n=uvria_tGame.cartao&15,t=uvria_tGame.lado;uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[1-t][n],(uvria_TPoint){0x150000,(2*t-1)*n*0x10000});}
    uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_AtletaGL_3 *p=uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];
    uvria_CPlayer_SetPos(p,p->destino.x,p->destino.y,p->posicao.z);uvria_CPlayer_SetStateStand(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero],false);
}

UVRIA_JOGO(_Z26LOG_SetPieceMarkerValidatev) extern void uvria_LOG_SetPieceMarkerValidate(void);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_ZN7CPlayer6SetRotE6TPointb) extern void uvria_CPlayer_SetRot_ponto(uvria_AtletaGL_3 *j,uvria_TPoint p,bool ja);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_AtletaGL_3 *j);
UVRIA_JOGO(_Z23COMM_PlayCommentaryNameiii) extern bool uvria_COMM_PlayCommentaryName(int id,int tipo,int prioridade);
UVRIA_JOGO(_Z37LOG_SetPieceAIEnsureTeamMatesNotInWayb) extern void uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(bool sim);
UVRIA_JOGO(_Z28GL_CornerBringTeamMateToBallbb) extern void uvria_GL_CornerBringTeamMateToBall(bool a,bool b);
UVRIA_JOGO(_Z33GC_CornerControlCheckGoallyPushUpi) extern void uvria_GC_CornerControlCheckGoallyPushUp(int t);
UVRIA_JOGO(_Z15GL_GoallyPushUpi) extern void uvria_GL_GoallyPushUp(int t);
UVRIA_JOGO(_Z16GC_CornerControlv) extern void uvria_GC_CornerControl(void);
UVRIA_JOGO(_Z37LOG_SetPieceForceOpponents10YardsAwaybb) extern void uvria_LOG_SetPieceForceOpponents10YardsAway(bool a,bool b);
UVRIA_JOGO(_Z20LOG_SetPieceKickBallv) extern bool uvria_LOG_SetPieceKickBall(void);
UVRIA_JOGO(_Z15GL_OffsideResetv) extern void uvria_GL_OffsideReset(void);
typedef struct {int contagens[23],escanteios,reserva;} uvria_StatsEscanteio_3;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_StatsEscanteio_3 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_ZN7CReplay10SetInfoPosEi6TPoint) extern void uvria_CReplay_SetInfoPos(int qual,uvria_TPoint pos);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint de,int rot,int dist);
UVRIA_JOGO(_Z30GL_CornerAllowGoalkeeperChargei) extern bool uvria_GL_CornerAllowGoalkeeperCharge(int t);
UVRIA_JOGO(_ZN7CReplay17s_bAutoReplayDoneE) extern bool uvria_CReplay_s_bAutoReplayDone;
UVRIA_JOGO(_ZN11CMatchSetup18GetAutoReplayShotsEv) extern bool uvria_CMatchSetup_GetAutoReplayShots(void);
UVRIA_JOGO(_Z11SUB_Pendingv) extern bool uvria_SUB_Pending(void);
UVRIA_JOGO(_Z29LOG_SetPieceGetPlayerStartPosP7CPlayerb) extern uvria_TPoint uvria_LOG_SetPieceGetPlayerStartPos(uvria_AtletaGL_3 *j,bool inicio);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int id,bool repete);
static uvria_AtletaGL_3 *uvria_cobrador_escanteio_3(void){return uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero];}
static void uvria_escanteio_rolando_3(void){
    if(uvria_tGame.entrou)uvria_tGame.quadros_companheiro=0;uvria_CGameLoop_GameMessageClear();uvria_AITEAM_ProcessBehaviour(true);
    if(uvria_tGame.companheiro)uvria_GL_CornerBringTeamMateToBall(false,false);uvria_LOG_SetPieceForceOpponents10YardsAway(false,false);uvria_GC_CornerControl();uvria_tGame.marcador_visivel=0;
    if(!uvria_LOG_SetPieceKickBall())return;uvria_GL_NewPlayMode(1,uvria_tGame.lado,false);if(uvria_XSYS_Random(100)>49)return;
    int x=uvria_cBall.velocidade.x,y=uvria_cBall.velocidade.y,z=uvria_cBall.velocidade.z;int q=(int)((unsigned)x*x+(unsigned)y*y+(unsigned)z*z);
    double r=sqrt((double)(float)q);int m=r==r?(int)r:0;
    if(m<0x3e95){if(m>0x29b7)return;uvria_COMM_PlayCommentary(42,64,-1,false);}
    else if(uvria_mod_gl_3(x)>(int)(2u*uvria_mod_gl_3(y)))uvria_COMM_PlayCommentary(41,64,-1,false);
}
static void uvria_escanteio_aguarda_3(void){
    if(uvria_tGame.entrou){uvria_AtletaGL_3 *p=uvria_cobrador_escanteio_3();uvria_CReplay_Reset(false);uvria_LOG_SetPieceMarkerValidate();uvria_LOG_SetPiecePositionPlayerForKick(false);
        uvria_CPlayer_SetStateStand(p,false);uvria_CPlayer_SetPosDest(p);uvria_CPlayer_SetRot_ponto(p,uvria_cBall.posicao,true);uvria_CPlayer_ClearBlend(p);}
    if(uvria_tGame.tempo==60&&uvria_XSYS_Random(100)<50&&!uvria_COMM_PlayCommentaryName(uvria_tGame.times[uvria_tGame.lado].jogadores[uvria_tGame.numero].id,3,64))uvria_COMM_PlayCommentary(43,64,-1,false);
    uvria_CBall_Stop(&uvria_cBall);uvria_LOG_SetPieceCheckControl();uvria_AITEAM_ProcessBehaviour(true);uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(true);uvria_LOG_SetPiecePositionPlayerForKick(false);
    if(uvria_tGame.companheiro)uvria_GL_CornerBringTeamMateToBall(false,false);uvria_GC_CornerControlCheckGoallyPushUp(uvria_tGame.lado);uvria_GL_GoallyPushUp(uvria_tGame.lado);uvria_GC_CornerControl();
}
static void uvria_escanteio_reinicia_3(void){
    uvria_GL_OffsideReset();uvria_STAT_tTeamStats[1-uvria_tGame.lado].escanteios+=1u;
    int t=uvria_CMatchSetup_ms_tInfo.modo==7?uvria_MP_cMyProfile.opcoes.desconhecido_1c!=0:uvria_cBall.posicao.y<0;
    uvria_tGame.bola_parada.y=t?-0x1b8000:0x1b8000;uvria_tGame.lado=t;uvria_tGame.bola_parada.x=uvria_cBall.posicao.x<0?-0x128000:0x128000;uvria_tGame.efeito=0;
    uvria_LOG_SetPieceInitKickTaker(1,-1);if(uvria_XSYS_Random(100)<33)uvria_COMM_PlayCommentary(0,70,-1,false);
    uvria_tGame.marcador_visivel=1;uvria_AtletaGL_3 *p=uvria_cobrador_escanteio_3();uvria_CReplay_SetInfoPos(0,(uvria_TPoint){p->posicao.x,p->posicao.y});uvria_CReplay_SetInfoPos(1,uvria_cBall.posicao);uvria_CReplay_SetInfoPos(2,uvria_cBall.ponto_atual);
}
static void uvria_escanteio_alinha_3(uvria_AtletaGL_3 *p){
    int a=(p->pe|2)==2?-0x5dc0:-0x400,b=(p->pe|2)==2?-0x400:-0x5dc0;
    int x=uvria_tGame.bola_parada.x,y=uvria_tGame.bola_parada.y;
    if(y<0){int tmp=a;a=b;b=tmp;}int dx=x<0?-a:b,dy=x<0?b:a;if(y<0)dy=-dy;
    uvria_cBall.posicao=(uvria_TPoint){(int)((unsigned)x+dx),(int)((unsigned)y+dy)};uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);
    uvria_tGame.angulo_chute=uvria_cBall.posicao.x<0?(uvria_cBall.posicao.y<=0?0x1200:0xe00):(uvria_cBall.posicao.y<=0?0x2e00:0x3200);
    uvria_GL_NewPlayModeState(1);uvria_tGame.bola_parada=uvria_LOG_SetPieceGetPlayerStartPos(p,true);uvria_CPlayer_SetStateStand(p,false);
    uvria_CPlayer_SetPos(p,uvria_tGame.bola_parada.x,uvria_tGame.bola_parada.y,p->posicao.z);uvria_CPlayer_SetRot_ponto(p,uvria_cBall.posicao,true);
    uvria_AIGAME_SetPlayersToZones(true);uvria_AIGAME_SetPlayersToZones(true);
    if(uvria_CMatchSetup_ms_tInfo.modo!=7)uvria_SNDGAME_PlaySFX(22,false);
    uvria_tGame.companheiro=uvria_XSYS_Random(100)<25;if(uvria_tGame.companheiro){uvria_GL_CornerBringTeamMateToBall(false,false);uvria_CPlayerManager_PositionPlayersAtDest();}uvria_GL_NewScene(false);
}
static void uvria_escanteio_prepara_3(void){
    if(uvria_tGame.entrou)uvria_escanteio_reinicia_3();uvria_GC_CornerControlCheckGoallyPushUp(uvria_tGame.lado);uvria_AITEAM_ProcessBehaviour(false);uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(true);
    uvria_AtletaGL_3 *p=uvria_cobrador_escanteio_3();uvria_CPlayer_SetMoveDest_ponto(p,uvria_tGame.bola_parada);uvria_AtletaGL_3 *g=uvria_tGame.goleiros[1-uvria_tGame.lado];
    if(uvria_PLY_ACT_OK(g)==1&&g->estado!=15){uvria_CPlayer_Stop(g,g->rot);uvria_CPlayer_SetUrgency(g,0);
        uvria_TPoint proj=uvria_XMATH_PointProject((uvria_TPoint){g->posicao.x,g->posicao.y},g->rot,0x28000);uvria_CPlayer_SetMoveDest_ponto(g,proj);}
    int tempo=uvria_tGame.tempo,limite=uvria_GL_CornerAllowGoalkeeperCharge(uvria_tGame.lado)?240:120;
    if(tempo<limite&&uvria_tGame.form[uvria_tGame.lado].plano>=0)return;
    if(!uvria_CReplay_s_bAutoReplayDone&&uvria_tGame.form[uvria_tGame.lado].plano>=0&&uvria_CMatchSetup_GetAutoReplayShots()&&uvria_tGame.toque_anterior==2&&uvria_tGame.lado_toque==uvria_tGame.lado&&!uvria_SUB_Pending()){uvria_CReplay_SetType(4);return;}
    uvria_escanteio_alinha_3(p);
}
/* _Z16GL_CornerProcessv @002cfbac
 * 0x2d03a0–0x2d03b0: o ARM tem uma alternativa de autoatribuição para cBall == &tGame.bola_parada. cBall e tGame são símbolos de armazenamento distintos, e a bola parada é um membro embutido de tGame, não um ponteiro. Essa identidade nunca pode ocorrer.
*/
void uvria_GL_CornerProcess(void){
    if(uvria_CMatchSetup_ms_tInfo.modo==7)uvria_tGame.lado=uvria_MP_cMyProfile.opcoes.desconhecido_1c!=0;
    switch(uvria_tGame.fase){case 0:uvria_escanteio_prepara_3();break;case 1:uvria_escanteio_aguarda_3();break;case 2:uvria_escanteio_rolando_3();break;}
}

UVRIA_JOGO(_Z21GL_ClearFoulAdvantageb) extern void uvria_GL_ClearFoulAdvantage(bool avisa);
UVRIA_JOGO(_Z22LOG_SetPieceMarkerInitv) extern void uvria_LOG_SetPieceMarkerInit(void);
UVRIA_JOGO(_Z22GL_FreeKickMovePlayersv) extern void uvria_GL_FreeKickMovePlayers(void);
UVRIA_JOGO(_Z18GC_FreeKickControlv) extern void uvria_GC_FreeKickControl(void);
UVRIA_JOGO(_Z26GL_WallPlayersChargeOrJumpv) extern void uvria_GL_WallPlayersChargeOrJump(void);
UVRIA_JOGO(_Z15NIS_GetLastTypev) extern int uvria_NIS_GetLastType(void);
UVRIA_JOGO(_Z15XMATH_Normalize6TPointi) extern uvria_TPoint uvria_XMATH_Normalize_ponto2(uvria_TPoint de,int dist);
static void uvria_falta_executa_3(void){
    if(uvria_tGame.entrou){uvria_CReplay_Reset(true);uvria_tGame.quadros_companheiro=0;uvria_tGame.marcador_visivel=0;}
    uvria_CPlayerManager_LookAtBallAll(false);uvria_GL_FreeKickMovePlayers();uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(true);
    uvria_GC_FreeKickControl();uvria_tGame.marcador_visivel=0;
    if(uvria_LOG_SetPieceKickBall()){uvria_GL_WallPlayersChargeOrJump();uvria_tGame.tempo_a=0;uvria_GL_NewPlayMode(1,uvria_tGame.lado,false);}
}
static void uvria_falta_apronta_3(void){
    uvria_CBall_Stop(&uvria_cBall);uvria_GL_ClearFoulAdvantage(false);
    if(uvria_tGame.entrou){uvria_CReplay_Reset(false);uvria_tGame.selecao=0;uvria_cBall.posicao=uvria_tGame.bola_parada;uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);
        uvria_LOG_SetPieceMarkerInit();uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_AtletaGL_3 *j=uvria_cobrador_escanteio_3();uvria_CPlayer_SetPos(j,j->destino.x,j->destino.y,j->posicao.z);
        uvria_tGame.marcador_visivel=1;for(int i=0;i<2;i++){uvria_GL_FreeKickMovePlayers();uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_CPlayerManager_PositionPlayersAtDest();}
        uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(false);uvria_LOG_SetPieceCheckControl();uvria_GL_NewScene(true);}
    if(uvria_tGame.tempo==30){int nome=uvria_COMM_PlayCommentaryName(uvria_tGame.times[uvria_tGame.lado].jogadores[uvria_tGame.numero].id,2,64);
        if(uvria_tGame.direto&&!nome&&uvria_tGame.distancia_gol[1-uvria_tGame.lado]<0xf0000)uvria_COMM_PlayCommentary(uvria_cobrador_escanteio_3()->qualidade_chute<81?46:47,64,-1,false);}
    uvria_LOG_SetPieceCheckControl();uvria_GL_FreeKickMovePlayers();uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(true);uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_CPlayerManager_SetPlayersWalking(false);uvria_GC_FreeKickControl();
}
static void uvria_falta_prepara_bola_3(void){
    uvria_GL_OffsideReset();uvria_tGame.ultima_pos_falta=uvria_tGame.falta_pos;uvria_tGame.bola_parada=uvria_tGame.falta_pos;uvria_tGame.ultimo_adversario=uvria_tGame.falta_adversario;uvria_tGame.lado=uvria_tGame.fase_chute;
    uvria_GL_FreeKickIsDirect(uvria_tGame.bola_parada);
    uvria_tGame.bola_parada.x=uvria_XMATH_Clamp(uvria_tGame.bola_parada.x,-0x120000,0x120000);uvria_tGame.bola_parada.y=uvria_XMATH_Clamp(uvria_tGame.bola_parada.y,-0x18c000,0x18c000);
    int y=uvria_tGame.bola_parada.y,x=uvria_tGame.bola_parada.x;
    if((unsigned)y+0x12ffffu>0x25fffeu&&uvria_mod_gl_3(x)<0x40000)uvria_tGame.bola_parada.x=x=x<0?-0x40000:0x40000;
    if(!uvria_tGame.direto)uvria_tGame.efeito=0;
    else{if(x){int dx=x<0?-0x20000:0x20000;if(x>0x20000||x< -0x20000)dx=uvria_sub_gl_3(dx,x);
            int dy=uvria_sub_gl_3(uvria_tGame.lado?-0x1b8000:0x1b8000,y);uvria_tGame.vetor_falta=uvria_XMATH_Normalize_ponto2((uvria_TPoint){dx,dy},0x8000);}
        uvria_tGame.efeito=2*uvria_tGame.lado-1;}
    if(uvria_tGame.distancia_gol[uvria_tGame.lado]<0xb0000&&uvria_mod_gl_3(uvria_cBall.posicao.x)<0xb0000)uvria_tGame.numero=0;
}
static void uvria_falta_posiciona_3(void){
    if(uvria_tGame.entrou)uvria_falta_prepara_bola_3();
    uvria_GL_FreeKickMovePlayers();if(uvria_tGame.cartao>15)uvria_CPlayer_SetMoveDest_ponto(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.cartao&15],(uvria_TPoint){-0x150000,0});
    uvria_CPlayerManager_AvoidPlayers();uvria_GC_CornerControlCheckGoallyPushUp(uvria_tGame.lado);
    int tempo=uvria_tGame.tempo,lim=uvria_GL_CornerAllowGoalkeeperCharge(uvria_tGame.lado)?120:60;
    if(tempo<lim&&uvria_tGame.form[uvria_tGame.lado].plano>=0&&!uvria_tGame.forcar_falta)return;
    int nis=uvria_NIS_GetLastType();bool replay=false;if(!uvria_CReplay_s_bAutoReplayDone&&uvria_CMatchSetup_GetAutoReplayFouls()){
        if(nis!=6&&(!uvria_tGame.replay_falta?uvria_tGame.falta_indireta:(uvria_tGame.cartao!=-1||uvria_tGame.falta_indireta))){uvria_CReplay_SetType(uvria_tGame.replay_falta?2:3);replay=true;}}
    if(!replay)uvria_tGame.cartao=-1;uvria_CPlayer_SetStateStand(uvria_cobrador_escanteio_3(),false);
    uvria_LOG_SetPieceInitKickTaker((int)((1u-2u*uvria_tGame.lado)*uvria_tGame.bola_parada.y)>0?2:3,-1);
    uvria_cBall.posicao=uvria_tGame.bola_parada;uvria_cBall.altura=4096;uvria_CBall_Stop(&uvria_cBall);uvria_GL_NewPlayModeState(1);
}
/* _Z18GL_FreeKickProcessv @002d23c0
*/
void uvria_GL_FreeKickProcess(void){
    if(uvria_CMatchSetup_ms_tInfo.modo==7)uvria_tGame.lado=uvria_MP_cMyProfile.opcoes.desconhecido_1c!=0;
    switch(uvria_tGame.fase){case 0:uvria_falta_posiciona_3();break;case 1:uvria_falta_apronta_3();break;case 2:uvria_falta_executa_3();break;}uvria_tGame.tempo_c=0;
}

UVRIA_JOGO(_Z18GC_GoalKickControlv) extern void uvria_GC_GoalKickControl(void);
UVRIA_JOGO(_ZN5CBall10ClampSpeedEii) extern void uvria_CBall_ClampSpeed(uvria_BolaGL_3 *b,int min,int max);
UVRIA_JOGO(_ZN9CBallProj9ClearProjEv) extern void uvria_CBallProj_ClearProj(uvria_CBallProj *p);
UVRIA_JOGO(_Z31TRAINING_StateInPenaltyTrainingv) extern bool uvria_TRAINING_StateInPenaltyTraining(void);
UVRIA_JOGO(_Z12SUB_JustMadev) extern bool uvria_SUB_JustMade(void);
UVRIA_JOGO(NIS_eLastType) extern int uvria_NIS_eLastType;
UVRIA_JOGO(TRAINING_bTrainingInitiated) extern bool uvria_TRAINING_bTrainingInitiated;
UVRIA_JOGO(TRAINING_bFaded) extern bool uvria_TRAINING_bFaded;
UVRIA_JOGO(TRAINING_bForceFreeTraining) extern bool uvria_TRAINING_bForceFreeTraining;
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool ja);
UVRIA_JOGO(_Z20GC_ControllerZeroAllb) extern void uvria_GC_ControllerZeroAll(bool todos);
static uvria_AtletaGL_3 *uvria_goleiro_tiro_3(void){return uvria_tGame.goleiros[uvria_tGame.lado];}
static void uvria_inicia_tiro_meta_3(void){
    if(uvria_CMatchSetup_ms_tInfo.modo==7&&uvria_TRAINING_GetMode()!=4&&!uvria_XSYS_Random(5))uvria_NIS_Start(16,0,0,-1,false,false);
    if(!uvria_tGame.disputa&&uvria_CMatchSetup_ms_tInfo.modo!=7&&uvria_XSYS_Random(100)<33)uvria_COMM_PlayCommentary(3,64,-1,false);
    uvria_AtletaGL_3 *j=uvria_cobrador_escanteio_3();uvria_CReplay_SetInfoPos(0,(uvria_TPoint){j->posicao.x,j->posicao.y});uvria_CReplay_SetInfoPos(1,uvria_cBall.posicao);uvria_CReplay_SetInfoPos(2,uvria_cBall.ponto_atual);
    int t=uvria_tGame.fase_chute;uvria_tGame.efeito=t?0x30000:-0x30000;uvria_tGame.bola_parada.y=t?0x189000:-0x189000;uvria_tGame.lado=t;uvria_tGame.bola_parada.x=uvria_cBall.posicao.x<0?-0x48000:0x48000;
}
static bool uvria_treino_reinicio_3(void){
    if(uvria_CMatchSetup_ms_tInfo.modo!=7||uvria_TRAINING_GetMode()==4||uvria_NIS_Active(true))return false;
    if(uvria_NIS_eLastType==16){uvria_TRAINING_bTrainingInitiated=false;uvria_TRAINING_bFaded=true;uvria_TRAINING_bForceFreeTraining=false;uvria_TRAINING_Init(false);uvria_NIS_eLastType=5;}
    else if(uvria_tGame.tempo>120){uvria_TRAINING_bTrainingInitiated=false;uvria_TRAINING_bForceFreeTraining=false;uvria_TRAINING_bFaded=true;uvria_TRAINING_Init(false);}return true;
}
static void uvria_prepara_tiro_meta_3(void){
    if(uvria_tGame.entrou)uvria_inicia_tiro_meta_3();if(uvria_treino_reinicio_3())return;
    uvria_tGame.pos_camera=(uvria_TPoint){0,0};uvria_AITEAM_ProcessBehaviour(false);uvria_GL_GoallyAssistWithPlayer(0);uvria_AtletaGL_3 *g=uvria_goleiro_tiro_3();
    if(uvria_PLY_ACT_OK(g)==1){uvria_CPlayer_Stop(g,g->rot);uvria_CPlayer_SetUrgency(g,0);
        uvria_TPoint proj=uvria_XMATH_PointProject((uvria_TPoint){g->posicao.x,g->posicao.y},g->rot,0x28000);uvria_CPlayer_SetMoveDest_ponto(g,proj);}
    bool cena=!uvria_tGame.selecao;if(cena&&uvria_CMatchSetup_ms_tInfo.modo==7)cena=!uvria_TRAINING_StateInPenaltyTraining();
    bool ativa=uvria_NIS_Active(false);
    if(!ativa&&cena&&uvria_tGame.tempo==90&&!uvria_SUB_JustMade()){uvria_NIS_Start(12,0,0,-1,false,false);return;}
    if(uvria_tGame.tempo<91)return;
    if(!uvria_CReplay_s_bAutoReplayDone&&uvria_CMatchSetup_GetAutoReplayShots()&&uvria_tGame.ultima_jogada==2&&uvria_tGame.lado_toque!=uvria_tGame.lado&&!uvria_SUB_Pending()&&!uvria_SUB_JustMade()){uvria_CReplay_SetType(4);return;}
    uvria_GL_GoallyReset();uvria_AIGAME_SetPlayersToZones(true);uvria_CBall_Stop(&uvria_cBall);uvria_cBall.posicao=uvria_tGame.bola_parada;uvria_cBall.altura=4096;
    uvria_tGame.efeito=uvria_tGame.bola_parada.y<0?-0x30000:0x30000;uvria_tGame.marcador_visivel=1;uvria_LOG_SetPieceMarkerInit();uvria_GL_NewPlayModeState(1);uvria_tGame.numero=0;
    uvria_tGame.bola_parada=uvria_LOG_SetPieceGetPlayerStartPos(uvria_goleiro_tiro_3(),true);g=uvria_goleiro_tiro_3();uvria_CPlayer_SetPos(g,uvria_tGame.bola_parada.x,uvria_tGame.bola_parada.y,g->posicao.z);
    uvria_CPlayer_SetRot(uvria_goleiro_tiro_3(),uvria_tGame.lado?0:0x2000,true);uvria_LOG_SetPieceCheckControl();uvria_GL_NewScene(true);
}
static void uvria_cobra_tiro_meta_3(void){
    if(uvria_tGame.entrou)uvria_tGame.marcador_visivel=0;uvria_AITEAM_ProcessBehaviour(false);uvria_GL_GoallyAssistWithPlayer(0);uvria_GC_GoalKickControl();uvria_tGame.numero=0;
    if(!uvria_LOG_SetPieceKickBall())return;uvria_CBall_ClampSpeed(&uvria_cBall,0x27a2,0x6999);
    uvria_ReinicioGL_3 *r=&uvria_tGame.reinicio[uvria_tGame.lado];int y=uvria_cBall.posicao.y;
    if(!r->ativo){uvria_CBallProj_ClearProj(&uvria_cBallProj);uvria_CBallProj_EnsureProj(&uvria_cBallProj,320);}
    else{if(uvria_cBall.velocidade.z<0x800)uvria_cBall.velocidade.z=0x800;
        r->pos.x=(int)(3u*r->pos.x+uvria_cBall.posicao.x)/4;r->pos.y=(int)(3u*r->pos.y+y)/4;}
    int rapidez=uvria_cBall.rapidez_plana,z=uvria_cBall.velocidade.z;
    if(rapidez>=0x3e95&&z>=0x14dd){if(uvria_XSYS_Random(100)<=9)uvria_COMM_PlayCommentaryDelay(45,63,64,-1,false);}
    else if(!(rapidez>0x29b7&&z>0xa6d)&&uvria_XSYS_Random(100)<=9)uvria_COMM_PlayCommentaryDelay(45,64,64,-1,false);
    uvria_GL_NewPlayMode(1,uvria_tGame.lado,true);uvria_tGame.modo_reinicio=6;uvria_tGame.indice_reinicio=-1;uvria_tGame.quadros_reinicio=0;uvria_GC_ControllerZeroAll(true);
}
/* _Z18GL_GoalKickProcessv @002d4594
 * Alternativas de autoatribuição impossíveis: 0x2d4978 e 0x2d4dac exigem que o retorno temporário na pilha tenha endereço de tGame.bola_parada; 0x2d4cc8 exige que esse campo seja o global separado cBall. São três conjuntos de seis instruções, não três situações de jogo omitidas.
*/
void uvria_GL_GoalKickProcess(void){
    if(uvria_tGame.disputa)return;
    if(uvria_tGame.fase>0){uvria_tGame.marcado[uvria_tGame.lado]=0;uvria_GC_SelectPlayerEnsurePlayerControlled(uvria_tGame.lado,0);}
    switch(uvria_tGame.fase){case 0:uvria_prepara_tiro_meta_3();break;case 1:uvria_CBall_Stop(&uvria_cBall);uvria_AITEAM_ProcessBehaviour(false);uvria_GL_GoallyAssistWithPlayer(0);uvria_LOG_SetPieceCheckControl();uvria_GC_GoalKickControl();
         uvria_tGame.bola_parada=uvria_LOG_SetPieceGetPlayerStartPos(uvria_goleiro_tiro_3(),true);uvria_CPlayer_SetMoveDest_ponto(uvria_goleiro_tiro_3(),uvria_tGame.bola_parada);break;case 2:uvria_cobra_tiro_meta_3();break;}
}
