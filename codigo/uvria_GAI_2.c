/* IA geral de campo e do goleiro. */
#include "uvria_CPlayer.h"

typedef struct {
    int16_t rot_destino;uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c-0x10],equipe,numero,desconhecido_2e[2];int32_t estado;
    uint8_t desconhecido_34[0x68-0x34],cabeca_presa,desconhecido_69[0xd0-0x69];
    uint32_t distancia_bola;
    uint8_t desconhecido_d4[4];
    int32_t estado_ia;
    uint8_t desconhecido_dc[0x114-0xdc + UVRIA_PONTEIROS(1)];
    uvria_TPoint destino;
    uint8_t desconhecido_11c[4];int32_t ritmo;
    uint8_t desconhecido_124[8];int32_t acao;
    int8_t espera_acao;uint8_t desconhecido_131[3];uint16_t rot_chute;
    uint8_t desconhecido_136[0x15c-0x136];
    uvria_TPoint3D chute;
} uvria_JogadorGAI_2;
UVRIA_LAYOUT32(uvria_JogadorGAI_2,estado,0x30);
UVRIA_LAYOUT32(uvria_JogadorGAI_2,cabeca_presa,0x68);
UVRIA_LAYOUT32(uvria_JogadorGAI_2,estado_ia,0xd8);
UVRIA_LAYOUT32(uvria_JogadorGAI_2,ritmo,0x120);
UVRIA_LAYOUT32(uvria_JogadorGAI_2,chute,0x15c);

typedef struct {
    uint8_t desconhecido_0[0xc];uvria_JogadorGAI_2 *jogador;
    uint8_t desconhecido_10[0x51-0x10],solicita_acao;
} uvria_ControleGAI_2;
UVRIA_LAYOUT32(uvria_ControleGAI_2,solicita_acao,0x51);
typedef struct {
    uint8_t desconhecido_0[2],forca_carga,desconhecido_3;
    uvria_ControleGAI_2 *lista[6]; int32_t individual;
} uvria_EquipeGAI_2;
UVRIA_TAMANHO32(uvria_EquipeGAI_2,0x20);
typedef struct {
    uint8_t ativa, desconhecido_1[0x27 + UVRIA_PONTEIROS(1)];
} uvria_CorridaGAI_2;
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorGAI_2 *jogadores[2][11];uvria_JogadorGAI_2 *goleiro[2];
    uint8_t desconhecido_74[0x89bc-0x74 + UVRIA_PONTEIROS(54)];
    uvria_EquipeGAI_2 equipes[2];
    uint8_t desconhecido_89fc[4];
    int32_t fase,subfase;
    uint8_t desconhecido_8a08[0x30];
    int32_t tempo_cena,cobrador,time_reinicio;
    uint8_t desconhecido_8a44[0x24];
    int32_t time_reacao;
    uint8_t desconhecido_8a6c[0x10];
    int32_t time_antecipado;
    uint8_t desconhecido_8a80[0x2c], restrito, desconhecido_8aad[0x8c3c-0x8aad + UVRIA_PONTEIROS(2)];
    uvria_JogadorGAI_2 *proximo[2];
    uint8_t desconhecido_8c44[0x9c + UVRIA_PONTEIROS(4)];
    int32_t adversario[2];
    uint8_t desconhecido_8ce8[8];int32_t tempo_bola[2];
    uint8_t desconhecido_8cf8[8];int32_t time_bola;
    uint8_t desconhecido_8d04[0x8ed4-0x8d04 + UVRIA_PONTEIROS(1)];uvria_CorridaGAI_2 corrida[2];
    uint8_t desconhecido_8f24[0x9430-0x8f24 + UVRIA_PONTEIROS(1)], modo_goleiro;
} uvria_GameGAI_2;
UVRIA_LAYOUT32(uvria_GameGAI_2,goleiro,0x6c);
UVRIA_LAYOUT32(uvria_GameGAI_2,equipes,0x89bc);
UVRIA_LAYOUT32(uvria_GameGAI_2,time_reacao,0x8a68);
UVRIA_LAYOUT32(uvria_GameGAI_2,time_antecipado,0x8a7c);
UVRIA_LAYOUT32(uvria_GameGAI_2,proximo,0x8c3c);
UVRIA_LAYOUT32(uvria_GameGAI_2,adversario,0x8ce0);
UVRIA_LAYOUT32(uvria_GameGAI_2,tempo_bola,0x8cf0);
UVRIA_LAYOUT32(uvria_GameGAI_2,time_bola,0x8d00);
UVRIA_LAYOUT32(uvria_GameGAI_2,corrida,0x8ed4);
UVRIA_LAYOUT32(uvria_GameGAI_2,modo_goleiro,0x9430);
typedef struct {
    uvria_TPoint3D posicao;
    uint8_t desconhecido_c[4];
    int32_t velocidade_y;
    uint8_t desconhecido_14[0x10];
    int32_t velocidade;
    uint8_t desconhecido_28[0xd8-0x28];
    uvria_TPoint futura;
    uint32_t tempo_futuro;
} uvria_BolaGAI_2;
UVRIA_LAYOUT32(uvria_BolaGAI_2,futura,0xd8);
typedef struct {uint8_t desconhecido_0;} uvria_BolaProjGAI_2;

UVRIA_JOGO(tGame) extern uvria_GameGAI_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGAI_2 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_BolaProjGAI_2 uvria_cBallProj;
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_JogadorGAI_2 *este,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(const uvria_JogadorGAI_2 *este,uvria_TPoint3D ponto);
UVRIA_JOGO(_ZN7CPlayer10GetRotBallEv) extern int uvria_CPlayer_GetRotBall(const uvria_JogadorGAI_2 *este);
UVRIA_JOGO(_ZN7CPlayer13GetActionTimeEv) extern int uvria_CPlayer_GetActionTime(uvria_JogadorGAI_2 *este);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
UVRIA_JOGO(_Z22GA_SetAnimGKSaveDirectP7CPlayer8TPoint3DiiP12TActionSetupi) extern bool uvria_GA_SetAnimGKSaveDirect(uvria_JogadorGAI_2 *este,uvria_TPoint3D ponto,int a,int b,uvria_TActionSetup *preparo,int c);
UVRIA_JOGO(_Z14GAI_GKSetStateP7CPlayer14TPlayerAIState) extern void uvria_GAI_GKSetState(uvria_JogadorGAI_2 *jogador,int estado);
UVRIA_JOGO(_ZN7CPlayer15ActionTendSetupEP12TActionSetup7EACTION) extern void uvria_CPlayer_ActionTendSetup(uvria_JogadorGAI_2 *este,uvria_TActionSetup *preparo,int tipo);
UVRIA_JOGO(_Z21GAI_GKCheckChargeVarsiPiS_S_S_S_) extern void uvria_GAI_GKCheckChargeVars(int time,int *a,int *b,int *c,int *d,int *e);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_ZN7CPlayer29AttributeInterpolate_InternalE15EPlayerStatTypeiiiii) extern int uvria_CPlayer_AttributeInterpolate_Internal(uvria_JogadorGAI_2 *este,int tipo,int a,int b,int c,int d,int e);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_JogadorGAI_2 *este,uvria_TPoint destino);
UVRIA_JOGO(_ZN7CPlayer19SetAnimFromStateGenEiii) extern void uvria_CPlayer_SetAnimFromStateGen(uvria_JogadorGAI_2 *este,int a,int b,int c);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(uvria_JogadorGAI_2 *este,int rot,bool a);
UVRIA_JOGO(_ZN7CPlayer13SetStateStandEb) extern void uvria_CPlayer_SetStateStand(uvria_JogadorGAI_2 *este,bool a);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(uvria_JogadorGAI_2 *este,int urgencia);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int a,int b);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_BolaProjGAI_2 *este,uvria_TPoint3D *ponto,int tempo);
UVRIA_JOGO(_ZN9CBallProj10GetTimePosEP6TPointi) extern void uvria_CBallProj_GetTimePos(uvria_BolaProjGAI_2 *este,uvria_TPoint *ponto,int tempo);
UVRIA_JOGO(_ZN7CPlayer11SetReactionEiii) extern void uvria_CPlayer_SetReaction(uvria_JogadorGAI_2 *este,int a,int b,int c);
UVRIA_JOGO(_Z21GC_PlayerIsControlledii) extern uvria_ControleGAI_2 *uvria_GC_PlayerIsControlled(int t,int j);
UVRIA_JOGO(_Z24ACT_TackleSetPlayerStateP7CPlayeriii7EACTIONP12TActionSetup) extern bool uvria_ACT_TackleSetPlayerState(uvria_JogadorGAI_2 *este,int estado,int a,int tempo,int acao,uvria_TActionSetup *preparo);
UVRIA_JOGO(_Z18ACT_ClearanceSetupP11TControllerP7CPlayerP8TPoint3Di) extern void uvria_ACT_ClearanceSetup(uvria_ControleGAI_2 *controle,uvria_JogadorGAI_2 *este,uvria_TPoint3D *origem,int rot);
UVRIA_JOGO(_ZN7CPlayer20NewPlayerStateXFKickE8TPoint3DiiP12TActionSetupii) extern int uvria_CPlayer_NewPlayerStateXFKick(uvria_JogadorGAI_2 *este,uvria_TPoint3D passo,int ritmo,int tipo,uvria_TActionSetup *preparo,int a,int b);
UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_JogadorGAI_2 *jogador);
UVRIA_JOGO(_Z15GAI_GKCheckSavei) extern bool uvria_GAI_GKCheckSave(int time);
static int soma_gai(int a,int b){return (int32_t)((uint32_t)a+b);}
static int dif_gai(int a,int b){return (int32_t)((uint32_t)a-b);}
static int mult_gai(int a,int b){return (int32_t)((uint32_t)a*b);}
static int abs_gai(int a){return a<0?dif_gai(0,a):a;}
static int dif_rot_gai(int a,int b){return (int)(((uint32_t)a+0x2000-b)&0x3fff)-0x2000;}
static int raiz_gai(int a){return a>=0?(int)sqrt((double)(float)a):0;}
static int dist_gai(uvria_JogadorGAI_2 *j)
{
    int dx=dif_gai(j->destino.x,j->posicao.x)/256,dy=dif_gai(j->destino.y,j->posicao.y)/256;
    return raiz_gai(soma_gai(mult_gai(dx,dx),mult_gai(dy,dy)));
}

/* _Z19GAI_NeedToAvoidBallii @002a21e8
*/
bool uvria_GAI_NeedToAvoidBall(int time,int modo)
{
    int fase=uvria_tGame.fase;
    uvria_ControleGAI_2 *c=uvria_tGame.equipes[time].lista[0];
    if(modo || (c && c->jogador->ritmo<uvria_tGame.equipes[1-time].lista[0]->jogador->ritmo)) {
        if(fase==1) {
            if (uvria_tGame.jogadores[time][uvria_tGame.cobrador]->cabeca_presa || c->jogador->ritmo<60) return true;
            if (uvria_tGame.corrida[time].ativa && uvria_tGame.time_reinicio==time) return true;
        }
    }
    return uvria_tGame.subfase>0 && (fase==2 || fase==3 || fase==4 || fase==7);
}

/* _Z21GAI_GKCheckAnticipatei @0029ddd8
 * Velocidades válidas de chute têm magnitude muito menor que sqrt(INT32_MAX); fallback NaN não é do domínio.
*/
int uvria_GAI_GKCheckAnticipate(int time)
{
    int lado=2*time-1,adv=1-time;
    if(mult_gai(uvria_cBall.posicao.y,lado)<0xf8000) return 0;
    uvria_JogadorGAI_2 *g=uvria_tGame.goleiro[time],*j=uvria_tGame.jogadores[adv][uvria_tGame.adversario[adv]];
    int x=uvria_cBall.posicao.x;
    if(uvria_tGame.modo_goleiro || uvria_tGame.time_antecipado==time || abs_gai(x)>0xb0000) return 0;
    if(x>0x20000)x=0x20000;else if(x<-0x20000)x=-0x20000;
    int a=uvria_CPlayer_GetRotPoint(j,(uvria_TPoint){x,lado*0x1b8000});
    if(abs_gai(dif_rot_gai(j->rot_chute,a))>0x800 || (uint32_t)(j->acao-1)>=3 || j->espera_acao!=1 || uvria_CPlayer_GetActionTime(j)>g->ritmo) return 0;
    int d=raiz_gai(soma_gai(soma_gai(mult_gai(j->chute.x,j->chute.x),mult_gai(j->chute.y,j->chute.y)),mult_gai(j->chute.z,j->chute.z)));
    uint32_t limite=d<0x3e94?0x2b05c:(uint32_t)d*11;
    if(g->distancia_bola>=limite)return 0;
    int r=uvria_XSYS_Random(0x18000);
    uvria_TPoint p=uvria_XMATH_PointProject((uvria_TPoint){g->posicao.x,g->posicao.y},g->rot+0x1000,r-0xc000);
    int altura=uvria_XSYS_Random(100)>75?uvria_XSYS_Random(0x10000):0;
    uvria_TActionSetup preparo;
    if(uvria_GA_SetAnimGKSaveDirect(g,(uvria_TPoint3D){p.x,p.y,altura},1,0,&preparo,0)!=1) return 0;
    uvria_GAI_GKSetState(g,0x65);uvria_CPlayer_ActionTendSetup(g,&preparo,0xb);return 1;
}

/* _Z17GAI_GKCheckChargei @0029f0c0
 * Os quadrados do deslocamento /256 cabem em int nas dimensões válidas do campo; a divisão por velocidade só ocorre com bola em movimento.
*/
int uvria_GAI_GKCheckCharge(int time)
{
    int a=0,b=0,c=0,d=0,e=0;
    if(uvria_tGame.restrito)return 0;
    uvria_JogadorGAI_2 *g=uvria_tGame.goleiro[time];
    uvria_GAI_GKCheckChargeVars(time,&a,&b,&c,&d,&e);
    int v=uvria_cBall.velocidade;
    if(!uvria_tGame.equipes[time].forca_carga) {
        if(b && g->ritmo<dif_gai(uvria_tGame.tempo_bola[1-time],5)) {
            if(g->estado_ia==0x67)return 1;
            int f=uvria_XMATH_InterpolateClamp(dist_gai(g)*256,0x10000,0x50000,0x400,0x200);
            int h=uvria_CPlayer_AttributeInterpolate_Internal(g,12,0x200,0x400,-1,-1,-1);
            if(uvria_XSYS_Random(0x400-mult_gai(f,h)/1024)>31)return 1;
            uvria_GAI_GKSetState(g,0x67);return 1;
        }
        if(!d && !c) {
            if(a) {
                int limite=dif_gai(0x1b8000,abs_gai(uvria_cBall.posicao.y))/abs_gai(uvria_cBall.velocidade_y);
                if(uvria_tGame.tempo_bola[uvria_tGame.time_bola]<=limite || v>0x14db) return 1;
                uvria_GAI_GKSetState(g,0x67);return 1;
            }
            if(((uint32_t)g->estado_ia&~1u)==0x66)return 1;
            if(!e) {uvria_GAI_GKSetState(g,100);return 0;}
            uvria_GAI_GKSetState(g,0x66);return 1;
        }
    }
    uvria_GAI_GKSetState(g,0x67);return 1;
}

/* _Z18GAI_SideStepToDestP7CPlayer6TPoint @0029fadc
*/
void uvria_GAI_SideStepToDest(uvria_JogadorGAI_2 *este,uvria_TPoint destino)
{
    int y=este->posicao.y;
    if(abs_gai(dif_gai(destino.x,este->posicao.x))<=0x2000)uvria_CPlayer_SetStateStand(este,false);
    else {
        int r=uvria_CPlayer_GetRotPoint(este,destino);
        uvria_CPlayer_SetMoveDest_ponto(este,destino);
        if(este->estado==0) {
            este->estado=3;uvria_CPlayer_SetAnimFromStateGen(este,r,8,0);
            uvria_CPlayer_SetRot(este,este->equipe?0:0x2000,false);
        }
    }
    int d=uvria_XMATH_Clamp(dif_gai(destino.y,y),-0x400,0x400);
    este->posicao.y=soma_gai(este->posicao.y,d);
    uvria_CPlayer_SetUrgency(este,0x800);
}

/* _Z20GAI_GKCheckReactionsi @0029d454
*/
void uvria_GAI_GKCheckReactions(int time)
{
    uvria_JogadorGAI_2 *g=uvria_tGame.jogadores[time][0];uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,15);
    int lado=2*time-1,sinal=p.x>g->posicao.x?lado:-lado,tipo;
    if(uvria_tGame.fase==1 && uvria_tGame.subfase==1) {
        if(g->estado==15 || p.z<0x15556 || mult_gai(p.y,lado)<=0x1b8000 || g->estado==16 || g->acao)return;
        tipo=abs_gai(dif_gai(p.x,g->posicao.x))<0x10000;
    } else {
        if(uvria_tGame.fase!=2 || uvria_tGame.subfase!=0 || uvria_tGame.tempo_cena>29 || uvria_tGame.time_reacao!=1-time || uvria_cBall.posicao.z>0x1d554 || abs_gai(p.x)>=0x40000 || abs_gai(dif_rot_gai(g->rot,time*0x2000+0x2000))>=0x1000)return;
        tipo=2;
    }
    uvria_CPlayer_SetReaction(g,9,tipo,sinal);
}

/* _Z21GAI_GKGetSafePositioniiP6TPoint @0029e050
 * O ponto local e o ponto de saída do chamador são objetos distintos.
*/
uvria_TPoint uvria_GAI_GKGetSafePosition(int time,int distancia,uvria_TPoint *referencia)
{
    uvria_TPoint p;
    uint32_t t=uvria_cBall.tempo_futuro;
    if((t-60)/4<=64)uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,60);
    else if(t-15<=304)p=uvria_cBall.futura;
    else uvria_CBallProj_GetTimePos(&uvria_cBallProj,&p,15);
    int y=time*0x370000-0x1b8000;
    int r1=uvria_XMATH_ArcTan(dif_gai(p.y,y),dif_gai(-0x20000,p.x));
    int r2=uvria_XMATH_ArcTan(dif_gai(p.y,y),dif_gai(0x20000,p.x));
    int meio=(r2+dif_rot_gai(r1,r2)/2)*2&0x7ffe;
    float a=(float)meio*3.14159274f*6.103515625e-05f;
    int seno=(int)((double)sinf(a)*16384.0),cosseno=(int)((double)cosf(a)*16384.0);
    int delta=mult_gai(dif_gai(y,p.y),30)/(-cosseno|1);
    int x=uvria_XMATH_Clamp(soma_gai(p.x,mult_gai(delta,seno)/32),-0x20000,0x20000);
    uvria_TPoint ref={x,y};
    int d=uvria_XMATH_Distance(&p,&ref);
    int f=d>2*distancia?mult_gai(distancia,1024)/d:0x200;
    uvria_TPoint r={soma_gai(x,mult_gai(f,dif_gai(p.x,x))/1024),soma_gai(y,mult_gai(f,dif_gai(p.y,y))/1024)};
    if(referencia)*referencia=ref;
    return r;
}

/* _Z22GAI_GKCheckSlideTacklei @002a07dc
 * O quadrado negativo só ocorreria com deslocamentos fora do campo; divisor 256 garante limite seguro no jogo.
*/
int uvria_GAI_GKCheckSlideTackle(int time)
{
    uvria_JogadorGAI_2 *g=uvria_tGame.goleiro[time];
    if(abs_gai(g->destino.x)<=0xa8000 && mult_gai(g->destino.y,1-2*time)<=-0x130000)return 0;
    if(uvria_GC_PlayerIsControlled(time,0)) return 0;
    int adv=1-time;
    uvria_JogadorGAI_2 *j=uvria_tGame.jogadores[adv][uvria_tGame.adversario[adv]];
    int rot=uvria_CPlayer_GetRotPoint_3d(g,uvria_cBall.posicao);
    if(dist_gai(g)>64)return 0;
    int r=uvria_CPlayer_GetRotBall(j);
    if(abs_gai(dif_rot_gai(rot,r))<0x800 && g->distancia_bola>j->distancia_bola)return 0;
    uvria_TActionSetup preparo;
    if(uvria_ACT_TackleSetPlayerState(g,9,0,8,9,&preparo)!=1)return 0;
    uvria_GAI_GKSetState(g,100);return 1;
}

/* _Z20GAI_GKSetupClearancei @002a0994
*/
void uvria_GAI_GKSetupClearance(int time)
{
    uvria_JogadorGAI_2 *g=uvria_tGame.goleiro[time],*j=uvria_tGame.proximo[1-time];
    int r=-1;
    if(j->distancia_bola<0x40000) {
        r=uvria_CPlayer_GetRotPoint(g,(uvria_TPoint){j->posicao.x,j->posicao.y});
        int d=dif_rot_gai(g->rot,r);
        if(abs_gai(d)<0x555) r=soma_gai(r,d<=0?-0x555:0x555);
        else r=g->rot+uvria_XSYS_Random(0x800)-0x400;
    }
    uvria_TPoint3D p;uvria_TActionSetup preparo;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,12);
    uvria_ACT_ClearanceSetup(0,g,&p,r);
    if(uvria_CPlayer_NewPlayerStateXFKick(g,g->chute,g->ritmo,5,&preparo,-1,-1)==1) uvria_CPlayer_ActionTendSetup(g,&preparo,5);
}

/* _Z18GAI_GKCheckActionsi @0029dc9c
*/
int uvria_GAI_GKCheckActions(int time)
{
    uvria_JogadorGAI_2 *g=uvria_tGame.goleiro[time];int estado=g->estado_ia;
    uvria_ControleGAI_2 *c=uvria_GC_PlayerIsControlled(time,0);
    if(uvria_PLY_ACT_OK(g)!=1)return 0;
    if(!uvria_GAI_GKCheckAnticipate(time) && uvria_GAI_GKCheckSave(time))return 1;
    if(uvria_GAI_GKCheckSlideTackle(time))return 1;
    if(c && !uvria_tGame.modo_goleiro && !c->solicita_acao)return 0;
    if(uvria_tGame.modo_goleiro && (uvria_tGame.fase!=1 || uvria_tGame.tempo_cena<60))return 0;
    int novo=uvria_tGame.goleiro[time]->estado_ia;
    if((uint32_t)(novo-100)<4 && novo!=101) {
        uvria_GAI_GKCheckCharge(time);novo=uvria_tGame.goleiro[time]->estado_ia;
    }
    return estado!=novo;
}
