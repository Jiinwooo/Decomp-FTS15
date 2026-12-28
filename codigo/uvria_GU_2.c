/* Consultas de direção e aproximação de jogadores. */
#include "uvria_pontos.h"

typedef struct {
    uint8_t desconhecido_0[4];
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2e - 0x10],fora,desconhecido_2f[0x78-0x2f];
    uvria_TPoint futura;
} uvria_JogadorGU_2;
UVRIA_LAYOUT32(uvria_JogadorGU_2,fora,0x2e);
UVRIA_LAYOUT32(uvria_JogadorGU_2,futura,0x78);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorGU_2 *times[2][11];
} uvria_GameGU_2;
UVRIA_LAYOUT32(uvria_GameGU_2,times[1],0x40);
UVRIA_JOGO(tGame) extern uvria_GameGU_2 uvria_tGame;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z16XMATH_DistanceSqPK6TPointS1_) extern int uvria_XMATH_DistanceSq(const uvria_TPoint *a,const uvria_TPoint *b);
static int32_t dif_gu(int a,int b){return (int32_t)((uint32_t)a-b);}
static int32_t soma_gu(int a,int b){return (int32_t)((uint32_t)a+b);}
static int32_t mult_gu(int a,int b){return (int32_t)((uint32_t)a*b);}
static int angulo_gu(int a,int b)
{
    int d=(int)(((uint32_t)a+0x2000u-b)&0x3fffu)-0x2000;
    return d<0?-d:d;
}
static int angulo_pontos_gu(uvria_TPoint a,uvria_TPoint b)
{
    return uvria_XMATH_ArcTan(dif_gu(a.y,b.y),dif_gu(b.x,a.x));
}

/* _Z8GU_IsRotii @00310edc
*/
bool uvria_GU_IsRot(int rot,int alvo)
{
    return angulo_gu(rot,alvo)<=0x800;
}

/* _Z11GU_IsDirRot6TPointS_ii @00310f3c
*/
bool uvria_GU_IsDirRot(uvria_TPoint a,uvria_TPoint b,int rot,int amplitude)
{
    return angulo_gu(rot,angulo_pontos_gu(a,b))<amplitude;
}
static int distancia_gu(int quadrado)
{
    if (quadrado<0) return 0;
    return (int32_t)((uint32_t)(int32_t)sqrt((double)(float)quadrado)<<10);
}

/* _Z30GU_GetFutureNearestPlayerInRoti6TPointiiPP7CPlayeri @0030f774
 * O fallback sqrt de NaN exige quadrado negativo, impossível para distâncias válidas dentro do campo.
*/
int uvria_GU_GetFutureNearestPlayerInRot(int time,uvria_TPoint origem,int rot,int amplitude,uvria_JogadorGU_2 **achado,int ignorado)
{
    int indice=-1,menor=INT32_MAX;
    for(int i=0;i<11;i++) {
        uvria_JogadorGU_2 *j=uvria_tGame.times[time][i];
        if (i==ignorado || j->fora) continue;
        int d=uvria_XMATH_DistanceSq(&origem,&j->futura);
        if (d<menor && angulo_gu(rot,angulo_pontos_gu(origem,j->futura))<amplitude) {
            menor=d;indice=i;
        }
    }
    if (indice<0) return INT32_MAX;
    if (achado) *achado=uvria_tGame.times[time][indice];
    return distancia_gu(menor);
}

/* _Z24GU_GetNearestPlayerInRoti6TPointiiiPP7CPlayeri @0030f4b8
 * O fallback sqrt de NaN ocorre apenas quando a distância quadrática transborda o inteiro em posições fora do campo.
*/
int uvria_GU_GetNearestPlayerInRot(int time,uvria_TPoint origem,int rot,int lateral,int amplitude,uvria_JogadorGU_2 **achado,int ignorado)
{
    uvria_TPoint deslocada=origem;
    if (lateral) {
        float f=(float)soma_gu(mult_gu(rot,2),0x4000)*3.14159274f*6.103515625e-05f;
        float seno=sinf(f),cosseno=cosf(f);
        int x=(int)((double)seno*16384.0)/16,y=(int)((double)cosseno*16384.0)/16;
        deslocada.x=soma_gu(origem.x,mult_gu(x,lateral)/1024);
        deslocada.y=soma_gu(origem.y,mult_gu(-y,lateral)/1024);
    }
    int indice=-1,menor=INT32_MAX;
    for(int i=0;i<11;i++) {
        uvria_JogadorGU_2 *j=uvria_tGame.times[time][i];
        if (i==ignorado || j->fora) continue;
        uvria_TPoint pos={j->posicao.x,j->posicao.y};
        int x=dif_gu(origem.x,pos.x)/1024,y=dif_gu(origem.y,pos.y)/1024;
        int d=soma_gu(mult_gu(x,x),mult_gu(y,y));
        if (d>=menor) continue;
        if (angulo_gu(rot,angulo_pontos_gu(origem,pos))<amplitude ||
            (lateral && angulo_gu(rot,angulo_pontos_gu(deslocada,pos))<amplitude)) {
            menor=d;indice=i;
        }
    }
    if (indice<0) return INT32_MAX;
    if (achado) *achado=uvria_tGame.times[time][indice];
    return distancia_gu(menor);
}
