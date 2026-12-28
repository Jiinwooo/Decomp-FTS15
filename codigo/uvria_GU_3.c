/* Escolha geométrica de direções e jogadores. */
#include "uvria_CPlayer.h"
UVRIA_JOGO(_Z18XMATH_PointProject6TPointii) extern uvria_TPoint uvria_XMATH_PointProject(uvria_TPoint origem,int rot,int distancia);
UVRIA_JOGO(_Z23XMATH_LineLineIntersectPK6TPointS1_S1_S1_PS_) extern bool uvria_XMATH_LineLineIntersect(const uvria_TPoint *a,const uvria_TPoint *b,const uvria_TPoint *c,const uvria_TPoint *d,uvria_TPoint *saida);
static int uvria_recorta_espaco_3(const uvria_TPoint *p,uvria_TPoint *alvo,uvria_TPoint a,uvria_TPoint b){
    uvria_TPoint encontro;uvria_XMATH_LineLineIntersect(p,alvo,&a,&b,&encontro);*alvo=encontro;
    int x=(int)((unsigned)encontro.x-p->x)/256,y=(int)((unsigned)encontro.y-p->y)/256;
    double r=sqrt((double)(float)(int)((unsigned)x*x+(unsigned)y*y));return (int)(256u*(r==r?(int)r:0));
}
static int uvria_limita_campo_3(const uvria_TPoint *p,uvria_TPoint a,int dist){
    if(a.x < -0x128000)dist=uvria_recorta_espaco_3(p,&a,(uvria_TPoint){-0x128000,-0x1b8000},(uvria_TPoint){-0x128000,0x1b8000});
    if(a.x>0x128000)dist=uvria_recorta_espaco_3(p,&a,(uvria_TPoint){0x128000,-0x1b8000},(uvria_TPoint){0x128000,0x1b8000});
    if(a.y>0x1b8000)dist=uvria_recorta_espaco_3(p,&a,(uvria_TPoint){-0x128000,0x1b8000},(uvria_TPoint){0x128000,0x1b8000});
    if(a.y < -0x1b8000)dist=uvria_recorta_espaco_3(p,&a,(uvria_TPoint){-0x128000,-0x1b8000},(uvria_TPoint){0x128000,-0x1b8000});
    return dist;
}
/* _Z28GU_GetPlayerForwardBestSpaceP7CPlayeriiPs @0030ff6c
 * 0x310004–0x31000c: a primeira raiz converte para float a distância armazenada como uint32. Mesmo UINT32_MAX arredonda para um float finito e não negativo; a exceção de NaN não é alcançável. As outras quatro raízes são de fontes com sinal e exercitadas.
*/
unsigned uvria_GU_GetPlayerForwardBestSpace(uvria_CPlayer *este,int centro,int largura,int16_t *direcao){
    int c=((int)((unsigned)centro+512)/1024)&15;int escolhido=centro;unsigned melhor=0;
    const uvria_TPoint *p=(const uvria_TPoint *)&este->posicao;
    for(int i=c-largura;i<=c+largura;i++){unsigned livre=este->espaco[(unsigned)i&15];if(livre<=melhor)continue;
        int d=1024u*(int)sqrt((double)(float)livre);uvria_TPoint proj=uvria_XMATH_PointProject(*p,(unsigned)i*128,d);d=uvria_limita_campo_3(p,proj,d);
        int reduz=d/1024;unsigned q=(unsigned)reduz*reduz;if((int)q>(int)melhor){melhor=q;escolhido=(i*1024u)&0x3c00;}}
    if(direcao)*direcao=escolhido;return melhor;
}

#include "uvria_GM_3.h"
#include "uvria_CBallProj.h"
UVRIA_JOGO(tGame) extern uvria_PartidaGM_3 uvria_tGame;
UVRIA_JOGO(cBallProj) extern uvria_CBallProj uvria_cBallProj;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z21GM_CheckInterceptionXP7CPlayeri) extern bool uvria_GM_CheckInterceptionX(uvria_CPlayer_3 *j,int t);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_CPlayer_3 *j,uvria_TPoint p);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
static int uvria_espera_gu_3(const uvria_CPlayer_3 *j,int i){return i?j->espera_giro:(int)((unsigned)j->espera_giro*3)/2;}
static int uvria_tempo_curto_3(uvria_CPlayer_3 *j,int limite){for(int k=20;k<limite;k+=4)if(uvria_GM_CheckInterceptionX(j,k))return k;return -1;}
static int uvria_dif_angular_gu_3(int a,int b){int s=(int)(((unsigned)a+8192-b)&16383)-8192;return s<0?-s:s;}
static int uvria_busca_simples_gu_3(int time,int atual,int pula,int limite){
    for(int i=0;i<11;i++){uvria_CPlayer_3 *j=uvria_tGame.jogadores[time][i];int tm=uvria_espera_gu_3(j,i);
        if(i==pula||tm>=limite)continue;if(tm<20){tm=uvria_tempo_curto_3(j,limite);if(tm<0)continue;}limite=tm;atual=i;}return atual;
}
typedef struct {int jogador,tempo,voltado,tempo_voltado,quadrado;} uvria_EscolhaGu_3;
static void uvria_considera_gu_3(uvria_EscolhaGu_3 *s,uvria_CPlayer_3 *j,int i,int pula,uvria_TPoint gol){
    int t=uvria_espera_gu_3(j,i);uvria_TPoint p;const uvria_TPoint *alvo;
    if(t<20){t=uvria_tempo_curto_3(j,s->tempo_voltado);if(t<0)return;const uvria_TPoint3D *v=&uvria_cBallProj.amostras[(uvria_cBallProj.primeiro+t)%320].posicao;p=(uvria_TPoint){v->x,v->y};alvo=&p;}
    else{alvo=&j->ponto_tomada;p=*alvo;}
    int x=(int)((unsigned)j->posicao.x-p.x)/1024,y=(int)((unsigned)j->posicao.y-p.y)/1024;
    int a=uvria_CPlayer_GetRotPoint(j,gol),b=uvria_CPlayer_GetRotPoint(j,*alvo);
    if(i!=pula&&t<s->tempo_voltado&&uvria_dif_angular_gu_3(a,b)<4096){s->voltado=i;s->tempo_voltado=t;}
    if(i!=pula&&t<s->tempo){s->jogador=i;s->tempo=t;s->quadrado=(unsigned)x*x+(unsigned)y*y;}
}
/* _Z26GU_FindBestInterceptPlayeriiib @0030b260
*/
int uvria_GU_FindBestInterceptPlayer(int time,int atual,int pula,bool considerar){
    int limite;if(atual<0){atual=-1;limite=(unsigned)uvria_cBallProj.total-4;}else limite=uvria_tGame.jogadores[time][atual]->espera_giro;
    int outro=1-time;if(uvria_tGame.linear_trave[outro]<0xa0000||!considerar)return uvria_busca_simples_gu_3(time,atual,pula,limite);
    uvria_TPoint gol=uvria_G_vGoalPos[outro];int rival=uvria_tGame.jogadores[outro][0]->espera_giro;
    for(int i=1;i<11;i++){int t=uvria_tGame.jogadores[outro][i]->espera_giro;if(t<rival)rival=t;}
    uvria_EscolhaGu_3 s={atual,limite,-1,10000,INT32_MAX};
    for(int i=0;i<11;i++)uvria_considera_gu_3(&s,uvria_tGame.jogadores[time][i],i,pula,gol);
    if(s.jogador!=s.voltado&&(int)((unsigned)s.tempo_voltado-s.tempo)<61&&s.quadrado>=16384&&s.tempo>=45){
        /* O índice -1 é o ponteiro imediatamente anterior à fileira no ARM: o segundo bandeirinha antes da primeira, ou o último jogador do outro time antes da segunda. */
        uvria_CPlayer_3 *j=s.jogador<0?(time?uvria_tGame.jogadores[0][10]:uvria_tGame.bandeira_dir):uvria_tGame.jogadores[time][s.jogador];
        int a=uvria_XMATH_ArcTan((unsigned)uvria_cBall.posicao.y-j->posicao.y,(unsigned)j->posicao.x-uvria_cBall.posicao.x);
        int b=uvria_XMATH_ArcTan(0u-uvria_cBall.velocidade.y,uvria_cBall.velocidade.x);
        if(uvria_dif_angular_gu_3(a,b)>511&&rival>s.tempo_voltado)return s.voltado;
    }
    return s.jogador;
}
