/* Cálculos de espaço, trajetória e proximidade dos jogadores. */
#include "uvria_CBall.h"
#include "uvria_CPlayer.h"
typedef struct { uint8_t desconhecido_0[0x6e],situacao,fim[5]; } uvria_Escalado_gm;
typedef struct { uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer *jogadores[2][11];uint8_t desconhecido_6c[0x392c-0x6c + UVRIA_PONTEIROS(10)];uvria_Escalado_gm *s0;uint8_t desconhecido_3930[0x10f8-4 + UVRIA_PONTEIROS(2)];uvria_Escalado_gm *s1; } uvria_TGame_gm;
UVRIA_LAYOUT32(uvria_TGame_gm,s1,0x4a24);
UVRIA_JOGO(tGame) extern uvria_TGame_gm uvria_tGame;
UVRIA_JOGO(g_vZero) extern const uvria_TPoint uvria_g_vZero;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *p);
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *p);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z13XMATH_Projectii) extern uvria_TPoint uvria_XMATH_Project(int rotacao,int distancia);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_CBall *bola,int x,int y,int z);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *p,int distancia);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador,uvria_TPoint ponto);
static int32_t quadrado_escalar(int x) { return (int32_t)((uint32_t)x*x); }
static int quadrado(int x,int y) { return (int32_t)((uint32_t)x*x+(uint32_t)y*y); }
static int sub(int a,int b) { return (int32_t)((uint32_t)a-b); }
/* _Z12GM_IsOnPitch6TPoint @0028f64c
*/
bool uvria_GM_IsOnPitch(uvria_TPoint p)
{
    return (uint32_t)p.y+0x1b7fffu < 0x36ffffu && (uint32_t)p.x+0x127fffu < 0x24ffffu;
}
/* _Z10GM_SwapIntRiS_ @0028f694 */
void uvria_GM_SwapInt(int *a,int *b)
{
    int v=*b;*b=*a;*a=v;
}
/* _Z15GM_CalcGoalDist6TPointi @0028f6a8
*/
int uvria_GM_CalcGoalDist(uvria_TPoint p,int time)
{
    int x=__builtin_elementwise_min(__builtin_elementwise_max(p.x,-0x20000),0x20000);
    uvria_TPoint gol={x,(int32_t)((uint32_t)time*0x370000u-0x1b8000u)};
    return uvria_XMATH_Distance(&p,&gol);
}
/* _Z24GM_GetRotPowerTrajectory8TPoint3DPiS0_S0_ @0029683c */
void uvria_GM_GetRotPowerTrajectory(uvria_TPoint3D v,int *rotacao,int *potencia,int *trajetoria)
{
    uvria_TPoint horizontal={v.x,v.y}; int plano=uvria_XMATH_Mag(&horizontal), z=v.z;
    *rotacao=uvria_XMATH_ArcTan(sub(uvria_g_vZero.y,v.y),sub(v.x,uvria_g_vZero.x));*potencia=uvria_XMATH_Mag3D(&v);
    *trajetoria=sub(uvria_XMATH_ArcTan(sub(uvria_g_vZero.y,z),sub(plano,uvria_g_vZero.x)),4096);
}
/* _Z26GM_DeflectBallFromDribblerP7CPlayerPi @002dcdf8
*/
void uvria_GM_DeflectBallFromDribbler(uvria_CPlayer *jogador,int *energia)
{
    uvria_TPoint p={jogador->velocidade.x,jogador->velocidade.y};
    if(!p.x && !p.y) p=uvria_XMATH_Project(jogador->rot,*energia);
    uvria_CBall_SetVel(&uvria_cBall,p.x,p.y,256);
    *energia=__builtin_elementwise_max(*energia,5073);
}
/* _Z24GM_GetPlayerNearestPointi6TPointiPi @0030f060
*/
int uvria_GM_GetPlayerNearestPoint(int time,uvria_TPoint p,int excluido,int *distancia)
{
    int menor=0x9c4000,melhor=-1;uvria_Escalado_gm *lista=time?uvria_tGame.s1:uvria_tGame.s0;
    for(int i=0;i<11;++i){if(i==excluido)continue;const uvria_CPlayer *j=uvria_tGame.jogadores[time][i];
        if(j->trava_estado || lista[i].situacao>=2)continue;
        int d=quadrado((j->posicao.x>>10)-(p.x>>10),(j->posicao.y>>10)-(p.y>>10));
        if(d<menor){menor=d;melhor=i;}}
    if(distancia)*distancia=menor;return melhor;
}
/* _Z26GM_GetPlayerNearestPointFXi6TPointPbiiii @0030f2e4
*/
int uvria_GM_GetPlayerNearestPointFX(int time,uvria_TPoint p,const uint8_t *excluidos,int perto,int longe,int mult_x,int mult_y)
{
    int melhor=-1;
    int minimo=quadrado_escalar(perto/1024);
    int limite=longe==INT32_MAX ? INT32_MAX : quadrado_escalar(longe/1024);
    for(int i=0;i<11;++i){const uvria_CPlayer *j=uvria_tGame.jogadores[time][i];
        if(j->trava_estado || excluidos[i])continue;
        int x=(uint32_t)(sub(j->posicao.x,p.x)>>10)*mult_x,y=(uint32_t)(sub(j->posicao.y,p.y)>>10)*mult_y;
        int d=quadrado(x,y);if(d<limite && minimo<d){melhor=i;limite=d;}}
    return melhor;
}
/* _Z16GM_GetPointSpacei6TPoint @00310378
*/
int uvria_GM_GetPointSpace(int time,uvria_TPoint p)
{
    int menor=INT32_MAX;for(int i=0;i<11;++i){const uvria_CPlayer *j=uvria_tGame.jogadores[1-time][i];
        int d=quadrado(sub(p.x,j->posicao.x)/1024,sub(p.y,j->posicao.y)/1024);
        if(d<menor)menor=d;}
    return menor;
}
/* _Z22GM_PlayerLimitDistanceP7CPlayeri @003107c0 */
void uvria_GM_PlayerLimitDistance(uvria_CPlayer *jogador,int distancia)
{
    uvria_TPoint p={sub(jogador->posicao.x,uvria_cBall.posicao.x),sub(jogador->posicao.y,uvria_cBall.posicao.y)};
    uvria_XMATH_Normalize(&p,distancia);p.x=(uint32_t)p.x+uvria_cBall.posicao.x;p.y=(uint32_t)p.y+uvria_cBall.posicao.y;
    uvria_CPlayer_SetMoveDest_ponto(jogador,p);
}
/* _Z23GM_PointIsBetweenPoints6TPointS_S_i @00310cb8 */
bool uvria_GM_PointIsBetweenPoints(uvria_TPoint a,uvria_TPoint b,uvria_TPoint c,int limite)
{
    int r1=uvria_XMATH_ArcTan(sub(a.y,b.y),sub(b.x,a.x));int r2=uvria_XMATH_ArcTan(sub(a.y,c.y),sub(c.x,a.x));
    int d=(int)(((uint32_t)r1+8192-r2)&16383u)-8192;if(d<0)d=-d;return limite<d;
}
/* _Z13GM_BlendAngleiii @00310e64
*/
int uvria_GM_BlendAngle(int a,int b,int peso)
{
    unsigned x=(unsigned)a&16383,y=(unsigned)b&16383;
    if(x==y)return x;int d=(int)x-(int)y;
    if(d>8192)y+=16384;
    else if(d < -8192)x+=16384;
    int32_t v=(256u-peso)*x+y*(uint32_t)peso;
    return (v/256)&16383;
}
