/* Posicionamento e sequência dos exercícios de treino. */
#include "uvria_EX_3.h"
UVRIA_JOGO(tGame) extern uvria_ExJogo_3 uvria_tGame;
UVRIA_JOGO(EX_tInfo) extern uvria_ExInfo_3 uvria_EX_tInfo;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z15GL_ResetPlayersb) extern void uvria_GL_ResetPlayers(bool geral);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern void uvria_GL_NewPlayMode(int modo,int extra,bool novo);
UVRIA_JOGO(_Z22LOG_SetPieceMarkerInitv) extern void uvria_LOG_SetPieceMarkerInit(void);
UVRIA_JOGO(_Z29LOG_SetPieceGetPlayerStartPosP7CPlayerb) extern uvria_TPoint uvria_LOG_SetPieceGetPlayerStartPos(uvria_AtletaEx_3 *j,bool cobranca);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_AtletaEx_3 *j,int x,int y,int z);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_AtletaEx_3 *j,int angulo,bool agora);
UVRIA_JOGO(_ZN7CPlayer14SetRotExplicitEi) extern void uvria_CPlayer_SetRotExplicit(uvria_AtletaEx_3 *j,int angulo);
UVRIA_JOGO(_ZN7CPlayer15NewPlayerStateXEiii) extern void uvria_CPlayer_NewPlayerStateX(uvria_AtletaEx_3 *j,int estado,int anim,int acao);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_AtletaEx_3 *j,bool parado);
UVRIA_JOGO(_ZN7CPlayer17NewPlayerStateGenEi) extern void uvria_CPlayer_NewPlayerStateGen(uvria_AtletaEx_3 *j,int estado);
UVRIA_JOGO(_Z14GL_GoallyResetv) extern void uvria_GL_GoallyReset(void);
UVRIA_JOGO(_Z24LOG_SetPieceCheckControlv) extern void uvria_LOG_SetPieceCheckControl(void);
UVRIA_JOGO(_Z33LOG_SetPiecePositionPlayerForKickb) extern void uvria_LOG_SetPiecePositionPlayerForKick(bool liga);
UVRIA_JOGO(_ZN14CPlayerManager21PositionPlayersAtDestEv) extern void uvria_CPlayerManager_PositionPlayersAtDest(void);
UVRIA_JOGO(_Z14GL_PenaltyInitv) extern void uvria_GL_PenaltyInit(void);
UVRIA_JOGO(_Z16GL_CornerProcessv) extern void uvria_GL_CornerProcess(void);
UVRIA_JOGO(_ZN14CPlayerManager13LookAtBallAllEb) extern void uvria_CPlayerManager_LookAtBallAll(bool todos);
static void uvria_arma_goleiro_ex_3(uvria_AtletaEx_3 *g,int lado,int acao)
{
    uvria_CPlayer_SetRot(g,lado?0:0x2000,false);uvria_CPlayer_SetPos(g,0,-0x170000,g->posicao.z);
    uvria_CPlayer_SetRotExplicit(g,0x2000);uvria_CPlayer_NewPlayerStateX(g,0,-2,acao);
}
static void uvria_posiciona_saidas_ex_3(void)
{
    uvria_tGame.pronto=0;uvria_CPlayer_SetStateStand(uvria_tGame.jogadores[uvria_tGame.lado][uvria_tGame.numero],false);
    for(int i=0;i<2;i++){uvria_AtletaEx_3 *g=uvria_tGame.goleiro[i];if(!g->trava)uvria_CPlayer_SetPos(g,0,i?0x1b8000:-0x1b8000,g->posicao.z);}
    uvria_tGame.etapa=1;uvria_LOG_SetPieceMarkerInit();uvria_LOG_SetPiecePositionPlayerForKick(false);
    uvria_LOG_SetPiecePositionPlayerForKick(false);uvria_CPlayerManager_PositionPlayersAtDest();
}
/* O ARM tem uma via de autoatribuição em 0x31bdc8..0x31bde0: pressupõe que o temporário retornado na pilha seja o campo de posição de tGame, dois objetos de armazenamento distinto. */
/* _Z14EX_NewSetPiecei @0031b86c
*/
void uvria_EX_NewSetPiece(int modo)
{
    uvria_GL_ResetPlayers(true);uvria_tGame.ponto=(uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};uvria_tGame.lado=0;uvria_tGame.numero=1;
    switch(modo){
    case 2:{uvria_GL_NewPlayMode(2,0,false);uvria_tGame.desvio=-0x30000;uvria_tGame.ponto=(uvria_TPoint){0x48000,-0x189000};uvria_tGame.lado=0;
        uvria_cBall.posicao=(uvria_TPoint3D){0x48000,-0x189000,0x1000};uvria_LOG_SetPieceMarkerInit();uvria_tGame.numero=0;
        uvria_tGame.ponto=uvria_LOG_SetPieceGetPlayerStartPos(uvria_tGame.goleiro[uvria_tGame.lado],true);
        uvria_AtletaEx_3 *g=uvria_tGame.goleiro[uvria_tGame.lado];uvria_CPlayer_SetPos(g,uvria_tGame.ponto.x,uvria_tGame.ponto.y,g->posicao.z);
        uvria_CPlayer_SetRot(uvria_tGame.goleiro[uvria_tGame.lado],uvria_tGame.lado?0:0x2000,false);uvria_LOG_SetPieceCheckControl();uvria_tGame.etapa=1;break;}
    case 3:{uvria_AtletaEx_3 *g=uvria_tGame.goleiro[0];uvria_GL_NewPlayMode(3,0,false);uvria_tGame.ponto=(uvria_TPoint){g->posicao.x,g->posicao.y};
        uvria_tGame.desvio=0;uvria_GL_GoallyReset();uvria_arma_goleiro_ex_3(g,uvria_tGame.lado,3);uvria_cBall.posicao=(uvria_TPoint3D){g->posicao.x,(unsigned)g->posicao.y+0x2aaa,0xc000};uvria_tGame.etapa=1;break;}
    case 4:uvria_GL_NewPlayMode(4,0,false);uvria_posiciona_saidas_ex_3();break;
    case 5:{uvria_GL_NewPlayMode(5,0,false);int positivo=uvria_cBall.posicao.y>0;uvria_tGame.ponto=(uvria_TPoint){0,positivo?0x158000:-0x158000};
        uvria_tGame.lado=!positivo;uvria_tGame.etapa=1;uvria_tGame.pronto=0;uvria_arma_goleiro_ex_3(uvria_tGame.goleiro[positivo],positivo,8);
        uvria_GL_PenaltyInit();uvria_tGame.penalti=1;uvria_LOG_SetPieceMarkerInit();break;}
    case 7:uvria_GL_NewPlayMode(7,0,false);uvria_tGame.lado=1;uvria_cBall.posicao.x=-1;uvria_GL_CornerProcess();uvria_tGame.tempo=1000;uvria_tGame.numero=1;uvria_GL_CornerProcess();uvria_CPlayerManager_PositionPlayersAtDest();break;
    case 8:{uvria_GL_NewPlayMode(8,0,false);uvria_tGame.ponto=(uvria_TPoint){0x12c000,uvria_cBall.posicao.y};uvria_tGame.desvio=0x5000;uvria_tGame.numero=1;uvria_AtletaEx_3 *j=uvria_tGame.jogadores[uvria_tGame.lado][1];uvria_CPlayer_NewPlayerStateGen(j,8);
        uvria_CPlayer_SetPos(j,uvria_cBall.posicao.x,uvria_cBall.posicao.y,uvria_cBall.posicao.z);j->passo=0;uvria_CPlayer_SetRotExplicit(j,uvria_cBall.posicao.x<0?0x1000:0x3000);uvria_tGame.etapa=1;break;}
    }
    uvria_CPlayerManager_LookAtBallAll(true);uvria_EX_tInfo.fase=3;
}

UVRIA_JOGO(_ZN9CGameLoop13ExcludePlayerEP7CPlayerb) extern void uvria_CGameLoop_ExcludePlayer(uvria_AtletaEx_3 *j,bool preserva);
UVRIA_JOGO(_Z19CPUAI_SetDifficultyiii) extern void uvria_CPUAI_SetDifficulty(int lado,int categoria,int valor);
UVRIA_JOGO(_Z18AITEAM_ResetTeamAIi) extern void uvria_AITEAM_ResetTeamAI(int lado);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_AtletaEx_3 *j,uvria_TPoint destino);
UVRIA_JOGO(_ZN14CPlayerManager15ResetSprintRateEv) extern void uvria_CPlayerManager_ResetSprintRate(void);
UVRIA_JOGO(_ZN5CBall4StopEv) extern void uvria_CBall_Stop(uvria_CBall *bola);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
UVRIA_JOGO(_Z33GC_SelectPlayerControlSetToPlayer17EPlayerSelectTypebP11TControlleri) extern void uvria_GC_SelectPlayerControlSetToPlayer(int tipo,bool imediato,uvria_ControlePartida_3 *controle,int numero);
UVRIA_JOGO(XNET_iLinkNumber) extern int uvria_XNET_iLinkNumber;
UVRIA_JOGO(_Z12REWIND_Resetv) extern void uvria_REWIND_Reset(void);
static void uvria_escala_treino_3(int lado)
{
    uvria_tGame.times[lado].elenco[0].fora=0;uvria_AtletaEx_3 *g=uvria_tGame.jogadores[lado][0];g->estado=4;g->trava=0;uvria_CPlayer_SetStateStand(g,false);
    int i=1;for(;i<=uvria_EX_tInfo.roteiro->quantos[lado];i++){uvria_tGame.times[lado].elenco[i].fora=0;
        uvria_AtletaEx_3 *j=uvria_tGame.jogadores[lado][i];j->trava=0;j->estado=0;}
    for(;i<11;i++)uvria_CGameLoop_ExcludePlayer(uvria_tGame.jogadores[lado][i],false);
}
static void uvria_posicoes_treino_3(int lado)
{
    for(int i=0;i<uvria_EX_tInfo.roteiro->quantos[lado];i++){
        uvria_AtletaEx_3 *j=uvria_tGame.jogadores[lado][i+1];uvria_TPoint p=uvria_EX_tInfo.roteiro->pos[lado][i];
        uvria_CPlayer_SetPos(j,p.x,p.y,j->posicao.z);int rot=uvria_CPlayer_GetRotPoint(j,(uvria_TPoint){0,0x1b8000});
        uvria_CPlayer_SetRotExplicit(j,rot);uvria_CPlayer_SetRot(j,j->rot,false);j->espera=600;j->modo_mov=4;
        j->anterior=(uvria_TPoint){j->posicao.x,j->posicao.y};uvria_CPlayer_SetStateStand(j,false);
    }
}
static void uvria_bola_inicial_ex_3(void)
{
    int lado=uvria_EX_tInfo.roteiro->dono;
    if((unsigned)lado<2){uvria_AtletaEx_3 *j=uvria_tGame.jogadores[lado][1];
        uvria_TPoint p=uvria_XMATH_PointProject((uvria_TPoint){j->posicao.x,j->posicao.y},j->rot,0x4000);
        uvria_cBall.posicao.x=p.x;uvria_cBall.posicao.y=p.y;uvria_tGame.jogadores[lado][1]->cabeca=1;uvria_tGame.jogadores[lado][1]->queda=6;
        uvria_EX_tInfo.lado=lado;uvria_EX_tInfo.numero=1;
    }else if(lado==2){uvria_cBall.posicao.x=0;uvria_cBall.posicao.y=0;}
}
/* _Z13EX_Initialisev @0031b1d8
*/
void uvria_EX_Initialise(void)
{
    for(int i=0;i<2;i++){uvria_AtletaEx_3 *g=uvria_tGame.jogadores[i][0];uvria_CPlayer_SetPos(g,0,i?0x1b0000:-0x1b0000,g->posicao.z);}
    uvria_escala_treino_3(0);uvria_escala_treino_3(1);uvria_CPUAI_SetDifficulty(1,0,0);uvria_AITEAM_ResetTeamAI(0);uvria_AITEAM_ResetTeamAI(1);
    uvria_GL_ResetPlayers(true);uvria_posicoes_treino_3(0);uvria_posicoes_treino_3(1);uvria_GL_NewPlayMode(17,0,false);uvria_tGame.lado=0;uvria_tGame.reinicia=0;
    uvria_tGame.acao=11;uvria_tGame.reinicio=NULL;uvria_CPlayerManager_ResetSprintRate();uvria_CBall_Stop(&uvria_cBall);uvria_cBall.posicao.z=0;uvria_bola_inicial_ex_3();
    uvria_GC_SelectPlayerControlSetToPlayer(2,true,uvria_tGame.controle,1);if(uvria_EX_tInfo.roteiro->inicio)uvria_EX_tInfo.roteiro->inicio();
    static const int modos[5]={4,8,2,3,5};unsigned qual=(unsigned)uvria_EX_tInfo.roteiro->bola_parada-1;
    if(qual<5){uvria_EX_NewSetPiece(modos[qual]);uvria_GL_NewPlayMode(17,0,false);}
    uvria_EX_tInfo.restante=(unsigned)uvria_EX_tInfo.roteiro->duracao*60;uvria_CPlayerManager_LookAtBallAll(true);uvria_EX_tInfo.fase=2;
    uvria_tGame.link[uvria_XNET_iLinkNumber].marca=0;uvria_REWIND_Reset();
}

UVRIA_JOGO(_Z24EX_ProcessInProgressCorev) extern void uvria_EX_ProcessInProgressCore(void);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_AtletaEx_3 *j);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN7CPlayer21NewPlayerStateDataNISEiiii) extern void uvria_CPlayer_NewPlayerStateDataNIS(uvria_AtletaEx_3 *j,int grupo,int variante,int a,int b);
static void uvria_animacao_final_ex_3(int grupo)
{
    if(uvria_tGame.fase!=17)uvria_GL_NewPlayMode(17,0,false);
    if(uvria_tGame.tempo<90)for(int i=0;i<11;i++){
        uvria_AtletaEx_3 *j=uvria_tGame.jogadores[0][i];if(!j->trava&&uvria_PLY_ACT_OK(j))
            uvria_CPlayer_NewPlayerStateDataNIS(j,grupo,uvria_XSYS_Random(3),0,0);
    }
}
static bool uvria_atingiu_meta_ex_3(void)
{
    if(uvria_EX_tInfo.completou)return true;uint32_t e=uvria_EX_tInfo.etapas;
    if(!(e&255)||!(e&0xff00)||!(e&0xff0000)||!(e>>24))return false;
    if(uvria_EX_tInfo.progresso<(int)((unsigned)uvria_EX_tInfo.roteiro->meta-1))return false;
    if(uvria_EX_tInfo.roteiro->criterio==1)return uvria_EX_tInfo.passes==uvria_EX_tInfo.roteiro->alvo;
    return uvria_EX_tInfo.roteiro->criterio==2&&uvria_tGame.fase==1&&uvria_tGame.etapa==2&&!uvria_tGame.bloqueio&&uvria_tGame.tempo>=16;
}
static void uvria_monitora_ex_3(void)
{
    uvria_EX_ProcessInProgressCore();
    if(!uvria_tGame.posse&&!uvria_tGame.lado&&uvria_tGame.numero!=uvria_EX_tInfo.numero&&uvria_EX_tInfo.quadros>0){
        uvria_EX_tInfo.lado=0;uvria_EX_tInfo.numero=uvria_tGame.numero;uvria_EX_tInfo.passes=(uint16_t)uvria_EX_tInfo.passes+1;}
    if(uvria_EX_tInfo.roteiro->quantos[0]==1&&uvria_tGame.goleiro[0]->trava){
        if(uvria_tGame.toque)uvria_tGame.toque=0;if(uvria_tGame.parada_a)uvria_tGame.parada_a=0;if(uvria_tGame.parada_b)uvria_tGame.parada_b=0;}
    if(uvria_atingiu_meta_ex_3()){uvria_EX_tInfo.fase=6;uvria_EX_tInfo.progresso=uvria_EX_tInfo.roteiro->meta;uvria_GL_NewPlayMode(17,0,false);}
    if(uvria_EX_tInfo.falhou||(uvria_EX_tInfo.fase==4&&uvria_tGame.fase!=1&&uvria_tGame.tempo>30))uvria_EX_tInfo.fase=5;
    if(uvria_EX_tInfo.roteiro->duracao){uvria_EX_tInfo.restante=(unsigned)uvria_EX_tInfo.restante-1;if(!uvria_EX_tInfo.restante)uvria_EX_tInfo.fase=5;}
}
/* _Z10EX_Processv @0031c0d4
*/
void uvria_EX_Process(void)
{
    int antes=uvria_EX_tInfo.fase;switch(antes){
    case 0:return;
    case 1:uvria_EX_Initialise();break;
    case 2:if(uvria_tGame.tempo>30)uvria_tGame.tempo=30;break;
    case 3:uvria_EX_ProcessInProgressCore();if(uvria_tGame.fase==1)uvria_EX_tInfo.fase=4;else if(uvria_tGame.etapa==1&&uvria_tGame.tempo>450)uvria_tGame.tempo=450;break;
    case 4:uvria_monitora_ex_3();break;
    case 5:uvria_animacao_final_ex_3(3);break;case 6:uvria_animacao_final_ex_3(2);break;
    }
    uvria_EX_tInfo.quadros=antes==uvria_EX_tInfo.fase?(int)((unsigned)uvria_EX_tInfo.quadros+1):0;
}
