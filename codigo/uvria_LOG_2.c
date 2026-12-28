/* Organização e execução de bolas paradas. */
#include "uvria_CPlayer.h"
#include "uvria_CMatchSetup.h"

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c-0x10], equipe, numero;
    bool trava_estado;
    uint8_t desconhecido_2f;
    int32_t estado;
    uint8_t desconhecido_34[0x58-0x34];
    uvria_TPoint destino;
    uint8_t desconhecido_60[0x102-0x60 + UVRIA_PONTEIROS(1)];
    uint16_t comprimento_passo;
    uint8_t pe;
    uint8_t desconhecido_105[0x134-0x105];
    uint16_t rot_acao;
    uint8_t desconhecido_136[0x174-0x136];
} uvria_CPlayer_LOG_2;
UVRIA_LAYOUT32(uvria_CPlayer_LOG_2,destino,0x58);
UVRIA_LAYOUT32(uvria_CPlayer_LOG_2,comprimento_passo,0x102);
UVRIA_LAYOUT32(uvria_CPlayer_LOG_2,rot_acao,0x134);
UVRIA_TAMANHO32(uvria_CPlayer_LOG_2,0x174);

typedef struct {
    uint8_t desconhecido_0[0xc];
    uvria_CPlayer_LOG_2 *jogador;
    int8_t numero;
} uvria_Controle_LOG_2;
UVRIA_LAYOUT32(uvria_Controle_LOG_2,numero,0x10);
typedef struct {
    uint8_t desconhecido_0,total,desconhecido_2[2];
    uvria_Controle_LOG_2 *lista[6]; int32_t individual;
} uvria_ControlesTime_LOG_2;
UVRIA_TAMANHO32(uvria_ControlesTime_LOG_2,32);

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer_LOG_2 *escalacao[2][11];
    uint8_t desconhecido_6c[0x89bc-0x6c + UVRIA_PONTEIROS(56)];
    uvria_ControlesTime_LOG_2 controles[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase,subfase,motivo;
    uvria_TPoint ponto_falta;
    uint8_t desconhecido_8a14[8];
    int32_t etapa;
    uint8_t desconhecido_8a20[0x8a38-0x8a20];
    int32_t passo_fase,cobrador,time;
    uint8_t desconhecido_8a44[0x8a7c-0x8a44];
    int32_t time_cobranca;
    uint8_t desconhecido_8a80, ultimo_cobrador;
    uint8_t desconhecido_8a82[0x8a92-0x8a82];
    bool falta_direta;
    uint8_t desconhecido_8a93[0x8a9e - 0x8a93];
    bool flag_9e,flag_9f;
    uint8_t desconhecido_8aa0[3];
    bool flag_a3,flag_a4;
    uint8_t desconhecido_8aa5;
    bool flag_a6;
    uint8_t desconhecido_8aa7[0x8ad2-0x8aa7];
    uint8_t time_falta, desconhecido_8ad3, jogador_falta;
    uint8_t desconhecido_8ad5[3];
    uvria_TPoint ponto_retoma;
    uint8_t desconhecido_8ae0[8 + UVRIA_PONTEIROS(2)];
    bool flag_e8;
    uint8_t desconhecido_8ae9[0x8afd-0x8ae9];
    bool tocou;
    uint8_t jogador_tocou,time_tocou;
    int32_t rot_cobranca;
    uint8_t desconhecido_8b04[8];
    int32_t contador_chute;
    uint8_t desconhecido_8b10[0x10];
    int32_t distancias[2][11];
    uint8_t desconhecido_8b78[0x8ecc-0x8b78 + UVRIA_PONTEIROS(7)];
    uint16_t time_acao, tipo_acao,jogador_acao;
    uint8_t desconhecido_8ed2[0x9170-0x8ed2 + UVRIA_PONTEIROS(3)];
    int32_t contador_acao, bloqueio_toque;
} uvria_TGame_LOG_2;
UVRIA_LAYOUT32(uvria_TGame_LOG_2,controles,0x89bc);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,fase,0x8a00);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,etapa,0x8a1c);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,time,0x8a40);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,tocou,0x8afd);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,distancias,0x8b20);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,jogador_acao,0x8ed0);
UVRIA_LAYOUT32(uvria_TGame_LOG_2,bloqueio_toque,0x9174);

typedef struct { uvria_TPoint posicao; } uvria_CBall_LOG_2;
UVRIA_JOGO(tGame) extern uvria_TGame_LOG_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall_LOG_2 uvria_cBall;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rot,int distancia);

static int mult_log(int a,int b) { return (int32_t)((uint32_t)a*b); }
static int soma_log(int a,int b) { return (int32_t)((uint32_t)a+b); }
static int dif_log(int a,int b) { return (int32_t)((uint32_t)a-b); }
static int abs_log(int a) { return a<0?dif_log(0,a):a; }

/* _Z37LOG_SetPieceAIEnsureTeamMatesNotInWayb @002cc234
*/
void uvria_LOG_SetPieceAIEnsureTeamMatesNotInWay(bool destino)
{
    if ((uvria_tGame.fase!=4 && uvria_tGame.fase!=7) || (uvria_tGame.fase==4 && !uvria_tGame.falta_direta)) return;
    uvria_TPoint gol=uvria_G_vGoalPos[1-uvria_tGame.time];
    int rot=uvria_XMATH_ArcTan(dif_log(uvria_cBall.posicao.y,gol.y),dif_log(gol.x,uvria_cBall.posicao.x));
    for (int i=0;i<11;++i) {
        if (i==uvria_tGame.cobrador) continue;
        uvria_CPlayer_LOG_2 *j=uvria_tGame.escalacao[uvria_tGame.time][i];
        uvria_TPoint pos;
        uvria_TPoint *p;
        if (destino) p=&j->destino;
        else {
            /* O ARM só lê a posição nesse ramo, não quando usa o destino. */
            const volatile uvria_CPlayer_LOG_2 *atual=j;
            pos=(uvria_TPoint){atual->posicao.x,atual->posicao.y};
            p=&pos;
        }
        int d=uvria_XMATH_Distance(&uvria_cBall.posicao,p);
        if (d>0x50000) continue;
        int a=uvria_XMATH_ArcTan(dif_log(uvria_cBall.posicao.y,p->y),dif_log(p->x,uvria_cBall.posicao.x));
        int delta=(int)(((uint32_t)a-rot+0x2000u)&0x3fffu)-0x2000;
        if (abs_log(delta)<0x800) {
            uvria_TPoint q=uvria_XMATH_Project((a+(delta<0?-0x800:0x800))&0x3fff,d);
            p->x=soma_log(q.x,uvria_cBall.posicao.x);
            p->y=soma_log(q.y,uvria_cBall.posicao.y);
        }
    }
}

typedef struct {
    uint8_t desconhecido_0[0xc + UVRIA_PONTEIROS(2)];
    uint32_t flags;
    uint8_t desconhecido_10[0x24-0x10];
    int32_t desloc;
    uint8_t desconhecido_28[0x64-0x28 + UVRIA_PONTEIROS(2)];
    uint16_t rot_desloc;
    uint8_t desconhecido_66[0x84-0x66];
} uvria_AnimStart_LOG_2;
UVRIA_TAMANHO32(uvria_AnimStart_LOG_2,0x84);
UVRIA_LAYOUT32(uvria_AnimStart_LOG_2,rot_desloc,0x64);
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_AnimStart_LOG_2 *uvria_CAnimManager_s_tAnimData;

/* _Z29LOG_SetPieceGetPlayerStartPosP7CPlayerb @002c8ec0
 * A comparação entre a posição de gol global e a variável local nunca tem igualdade com objetos válidos.
*/
uvria_TPoint uvria_LOG_SetPieceGetPlayerStartPos(uvria_CPlayer_LOG_2 *jogador,bool cobranca)
{
    int rot;
    if (cobranca) rot=uvria_tGame.rot_cobranca&0x3fff;
    else {
        uvria_TPoint gol=uvria_G_vGoalPos[1-uvria_tGame.time];
        gol.y=soma_log(gol.y,uvria_tGame.time*0x80000-0x40000);
        rot=uvria_XMATH_ArcTan(dif_log(uvria_cBall.posicao.y,gol.y),dif_log(gol.x,uvria_cBall.posicao.x));
    }
    unsigned bit=(jogador->pe&0xfd)?8:7;
    unsigned lado=(uvria_CAnimManager_s_tAnimData[233].flags>>bit)&1u;
    uvria_AnimStart_LOG_2 *a=&uvria_CAnimManager_s_tAnimData[233+lado];
    float ang=(float)(((uint32_t)rot-a->rot_desloc)*2u&0x7ffe)*3.14159274f*0.00006103515625f;
    int d=mult_log(jogador->comprimento_passo,a->desloc)/1024;
    uvria_TPoint p={dif_log(uvria_cBall.posicao.x,mult_log((int)((double)sinf(ang)*16384.0),d)/32),soma_log(uvria_cBall.posicao.y,mult_log((int)((double)cosf(ang)*16384.0),d)/32)};
    if (p.x< -0x150000) p.x=-0x150000;
    else if (p.x>0x150000) p.x=0x150000;
    if (p.y< -0x1e0000) p.y=-0x1e0000;
    else if (p.y>0x1e0000) p.y=0x1e0000;
    return p;
}

UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador);

/* _Z24LOG_SetPieceCheckControlv @002c9cb8
*/
void uvria_LOG_SetPieceCheckControl(void)
{
    int time=uvria_tGame.time,i=uvria_tGame.cobrador;
    uvria_CPlayer_LOG_2 *j=uvria_tGame.escalacao[time][i];
    while (j->trava_estado) {
        i=uvria_CMatchSetup_ms_tInfo.modo==7?(i+10)%11:(i+8)%10+1;
        uvria_tGame.cobrador=i;
        j=uvria_tGame.escalacao[time][i];
    }
    uvria_ControlesTime_LOG_2 *c=&uvria_tGame.controles[time];
    for (int k=0;k<c->total;++k) {
        if (c->lista[k]->numero==i) { c->lista[k]->jogador=j;return; }
    }
    uvria_GC_SelectPlayerEnsurePlayerControlled(time,i);
}

UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_CPlayer_LOG_2 *jogador);
UVRIA_JOGO(_Z22GM_PlayerLimitDistanceP7CPlayeri) extern void uvria_GM_PlayerLimitDistance(uvria_CPlayer_LOG_2 *jogador,int distancia);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_CPlayer_LOG_2 *jogador,int x,int y,int z);
UVRIA_JOGO(_ZN7CPlayer4StopEi) extern void uvria_CPlayer_Stop(uvria_CPlayer_LOG_2 *jogador,int face);
UVRIA_JOGO(_ZN7CPlayer10SetPosDestEv) extern void uvria_CPlayer_SetPosDest(uvria_CPlayer_LOG_2 *este);
UVRIA_JOGO(_Z20GL_CalculateBackLinev) extern void uvria_GL_CalculateBackLine(void);
UVRIA_JOGO(_ZN14CPlayerManager12AvoidPlayersEv) extern void uvria_CPlayerManager_AvoidPlayers(void);

/* _Z37LOG_SetPieceForceOpponents10YardsAwaybb @002c8bcc
 * Raiz negativa só com transbordamento de coordenadas fora do campo.
*/
void uvria_LOG_SetPieceForceOpponents10YardsAway(bool longe,bool posiciona)
{
    int outro=1-uvria_tGame.time;
    for (int i=1;i<=10;++i) {
        uvria_CPlayer_LOG_2 *j=uvria_tGame.escalacao[outro][i];
        if (uvria_PLY_RUN_OK(j)!=1) continue;
        int x=dif_log(uvria_cBall.posicao.x,j->posicao.x)/256,y=dif_log(uvria_cBall.posicao.y,j->posicao.y)/256;
        double r=sqrt((double)(float)soma_log(mult_log(x,x),mult_log(y,y)));
        int d=(r==r?(int)r:0);
        d=(int32_t)((uint32_t)d<<8)>>8;
        if (d>=0x580) continue;
        if (uvria_tGame.distancias[outro][i-1]<0x50000) {
            uvria_GM_PlayerLimitDistance(j,0x50000);
            if (posiciona) uvria_CPlayer_SetPos(j,j->destino.x,j->destino.y,j->posicao.z);
        } else uvria_CPlayer_Stop(j,-1);
    }
    int limite=longe?0x50000:0x20000;
    int margem=limite+0x8000;
    for (int i=1;i<=10;++i) {
        int time=uvria_tGame.time;
        if (i==uvria_tGame.cobrador || uvria_tGame.distancias[time][i-1]>=margem) continue;
        uvria_CPlayer_LOG_2 *j=uvria_tGame.escalacao[time][i];
        if (uvria_PLY_RUN_OK(j)!=1) continue;
        if (uvria_tGame.distancias[uvria_tGame.time][i-1]<limite) {
            uvria_GM_PlayerLimitDistance(j,limite);
            if (posiciona) uvria_CPlayer_SetPosDest(j);
        } else uvria_CPlayer_Stop(j,-1);
    }
    uvria_GL_CalculateBackLine();
    uvria_CPlayerManager_AvoidPlayers();
}

UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo,int time,bool a);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int clip,int a,bool b);

/* _Z41LOG_SetPieceCheckPlayerAllowedToTouchBallv @002c9e60
 * Os endereços 0x2ca020-0x2ca034 só são atingidos se a variável local coincidir com o endereço de tGame, impossível em uma pilha válida.
*/
void uvria_LOG_SetPieceCheckPlayerAllowedToTouchBall(void)
{
    int modo=uvria_CMatchSetup_ms_tInfo.modo;
    if (modo==7 || modo==12) { uvria_tGame.tocou=false;return; }
    if (uvria_tGame.bloqueio_toque>1 || !uvria_tGame.tocou) return;
    int time=uvria_tGame.time;
    bool mesmo=time==uvria_tGame.time_tocou && uvria_tGame.cobrador==uvria_tGame.jogador_tocou;
    bool goleiro=uvria_tGame.motivo==2 && abs_log(uvria_cBall.posicao.x)<0xb0000 && mult_log(uvria_cBall.posicao.y,1-2*time)<=-0x128001;
    if (uvria_tGame.passo_fase>=16 && (mesmo || goleiro)) {
        if (uvria_GL_NewPlayMode(4,1-time,false)!=1) return;
        uvria_tGame.falta_direta=false;
        uvria_tGame.ponto_falta=uvria_cBall.posicao;
        uvria_tGame.ponto_retoma=uvria_tGame.ponto_falta;
        uvria_tGame.time_falta=(uint8_t)uvria_tGame.time;
        uvria_tGame.jogador_falta=uvria_tGame.ultimo_cobrador;
        uvria_tGame.flag_e8=uvria_tGame.flag_a3=uvria_tGame.flag_a4=uvria_tGame.flag_a6=false;
        uvria_tGame.time=1-uvria_tGame.time;
        uvria_COMM_PlayCommentary(2,0x46,-1,false);
    }
    if (uvria_tGame.time!=uvria_tGame.time_tocou || uvria_tGame.cobrador!=uvria_tGame.jogador_tocou) uvria_tGame.tocou=false;
}

typedef struct { uint8_t desconhecido_0[0x22 + UVRIA_PONTEIROS(2)]; uint16_t rot; uint8_t desconhecido_24[0x84-0x24 + UVRIA_PONTEIROS(2)]; } uvria_AnimKick_LOG_2;
UVRIA_JOGO(_Z33LOG_SetPiecePositionPlayerForKickb) extern void uvria_LOG_SetPiecePositionPlayerForKick(bool prepara);
UVRIA_JOGO(_Z25LOG_SetPieceTakeQuickKickv) extern bool uvria_LOG_SetPieceTakeQuickKick(void);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern uvria_AnimKick_LOG_2 *uvria_CPlayer_GetAnimData(uvria_CPlayer_LOG_2 *jogador);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_CPlayer_LOG_2 *este,int rot,bool b);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_CPlayer_LOG_2 *este);
UVRIA_JOGO(_Z18GL_NewPlayModeStep13EPlayModeStep) extern void uvria_GL_NewPlayModeStep(int etapa);
UVRIA_JOGO(_Z14GPA_KickFinishP11TControllerP7CPlayerii) extern void uvria_GPA_KickFinish(uvria_Controle_LOG_2 *controle,uvria_CPlayer_LOG_2 *jogador,int time,int numero);
UVRIA_JOGO(_ZN7CPlayer11ClearActionEv) extern void uvria_CPlayer_ClearAction(uvria_CPlayer_LOG_2 *este);

/* _Z20LOG_SetPieceKickBallv @002cb2cc
*/
bool uvria_LOG_SetPieceKickBall(void)
{
    int time=uvria_tGame.time,i=uvria_tGame.cobrador;
    uvria_ControlesTime_LOG_2 *c=&uvria_tGame.controles[time];
    uvria_Controle_LOG_2 *controle=c->lista[0];
    uvria_CPlayer_LOG_2 *j=uvria_tGame.escalacao[time][i];
    for (int k=0;k<c->total;++k) if (c->lista[k]->numero==i) controle=c->lista[k];
    uvria_LOG_SetPiecePositionPlayerForKick(false);
    switch (uvria_tGame.etapa) {
    case 0x14f0:
        uvria_LOG_SetPiecePositionPlayerForKick(true); break;
    case 10000:{
        uvria_AnimKick_LOG_2 *a=uvria_CPlayer_GetAnimData(j);
        uvria_CPlayer_SetRot(j,((unsigned)j->rot_acao-a->rot)&0x3fff,false);
        if (uvria_CPlayer_GetActionTime(j)<=1) uvria_GL_NewPlayModeStep(11000);
        break;
    }
    case 11000:
        uvria_GPA_KickFinish(controle,j,j->equipe,j->numero);
        uvria_tGame.contador_chute=0;
        uvria_tGame.ultimo_cobrador=(uint8_t)uvria_tGame.cobrador;
        uvria_tGame.contador_acao=0;
        uvria_tGame.jogador_acao=(uint16_t)uvria_tGame.cobrador;
        uvria_CPlayer_ClearAction(j);
        uvria_tGame.tocou=true;
        uvria_tGame.time_tocou=(uint8_t)uvria_tGame.time;
        uvria_tGame.jogador_tocou=(uint8_t)uvria_tGame.cobrador;
        uvria_tGame.time_cobranca=uvria_tGame.time;
        uvria_tGame.flag_9e=uvria_tGame.flag_9f=false;
        return true;
    case 20000: return uvria_LOG_SetPieceTakeQuickKick();
    default: uvria_GL_NewPlayModeStep(0x14f0); break;
    }
    return false;
}
