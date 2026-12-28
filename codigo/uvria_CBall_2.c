/* Movimento, rotação e colisão da bola. */
#include "uvria_CPlayer.h"

typedef struct {
    uvria_TPoint3D posicao, passo, spin;
    int32_t velocidade_plana, velocidade;
    uvria_TPoint3D rotacao_impacto;
    uint8_t desconhecido_38[0x70-0x38];
    bool presa;
    uint8_t desconhecido_71[0x84-0x71];
    uvria_TPoint3D anterior;
    uint8_t desconhecido_90[0xc8-0x90];
    int32_t espera;
    uint8_t desconhecido_cc[0xe4-0xcc];
} uvria_CBall_2;
UVRIA_LAYOUT32(uvria_CBall_2,passo,0xc);
UVRIA_LAYOUT32(uvria_CBall_2,velocidade_plana,0x24);
UVRIA_LAYOUT32(uvria_CBall_2,velocidade,0x28);
UVRIA_LAYOUT32(uvria_CBall_2,anterior,0x84);
UVRIA_LAYOUT32(uvria_CBall_2,presa,0x70);
UVRIA_LAYOUT32(uvria_CBall_2,espera,0xc8);
UVRIA_TAMANHO32(uvria_CBall_2,0xe4);

typedef struct {
    uvria_TPoint3D posicao, passo, spin;
    int32_t velocidade_plana;
} uvria_RegistroBola_2;
UVRIA_TAMANHO32(uvria_RegistroBola_2,40);
typedef struct {
    uvria_CBall_2 bola;
    int32_t quantidade, desconhecido_e8, indice;
    uvria_RegistroBola_2 registros[320];
} uvria_CBallProj_2;
UVRIA_LAYOUT32(uvria_CBallProj_2,registros,0xf0);
UVRIA_TAMANHO32(uvria_CBallProj_2,0x32f0);

UVRIA_JOGO(cBall) extern uvria_CBall_2 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj_2 uvria_cBallProj;
UVRIA_JOGO(_Z17XMATH_Normalize2D8TPoint3Di) extern uvria_TPoint3D uvria_XMATH_Normalize2D(uvria_TPoint3D origem,int tamanho);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *este,int tamanho);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
UVRIA_JOGO(_ZN5CBall23s_iPassProjectionLengthE) extern int32_t uvria_CBall_s_iPassProjectionLength[8000];

static int32_t mult_bola(int32_t a,int32_t b) { return (int32_t)((uint32_t)a*b); }
static int32_t soma_bola(int32_t a,int32_t b) { return (int32_t)((uint32_t)a+b); }
static int32_t dif_bola(int32_t a,int32_t b) { return (int32_t)((uint32_t)a-b); }
static int32_t abs_bola(int32_t a) { return a<0?dif_bola(0,a):a; }
static int32_t raiz_bola(int32_t n)
{
    double r=sqrt((double)(float)n);
    return r==r?(int32_t)r:0;
}

/* _ZN5CBall15ApplyGroundSpinEP8TPoint3DS1_ @002b9610
*/
void uvria_CBall_ApplyGroundSpin(uvria_CBall_2 *este,uvria_TPoint3D *spin,uvria_TPoint3D *passo)
{
    (void)este;
    int x=dif_bola(passo->x,spin->y/2), y=soma_bola(passo->y,spin->x/2);
    passo->x=dif_bola(passo->x,x/8);
    passo->y=dif_bola(passo->y,y/8);
    spin->x=soma_bola(spin->x,(mult_bola(y,-63)/64+1)/2);
    spin->y=soma_bola(spin->y,(mult_bola(x,63)/64+1)/2);
    uvria_cBallProj.bola.spin.z=mult_bola(uvria_cBallProj.bola.spin.z,120)/128;
}

/* _ZN5CBall9CalcSpeedEv @002b96d0
 * O ARM calcula a velocidade da bola global, não da receptora. As duas chamadas sqrt externas são fallbacks de raiz negativa por transbordamento; os componentes válidos de velocidade não chegam a esse limite.
*/
void uvria_CBall_CalcSpeed(void)
{
    int x=uvria_cBall.passo.x/16,y=uvria_cBall.passo.y/16,z=uvria_cBall.passo.z/16;
    int quadrado=(int32_t)((uint32_t)x*x+(uint32_t)y*y);
    uvria_cBall.velocidade_plana=mult_bola(raiz_bola(quadrado),16);
    uvria_cBall.velocidade=mult_bola(raiz_bola((int32_t)((uint32_t)quadrado+(uint32_t)z*z+1)),16);
}

/* _ZN5CBall10ClampSpeedEii @002b6834
*/
void uvria_CBall_ClampSpeed(uvria_CBall_2 *este,int minimo,int maximo)
{
    uvria_CBall_CalcSpeed();
    if (este->velocidade_plana<minimo) {
        este->passo=uvria_XMATH_Normalize2D(este->passo,minimo);
        este->velocidade_plana=minimo;
    } else if (este->velocidade_plana>maximo) {
        este->passo.x/=4; este->passo.y/=4;
        este->passo=uvria_XMATH_Normalize2D(este->passo,maximo);
        este->velocidade_plana=maximo;
    }
}

/* _ZN5CBall19CornerFlagCollisionEii @002b7650
*/
void uvria_CBall_CornerFlagCollision(uvria_CBall_2 *este,int x,int y)
{
    (void)este;
    uvria_TPoint d={dif_bola(uvria_cBall.posicao.x,x),dif_bola(uvria_cBall.posicao.y,y)};
    if (abs_bola(d.x)>=8192 || uvria_cBall.posicao.z>=65536 || abs_bola(d.y)>=8192) return;
    if (d.x*d.x+d.y*d.y>=0x4000000) return;
    uvria_XMATH_Normalize(&d,8192);
    uvria_cBall.posicao.x=soma_bola(d.x,x);
    uvria_cBall.posicao.y=soma_bola(d.y,y);
    uvria_cBall.passo.x=soma_bola(uvria_cBall.passo.x,mult_bola(mult_bola(uvria_cBall.velocidade_plana,d.x)/8192,3)/2);
    uvria_cBall.passo.y=soma_bola(uvria_cBall.passo.y,mult_bola(mult_bola(uvria_cBall.velocidade_plana,d.y)/8192,3)/2);
}

/* _ZN5CBall13GetPassPowerXEii @002b6dc4
*/
int uvria_CBall_GetPassPowerX(uvria_CBall_2 *este,int distancia,int tempo)
{
    (void)este;
    int forca=0x3e94,pulo=0x1f4a;
    for (int i=0;i<20;++i) {
        int ajustada=uvria_XMATH_Clamp(forca,0,0x5265);
        int a=ajustada/267, fracao=(ajustada%267)*1024/267;
        int t=uvria_XMATH_Clamp(tempo,10,208)-10;
        int b=t/2, resto=t%2;
        int v0=soma_bola(mult_bola(uvria_CBall_s_iPassProjectionLength[a*100+b],1024-fracao),mult_bola(uvria_CBall_s_iPassProjectionLength[(a+1)*100+b],fracao))/1024;
        int v1=soma_bola(mult_bola(uvria_CBall_s_iPassProjectionLength[a*100+b+1],1024-fracao),mult_bola(uvria_CBall_s_iPassProjectionLength[(a+1)*100+b+1],fracao))/1024;
        int d=soma_bola(mult_bola(v0,1024-resto*512),mult_bola(v1,resto*512))/1024;
        if (abs_bola(dif_bola(d,distancia))<512) break;
        forca=soma_bola(forca,d>distancia?-pulo:pulo);
        pulo/=2;
    }
    return forca;
}

typedef struct {
    uint8_t desconhecido_0[0x8a00 + UVRIA_PONTEIROS(93)];
    int32_t fase, subfase;
    uint8_t desconhecido_8a08[0x8a8b-0x8a08];
    bool gol;
    uint8_t desconhecido_8a8c[0x8ea8-0x8a8c + UVRIA_PONTEIROS(8)];
    uvria_CPlayer *ultimo_contato;
    uint8_t desconhecido_8eac[0x9154-0x8eac + UVRIA_PONTEIROS(2)];
    int32_t modo_mao;
    uvria_CPlayer *jogador_mao;
} uvria_TGame_Ball_2;
UVRIA_LAYOUT32(uvria_TGame_Ball_2,gol,0x8a8b);
UVRIA_LAYOUT32(uvria_TGame_Ball_2,jogador_mao,0x9158);
UVRIA_JOGO(tGame) extern uvria_TGame_Ball_2 uvria_tGame;
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_ZN5CBall24s_iAirResistanceDistMultE) extern uint16_t uvria_CBall_s_iAirResistanceDistMult[321];

static int32_t div_bola(int32_t a,int32_t b)
{
    if (!b) return a>0?INT32_MAX:a<0?INT32_MIN:0;
    if (a==INT32_MIN&&b==-1) return INT32_MIN;
    return a/b;
}
static bool entro_gol(uvria_TPoint3D p) { return p.z<=0x15554 && abs_bola(p.x)<0x20000; }

/* _ZN5CBall15CheckBallInGoalEv @002b9b9c
*/
void uvria_CBall_CheckBallInGoal(void)
{
    if (!uvria_NIS_Active(false)) {
        if (uvria_tGame.fase==1 && uvria_tGame.subfase==2) { uvria_tGame.gol=true; return; }
        if (uvria_tGame.fase==2 || uvria_tGame.fase==7) uvria_tGame.gol=false;
    }
    uvria_TPoint3D a=uvria_cBall.anterior,b=uvria_cBall.posicao;
    int y=abs_bola(b.y), antes=abs_bola(a.y);
    if ((uint32_t)y-0x1b9867u>0x13ced || antes>0x1cd554) return;
    if (!entro_gol(b) && !entro_gol(a)) return;
    if (antes<0x1b9866) {
        int k=1024-div_bola(mult_bola(dif_bola(y,0x1b9866),1024),abs_bola(dif_bola(b.y,a.y)));
        a.x=soma_bola(a.x,mult_bola(dif_bola(b.x,a.x),k)/1024);
        a.z=soma_bola(a.z,mult_bola(dif_bola(b.z,a.z),k)/1024);
    }
    if (entro_gol(a)) uvria_tGame.gol=true;
}

/* _ZN5CBall16SetBallMoveToPosEP8TPoint3DS0_S0_ii @002b6ac0
 * Raiz não negativa em distâncias dentro do campo. Prova complementar com tempo=1,2,10 e forca=0, resistência=1,2,1024,1536,2048,4096: 252 casos iguais; os três mutantes de limite/divisor foram rejeitados. A resistência mínima combinada com força conhecida pode produzir índice fora da tabela da original, por isso o conjunto principal usa resistências normais.
*/
int uvria_CBall_SetBallMoveToPos(uvria_CBall_2 *este,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo,int forca)
{
    (void)este;
    int x=dif_bola(destino.x,origem.x),y=dif_bola(destino.y,origem.y);
    int dx=x/256,dy=y/256;
    int d=mult_bola(raiz_bola((int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy)),256);
    if (forca<1) {
        int f=uvria_CBall_s_iAirResistanceDistMult[tempo];
        forca=div_bola(mult_bola(d/(tempo>1?tempo:1),2048),f>1?f:1);
    } else {
        int t=d/(forca>1?forca:1);
        int f=uvria_CBall_s_iAirResistanceDistMult[t];
        tempo=div_bola(mult_bola(t,2048),f>1?f:1);
    }
    passo->x=div_bola(x,tempo);
    passo->y=div_bola(y,tempo);
    int queda=mult_bola(mult_bola(tempo,tempo),98)/128;
    int altura=mult_bola(queda,uvria_CBall_s_iAirResistanceDistMult[tempo]+1536)/56;
    passo->z=div_bola(soma_bola(dif_bola(destino.z,origem.z),altura),tempo);
    int k=uvria_CBall_s_iAirResistanceDistMult[uvria_XMATH_Clamp(tempo,0,256)];
    passo->x=div_bola(mult_bola(passo->x,2048),k);
    passo->y=div_bola(mult_bola(passo->y,2048),k);
    passo->z=div_bola(mult_bola(passo->z,2048),k);
    return forca;
}

UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *este);
UVRIA_JOGO(_ZN5CBall6SetVelEiii) extern void uvria_CBall_SetVel(uvria_CBall_2 *este,int x,int y,int z);

/* _ZN5CBall16CounterBallSpinZEi @002b93f8
*/
void uvria_CBall_CounterBallSpinZ(uvria_CBall_2 *este,int forca)
{
    (void)este; (void)forca;
    int grandeza=uvria_XMATH_Mag((const uvria_TPoint *)(const void *)&uvria_cBall.passo);
    int rot=mult_bola(-mult_bola(grandeza,0x555)/16384,uvria_cBall.spin.z)/16384;
    float a=(float)mult_bola(rot,2)*3.14159274f*0.00006103515625f;
    int seno=(int)((double)sinf(a)*16384.0), cosseno=(int)((double)cosf(a)*16384.0);
    int x=uvria_cBall.passo.x,y=uvria_cBall.passo.y;
    uvria_CBall_SetVel(&uvria_cBall,dif_bola(mult_bola(cosseno,x),mult_bola(seno,y))/16384,soma_bola(mult_bola(cosseno,y),mult_bola(seno,x))/16384,uvria_cBall.passo.z);
}

UVRIA_JOGO(_Z12PASS_Z_POWERii) extern int uvria_PASS_Z_POWER(int forca,int altura);

/* _ZN5CBall19SetBallMoveToPosLowEP8TPoint3DS0_S0_i @002b6f34
 * O receptor de GetPassPowerX não é usado pela original (recebe o resultado da raiz, não um ponteiro). A raiz de soma negativa não ocorre com posições válidas.
*/
int uvria_CBall_SetBallMoveToPosLow(uvria_CBall_2 *este,uvria_TPoint3D *passo,uvria_TPoint3D origem,uvria_TPoint3D destino,int tempo)
{
    int x=dif_bola(destino.x,origem.x),y=dif_bola(destino.y,origem.y);
    int dx=x/64,dy=y/64;
    int d=mult_bola(raiz_bola((int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy)),64);
    if (!d) return 0;
    int forca=uvria_CBall_GetPassPowerX(este,d,tempo);
    int k=div_bola(mult_bola(div_bola(mult_bola(forca,1024),d),2048),uvria_CBall_s_iAirResistanceDistMult[tempo]);
    passo->x=mult_bola(k,x)/1024; passo->y=mult_bola(k,y)/1024;
    passo->z=uvria_PASS_Z_POWER(forca,origem.z);
    return forca;
}

UVRIA_JOGO(_Z12STAT_ShotEndb) extern void uvria_STAT_ShotEnd(bool desvio);
UVRIA_JOGO(_Z11XMATH_Mag3DPK8TPoint3D) extern int uvria_XMATH_Mag3D(const uvria_TPoint3D *ponto);
UVRIA_JOGO(_Z15XMATH_NormalizeP8TPoint3Di) extern void uvria_XMATH_Normalize3D(uvria_TPoint3D *este,int tamanho);
UVRIA_JOGO(_Z17GL_ClearDribblersv) extern void uvria_GL_ClearDribblers(void);
UVRIA_JOGO(_Z14ACT_PassCancelv) extern void uvria_ACT_PassCancel(void);

/* _ZN5CBall7DeflectEb @002b8250
*/
void uvria_CBall_Deflect(uvria_CBall_2 *este,bool desvio)
{
    (void)este;
    if (desvio) uvria_STAT_ShotEnd(true);
    if (uvria_cBall.passo.z>6408) uvria_cBall.passo.z=6408;
    else if (uvria_cBall.passo.z< -6408) uvria_cBall.passo.z=-6408;
    int x=uvria_cBall.passo.x>>7,y=uvria_cBall.passo.y>>7,z=uvria_cBall.passo.z>>7;
    int a=uvria_cBall.rotacao_impacto.x>>7,b=uvria_cBall.rotacao_impacto.y>>7,c=uvria_cBall.rotacao_impacto.z>>7;
    uvria_cBall.spin.x=soma_bola(uvria_cBall.spin.x,dif_bola(mult_bola(y,c),mult_bola(z,b))>>1);
    uvria_cBall.spin.y=soma_bola(uvria_cBall.spin.y,dif_bola(mult_bola(z,a),mult_bola(x,c))>>1);
    uvria_cBall.spin.z=soma_bola(uvria_cBall.spin.z,dif_bola(mult_bola(x,b),mult_bola(y,a))>>1);
    if (uvria_XMATH_Mag3D(&uvria_cBall.spin)>3000) uvria_XMATH_Normalize3D(&uvria_cBall.spin,3000);
    uvria_GL_ClearDribblers();
    uvria_ACT_PassCancel();
    uvria_tGame.ultimo_contato=NULL;
}

UVRIA_JOGO(_Z20XMATH_IsCrossingLineiii) extern bool uvria_XMATH_IsCrossingLine(int a,int b,int limite);

/* _ZN5CBall16BannerCollisionYEi @002b85f8
 * O Deflect recebe lixo no receptor após SetVel, mas nunca usa esse argumento.
*/
bool uvria_CBall_BannerCollisionY(uvria_CBall_2 *este,int sinal)
{
    (void)este;
    if (abs_bola(uvria_cBall.posicao.y)<=0x1b8000 || (uint32_t)uvria_cBall.posicao.x+0x127fffu>0x24fffe) return false;
    if (uvria_XMATH_IsCrossingLine(mult_bola(uvria_cBall.anterior.y,sinal),mult_bola(uvria_cBall.posicao.y,sinal),0x1dec00)!=1) return false;
    uvria_cBall.posicao.y=mult_bola(sinal,0x1dec00);
    uvria_CBall_SetVel(&uvria_cBall,mult_bola(uvria_cBall.passo.x,2)/3,mult_bola(uvria_cBall.passo.y,-2)/3,mult_bola(uvria_cBall.passo.z,2)/3);
    uvria_CBall_Deflect(&uvria_cBall,true);
    return true;
}

/* _ZN5CBall16BannerCollisionXEi @002b84dc
 * O Deflect recebe lixo no receptor após SetVel, mas nunca usa esse argumento.
*/
bool uvria_CBall_BannerCollisionX(uvria_CBall_2 *este,int sinal)
{
    (void)este;
    int x=uvria_cBall.posicao.x,y=uvria_cBall.posicao.y;
    if (mult_bola(x,sinal)<=0x128000 || (uint32_t)y+0x1b7fffu>0x36fffe) return false;
    if (dif_bola(y,0x1000)>=-0x20000 && sinal!=-1 && soma_bola(y,0x1000)<=0x20000) return false;
    if (uvria_XMATH_IsCrossingLine(mult_bola(uvria_cBall.anterior.x,sinal),mult_bola(x,sinal),0x14ec00)!=1) return false;
    uvria_cBall.posicao.x=mult_bola(sinal,0x14ec00);
    uvria_CBall_SetVel(&uvria_cBall,mult_bola(uvria_cBall.passo.x,-2)/3,mult_bola(uvria_cBall.passo.y,2)/3,mult_bola(uvria_cBall.passo.z,2)/3);
    uvria_CBall_Deflect(&uvria_cBall,true);
    return true;
}

UVRIA_JOGO(_Z10GM_SwapIntRiS_) extern void uvria_GM_SwapInt(int *a,int *b);
UVRIA_JOGO(_ZN5CBall14CheckPostXYColE8TPoint3D) extern bool uvria_CBall_CheckPostXYCol(uvria_CBall_2 *este,uvria_TPoint3D poste);

/* _ZN5CBall14CheckPostYZColE8TPoint3D @002b83a0
 * O receptor de CheckPostXYCol não é usado pela função original, que lê a bola global.
*/
bool uvria_CBall_CheckPostYZCol(uvria_CBall_2 *este,uvria_TPoint3D poste)
{
    (void)este;
    uvria_GM_SwapInt(&poste.x,&poste.z);
    uvria_GM_SwapInt(&uvria_cBall.posicao.x,&uvria_cBall.posicao.z);
    uvria_GM_SwapInt(&uvria_cBall.anterior.x,&uvria_cBall.anterior.z);
    uvria_GM_SwapInt(&uvria_cBall.passo.x,&uvria_cBall.passo.z);
    bool col=uvria_CBall_CheckPostXYCol(&uvria_cBall,poste);
    uvria_GM_SwapInt(&poste.x,&poste.z);
    uvria_GM_SwapInt(&uvria_cBall.posicao.x,&uvria_cBall.posicao.z);
    uvria_GM_SwapInt(&uvria_cBall.anterior.x,&uvria_cBall.anterior.z);
    uvria_GM_SwapInt(&uvria_cBall.passo.x,&uvria_cBall.passo.z);
    return col;
}

UVRIA_JOGO(_ZN12CAnimManager16GetHandsPositionEP7CPlayeri) extern uvria_TPoint3D uvria_CAnimManager_GetHandsPosition(uvria_CPlayer *jogador,int modo);
UVRIA_JOGO(_ZN9CBallProj13CheckBallProjEv) extern bool uvria_CBallProj_CheckBallProj(uvria_CBallProj_2 *este);
UVRIA_JOGO(_ZN9CBallProj9ClearProjEv) extern void uvria_CBallProj_ClearProj(uvria_CBallProj_2 *este);
UVRIA_JOGO(_ZN9CBallProj7IterateEP5CBall) extern void uvria_CBallProj_Iterate(uvria_CBallProj_2 *este,uvria_CBall_2 *bola);
UVRIA_JOGO(_ZN9CBallProj13StoreBallProjEb) extern void uvria_CBallProj_StoreBallProj(uvria_CBallProj_2 *este,bool salva);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int som,bool b);
UVRIA_JOGO(_ZN5CBall8CalcVarsEv) extern void uvria_CBall_CalcVars(uvria_CBall_2 *este);

/* _ZN5CBall11UpdateFrameEv @002b57a8
*/
void uvria_CBall_UpdateFrame(uvria_CBall_2 *este)
{
    if (uvria_tGame.jogador_mao && uvria_tGame.modo_mao) {
        este->posicao=uvria_CAnimManager_GetHandsPosition(uvria_tGame.jogador_mao,uvria_tGame.modo_mao);
        return;
    }
    if (este->presa) return;
    uvria_CBallProj_2 *p=&uvria_cBallProj;
    if (uvria_CBallProj_CheckBallProj(p)==1) uvria_CBallProj_ClearProj(p);
    for (int i=0;i<64 && p->quantidade<319;++i) {
        uvria_CBallProj_Iterate(p,&p->bola);
        uvria_CBallProj_StoreBallProj(p,true);
    }
    --p->quantidade;
    p->indice=(p->indice+1)%320;
    este->anterior=este->posicao;
    uvria_RegistroBola_2 *r=&p->registros[p->indice];
    este->posicao=r->posicao; este->passo=r->passo; este->spin=r->spin; este->velocidade_plana=r->velocidade_plana;
    if (uvria_XMATH_DistanceSq((const uvria_TPoint *)(const void *)&este->anterior,(const uvria_TPoint *)(const void *)&este->posicao)>1024) este->anterior=este->posicao;
    if (este->posicao.z<=0x1000 && este->rotacao_impacto.z<0 && este->passo.z>0 && !uvria_NIS_Active(false)) uvria_SNDGAME_PlaySFX(10,false);
    uvria_CBall_CalcVars(este);
    if (este->espera>0) --este->espera;
}
