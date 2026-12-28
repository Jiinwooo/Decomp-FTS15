/* Atualização e reações coletivas dos jogadores em campo. */
#include "uvria_pontos.h"
typedef struct {
    int16_t rot_destino;uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[4];
    uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[0xe],fora,desconhecido_2f;
    int32_t estado;
    uint8_t desconhecido_34[4];
    int32_t animacao;
    uint8_t desconhecido_3c[0x62-0x3c];
    int16_t urgencia;
    int32_t rot_explicita;
    uint8_t desconhecido_68[0xd0-0x68];
    uint32_t distancia_bola;
    uint8_t desconhecido_d4[0x12c-0xd4 + UVRIA_PONTEIROS(1)];
    int32_t acao;
    int8_t espera_acao;
    uint8_t desconhecido_131[0x174-0x131];
} uvria_JogadorPM_2;
UVRIA_LAYOUT32(uvria_JogadorPM_2,estado,0x30);
UVRIA_LAYOUT32(uvria_JogadorPM_2,urgencia,0x62);
UVRIA_LAYOUT32(uvria_JogadorPM_2,rot_explicita,0x64);
UVRIA_LAYOUT32(uvria_JogadorPM_2,distancia_bola,0xd0);
UVRIA_TAMANHO32(uvria_JogadorPM_2,0x174);
typedef struct {uint8_t desconhecido_0[0x64 + UVRIA_PONTEIROS(4)];int16_t marcha;} uvria_AnimDataPM_2;
typedef struct {
    int32_t quadro,total;
    uint8_t desconhecido_8[0xc + UVRIA_PONTEIROS(3)];
    uvria_JogadorPM_2 *times[2][11];
    uint8_t desconhecido_6c[0x4a30-0x6c + UVRIA_PONTEIROS(16)];
    uvria_JogadorPM_2 jogadores[33];
    uint8_t desconhecido_7a24[0x8a00-0x7a24 + UVRIA_PONTEIROS(19)];
    int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x30];
    int32_t tempo;
    uint8_t desconhecido_8a3c[0x8ac4-0x8a3c];
    uvria_TPoint foco;
} uvria_GamePM_2;
UVRIA_LAYOUT32(uvria_GamePM_2,times,0x14);
UVRIA_LAYOUT32(uvria_GamePM_2,jogadores,0x4a30);
UVRIA_LAYOUT32(uvria_GamePM_2,foco,0x8ac4);
typedef struct {uvria_TPoint posicao;} uvria_BolaPM_2;
UVRIA_JOGO(tGame) extern uvria_GamePM_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaPM_2 uvria_cBall;
UVRIA_JOGO(_ZN14CPlayerManager13m_eFacingModeE) extern int32_t uvria_CPlayerManager_m_eFacingMode;
UVRIA_JOGO(_ZN12CAnimManager13GetActionTimeEii) extern int uvria_CAnimManager_GetActionTime(int animacao,int tipo);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_JogadorPM_2 *este,int urgencia);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_JogadorPM_2 *este,bool a);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_JogadorPM_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(uvria_JogadorPM_2 *este,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer14SetRotExplicitEi) extern void uvria_CPlayer_SetRotExplicit(uvria_JogadorPM_2 *este,int rot);
UVRIA_JOGO(_ZN7CPlayer10GetRotDestEv) extern int uvria_CPlayer_GetRotDest(const uvria_JogadorPM_2 *este);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int f);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_JogadorPM_2 *este,uvria_TPoint destino);
UVRIA_JOGO(_ZN7CPlayer7SetFaceEi) extern void uvria_CPlayer_SetFace(uvria_JogadorPM_2 *este,int rot);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_AnimDataPM_2 *uvria_CPlayer_GetAnimData(const uvria_JogadorPM_2 *este);
UVRIA_JOGO(_ZN7CPlayer12SetStateLocoEv) extern void uvria_CPlayer_SetStateLoco(uvria_JogadorPM_2 *este);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_JogadorPM_2 *este,int a,int b,int c);
UVRIA_JOGO(_ZN7CPlayer6UpdateEv) extern void uvria_CPlayer_Update(uvria_JogadorPM_2 *este);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);

/* _ZN14CPlayerManager14IsPlayerActionEi @002c7ce8
*/
bool uvria_CPlayerManager_IsPlayerAction(int tempo)
{
    for(int t=0;t<2;t++)for(int i=0;i<11;i++){
        uvria_JogadorPM_2 *j=uvria_tGame.times[t][i];
        uint32_t a=(uint32_t)j->acao;
        if(!j->espera_acao || (a<17 && ((1u<<a)&0x18300u)))continue;
        if((int32_t)((uint32_t)uvria_CAnimManager_GetActionTime(j->animacao,0)-j->espera_acao)>=tempo)return true;
    }
    return false;
}

/* _ZN14CPlayerManager17SetPlayersWalkingEb @002c74d8
*/
void uvria_CPlayerManager_SetPlayersWalking(bool anda)
{
    for(int t=0;t<2;t++)for(int i=0;i<11;i++)uvria_CPlayer_SetUrgency(uvria_tGame.times[t][i],anda?0:0x800);
}

/* _ZN14CPlayerManager13LookAtBallAllEb @002c78f0
 * O ponto temporário da pilha nunca coincide com o ponto global de foco.
*/
void uvria_CPlayerManager_LookAtBallAll(bool para)
{
    uvria_tGame.foco=uvria_cBall.posicao;
    for(int i=0;i<23;i++){
        uvria_JogadorPM_2 *j=&uvria_tGame.jogadores[i];
        if(j->fora)continue;
        if(para){j->velocidade=(uvria_TPoint3D){0,0,0};uvria_CPlayer_SetStateStand(j,false);j->posicao.z=0;}
        if(uvria_PLY_RUN_OK(j)==1){uvria_CPlayer_SetFace_ponto(j,uvria_tGame.foco);j->posicao.z=0;}
        if(para)uvria_CPlayer_SetRotExplicit(j,j->rot_explicita);
    }
}

/* _ZN14CPlayerManager17PlayersSlowToWalkEv @002c76bc
*/
void uvria_CPlayerManager_PlayersSlowToWalk(void)
{
    for(int t=0;t<2;t++)for(int i=0;i<11;i++){
        int limite=(i*0x1eef)%90+30;
        if(uvria_tGame.tempo>limite)continue;
        uvria_JogadorPM_2 *j=uvria_tGame.times[t][i];
        if(j->fora)continue;
        int rot=t*0x2000;
        if(j->rot_destino==-2) rot=uvria_CPlayer_GetRotDest(j);
        if((uint32_t)j->estado<7 && ((1u<<j->estado)&0x51)) {
            int f=uvria_XMATH_InterpolateClamp(uvria_tGame.tempo,limite/4,limite,0,0x100);
            int u=uvria_XMATH_InterpolateClamp(f,0,0x100,0,j->urgencia);
            uvria_CPlayer_SetUrgency(j,u);
            rot=uvria_GM_BlendAngle(j->rot,rot,f/2);
            uvria_TPoint p=uvria_XMATH_PointProject((uvria_TPoint){j->posicao.x,j->posicao.y},rot,0x50000);
            uvria_CPlayer_SetMoveDest_ponto(j,p);uvria_CPlayer_SetFace(j,rot);
            if(j->estado==4 && uvria_CPlayer_GetAnimData(j)->marcha)uvria_CPlayer_SetStateLoco(j);
        } else uvria_CPlayer_SetUrgency(j,0);
    }
}

/* _ZN14CPlayerManager15SetPlayersUpsetEii @002c7a10
*/
void uvria_CPlayerManager_SetPlayersUpset(int time,int tipo)
{
    (void)tipo;
    for(int i=0;i<11;i++) {
        uvria_JogadorPM_2 *j=uvria_tGame.times[time][i];
        if((j->distancia_bola>>16)<25)uvria_CPlayer_SetReaction(j,3,-1,0);
    }
}
/* _ZN14CPlayerManager13UpdatePlayersEv @002c71f8
*/
void uvria_CPlayerManager_UpdatePlayers(void)
{
    int f=uvria_tGame.fase,s=uvria_tGame.subfase;
    if(f==3)uvria_CPlayerManager_m_eFacingMode=2;
    else if(f<9 && s>0 && (f!=1||s!=2) && !uvria_NIS_Active(false))uvria_CPlayerManager_m_eFacingMode=1;
    else uvria_CPlayerManager_m_eFacingMode=0;
    for(int i=0;i<uvria_tGame.total;i++)uvria_CPlayer_Update(&uvria_tGame.jogadores[i]);
    if(uvria_NIS_Active(false))return;
    if((uvria_tGame.fase==7||uvria_tGame.fase==2)&&uvria_tGame.subfase==2)return;
    for(int i=0;i<22;i++){
        uvria_JogadorPM_2 *j=&uvria_tGame.jogadores[i];
        if(j->fora)continue;
        if(j->posicao.x<-0x150000)j->posicao.x=-0x150000;
        else if(j->posicao.x>0x150000)j->posicao.x=0x150000;
        if(j->posicao.y<-0x1e0000)j->posicao.y=-0x1e0000;
        else if(j->posicao.y>0x1e0000)j->posicao.y=0x1e0000;
    }
}
