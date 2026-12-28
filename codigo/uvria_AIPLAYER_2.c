/* Avaliação e execução das ações da IA dos jogadores. */
#include "uvria_pontos.h"

typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x2c-0x10],equipe,numero,fora,desconhecido_2f;
    int32_t estado;
    uint8_t desconhecido_34[0x68-0x34],cabeca_presa,desconhecido_69[0x84-0x69];
    uint32_t distancia_oponente;
    uint8_t desconhecido_88[4];
    uint32_t distancias_rot[16];
    uint8_t desconhecido_cc[4];
    uint32_t distancia_bola;
    uint8_t desconhecido_d4[0x114-0xd4 + UVRIA_PONTEIROS(1)];
    uvria_TPoint destino;
    int32_t distancia_destino,ritmo;
    uint8_t desconhecido_124[8];
    int32_t acao;
    int8_t espera_acao;
} uvria_JogadorAIPLAYER_2;
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,equipe,0x2c);
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,cabeca_presa,0x68);
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,distancias_rot,0x8c);
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,distancia_bola,0xd0);
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,destino,0x114);
UVRIA_LAYOUT32(uvria_JogadorAIPLAYER_2,espera_acao,0x130);

typedef struct {
    uint8_t ativa,forca,desconhecido_2,duracao;
    int16_t rot;
} uvria_BotaoAIPLAYER_2;
UVRIA_TAMANHO32(uvria_BotaoAIPLAYER_2,6);
typedef struct {
    uint8_t desconhecido_0[7],equipe,desconhecido_8[4];
    uvria_JogadorAIPLAYER_2 *jogador;
    uint8_t desconhecido_10[4],alvo,desconhecido_15[3];
    uvria_TPoint pos_alvo;
    uint8_t desconhecido_20[0x34-0x20];
    uvria_BotaoAIPLAYER_2 chute,passe,lob;
    uint8_t desconhecido_46[6],sprint,desconhecido_4d[0x62-0x4d],forca_sprint,desconhecido_63[0x74-0x63];
    int32_t rot;
} uvria_ControleAIPLAYER_2;
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,jogador,0xc);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,alvo,0x14);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,chute,0x34);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,passe,0x3a);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,lob,0x40);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,sprint,0x4c);
UVRIA_LAYOUT32(uvria_ControleAIPLAYER_2,rot,0x74);

typedef struct {
    uint8_t desconhecido_0[0x6c];
    int32_t drible,rot_drible,limpeza,passe_frente;
    int8_t alvo_frente;
    uint8_t desconhecido_7d[0xb];
    int32_t passe_seguro;
    int8_t alvo_seguro;
    uint8_t desconhecido_8d[0xb];
    int32_t passe_alto;
    uint8_t desconhecido_9c[0x10];
    int32_t cruzamento;
    int8_t alvo_cruzamento;
    uint8_t desconhecido_b1[0xdc-0xb1];
    int32_t desarme;
    uint8_t desconhecido_e0[0x10];
    int32_t avaliar_frente,avaliar_seguro,avaliar_alto,avaliar_cruzamento;
    uint8_t desconhecido_100[4];
    int32_t drible_gol,drible_livre,drible_recuo,recepcao,correr_bola;
    uint8_t desconhecido_118[0xc];
    int32_t finta;
    uint8_t desconhecido_128[4];
    int32_t drible_oponente;
    uint8_t desconhecido_130[0x10];
    struct {int32_t distancia;uint8_t desconhecido_4[0x20];} dados[11];
    uint8_t desconhecido_2cc[0x5a4-0x2cc];
    int32_t nivel_deslize;
    uint8_t desconhecido_5a8[0x30];
    int32_t escala_desarme;
    uint8_t desconhecido_5dc[0x608-0x5dc];
} uvria_EstadoAIPLAYER_2;
UVRIA_LAYOUT32(uvria_EstadoAIPLAYER_2,limpeza,0x74);
UVRIA_LAYOUT32(uvria_EstadoAIPLAYER_2,cruzamento,0xac);
UVRIA_LAYOUT32(uvria_EstadoAIPLAYER_2,recepcao,0x110);
UVRIA_LAYOUT32(uvria_EstadoAIPLAYER_2,dados,0x140);
UVRIA_LAYOUT32(uvria_EstadoAIPLAYER_2,nivel_deslize,0x5a4);
UVRIA_TAMANHO32(uvria_EstadoAIPLAYER_2,0x608);

typedef struct {
    uint8_t ativa,desconhecido_1[0xf];
    uint16_t jogador;
    uint8_t desconhecido_12[2];
    int32_t tempo;
    uint8_t desconhecido_18[0x10 + UVRIA_PONTEIROS(1)];
} uvria_CorridaAIPLAYER_2;
UVRIA_TAMANHO32(uvria_CorridaAIPLAYER_2,0x28);
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorAIPLAYER_2 *jogadores[2][11];
    uint8_t desconhecido_6c[0x7a2c-0x6c + UVRIA_PONTEIROS(49)];
    uvria_EstadoAIPLAYER_2 ia[2];
    uint8_t desconhecido_863c[0x8a08-0x863c + UVRIA_PONTEIROS(19)];
    int32_t cena;
    uint8_t desconhecido_8a0c[0x2c];
    int32_t tempo_cena;
    uint8_t desconhecido_8a3c[0x8c34-0x8a3c + UVRIA_PONTEIROS(2)];
    int32_t espaco[2];
    uint8_t desconhecido_8c3c[0x10 + UVRIA_PONTEIROS(4)];
    uvria_JogadorAIPLAYER_2 *mais_proximo[2];
    uint8_t desconhecido_8c54[0x14];
    int32_t distancia_gol[2];
    uint8_t desconhecido_8c70[0x60];
    int32_t alvo_desarme[2];
    uint8_t desconhecido_8cd8[8];
    int32_t alvo_deslize[2];
    uint8_t desconhecido_8ce8[8];
    int32_t tempo_bola[2];
    uint8_t desconhecido_8cf8[0x8e4c-0x8cf8];
    int32_t alvo_ataque[2];
    uint8_t desconhecido_8e54[0x80 + UVRIA_PONTEIROS(1)];
    uvria_CorridaAIPLAYER_2 corrida[2];
    uint8_t desconhecido_8f24[0x9170-0x8f24 + UVRIA_PONTEIROS(1)];
    int32_t espera_passe,espera_desarme;
    uint8_t desconhecido_9178[8];
    int32_t fator_desarme[2];
    uint8_t desconhecido_9188[0x18];
    int32_t fator_adversario[2];
    uint8_t desconhecido_91a8[8];
    int32_t tempo_finta;
} uvria_GameAIPLAYER_2;
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,ia,0x7a2c);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,cena,0x8a08);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,mais_proximo,0x8c4c);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,tempo_bola,0x8cf0);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,corrida,0x8ed4);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,corrida[0].tempo,0x8ee8);
UVRIA_LAYOUT32(uvria_GameAIPLAYER_2,tempo_finta,0x91b0);

typedef struct {uvria_TPoint3D posicao;} uvria_BolaAIPLAYER_2;
typedef struct {uint8_t desconhecido_0;} uvria_BolaProjAIPLAYER_2;
UVRIA_JOGO(tGame) extern uvria_GameAIPLAYER_2 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaAIPLAYER_2 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_BolaProjAIPLAYER_2 uvria_cBallProj;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int c,int d);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int valor,int minimo,int maximo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(const uvria_JogadorAIPLAYER_2 *este,uvria_TPoint ponto);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE8TPoint3D) extern int uvria_CPlayer_GetRotPoint_3d(const uvria_JogadorAIPLAYER_2 *este,uvria_TPoint3D ponto);
UVRIA_JOGO(_ZN7CPlayer10GetRotBallEv) extern int uvria_CPlayer_GetRotBall(const uvria_JogadorAIPLAYER_2 *este);
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int uvria_GM_BlendAngle(int a,int b,int f);
UVRIA_JOGO(_Z28GU_GetPlayerForwardBestSpaceP7CPlayeriiPs) extern void uvria_GU_GetPlayerForwardBestSpace(uvria_JogadorAIPLAYER_2 *j,int rot,int modo,int16_t *saida);
UVRIA_JOGO(_Z10PLY_RUN_OKP7CPlayer) extern bool uvria_PLY_RUN_OK(uvria_JogadorAIPLAYER_2 *jogador);
UVRIA_JOGO(_Z24GU_GetNearestPlayerInRoti6TPointiiiPP7CPlayeri) extern int uvria_GU_GetNearestPlayerInRot(int time,uvria_TPoint origem,int rot,int lateral,int amplitude,uvria_JogadorAIPLAYER_2 **achado,int ignorado);
UVRIA_JOGO(_ZN9CBallProj12GetTimePos3DEP8TPoint3Di) extern void uvria_CBallProj_GetTimePos3D(uvria_BolaProjAIPLAYER_2 *este,uvria_TPoint3D *ponto,int tempo);
UVRIA_JOGO(_Z16GDIFF_AdjustKickiP17TControllerButton) extern void uvria_GDIFF_AdjustKick(int time,uvria_BotaoAIPLAYER_2 *botao);
static int32_t soma_ap(int a,int b){return (int32_t)((uint32_t)a+b);}
static int32_t dif_ap(int a,int b){return (int32_t)((uint32_t)a-b);}
static int32_t mult_ap(int a,int b){return (int32_t)((uint32_t)a*b);}
static int abs_ap(int a){return a<0?dif_ap(0,a):a;}
static int ang_ap(int a,int b){return abs_ap((int)(((uint32_t)a+0x2000-b)&0x3fff)-0x2000);}
static bool cena_ap(void){return uvria_tGame.cena==15 || uvria_tGame.cena==6;}
static int raiz_ap(int a){return a>=0?(int)sqrt((double)(float)a):0;}
static uvria_TPoint bola_ap(void){return (uvria_TPoint){uvria_cBall.posicao.x,uvria_cBall.posicao.y};}
static int rot_pontos_ap(uvria_TPoint a,uvria_TPoint b){return uvria_XMATH_ArcTan(dif_ap(a.y,b.y),dif_ap(b.x,a.x));}

/* _Z26AIPLAYER_EvaluateLooseBallP7CPlayerP11TController @002aae00
*/
void uvria_AIPLAYER_EvaluateLooseBall(uvria_JogadorAIPLAYER_2 *este,uvria_ControleAIPLAYER_2 *controle)
{
    int time=controle->equipe;
    uvria_EstadoAIPLAYER_2 *ia=&uvria_tGame.ia[time];
    uvria_JogadorAIPLAYER_2 *outro=uvria_tGame.mais_proximo[1-time];
    if (!este->cabeca_presa && este->estado!=1 && !outro->cabeca_presa) {
        int ritmo=este->ritmo;
        if (uvria_tGame.corrida[time].tempo>0) {
            if (uvria_tGame.tempo_bola[time]<ritmo) goto limpa;
            if (uvria_tGame.corrida[time].ativa && uvria_tGame.corrida[time].jogador==este->numero) {
                ia->recepcao=ritmo<20?0x800:0x1000;return;
            }
        }
        if (ritmo<20) ia->correr_bola=0x800;
        else if (este->distancia_destino<0x8000 && (ritmo<outro->ritmo || este->distancia_bola<outro->distancia_bola)) ia->correr_bola=0x1000;
        else ia->correr_bola=0x200;
        return;
    }
limpa:
    ia->recepcao=0;ia->correr_bola=0;
}

/* _Z27AIPLAYER_DefensiveClearanceP11TController @002abe00
*/
int uvria_AIPLAYER_DefensiveClearance(uvria_ControleAIPLAYER_2 *este)
{
    int rot=este->jogador->rot,alvo=(1-este->equipe)*0x2000;
    if (ang_ap(rot,este->equipe*0x2000)<0x400) alvo=(uvria_cBall.posicao.x<0?0x2000:0)|0x1000;
    int d=alvo+uvria_XSYS_Random(0x1000)-0x800;
    unsigned a=((unsigned)rot+0x2000-d)&0x3fff;
    if (ang_ap(rot,d)>0x1000) d=a<0x2000?rot+0x1000:rot-0x1000;
    este->chute.duracao=30;este->chute.rot=(int16_t)d;este->rot=(int16_t)d;
    este->chute.forca=(uint8_t)(uvria_XSYS_Random(20)+10);este->alvo=255;
    return 1;
}

/* _Z27AIPLAYER_DribbleTowardsGoalP11TControllerb @002acd88
*/
int uvria_AIPLAYER_DribbleTowardsGoal(uvria_ControleAIPLAYER_2 *este,bool direto)
{
    const uvria_JogadorAIPLAYER_2 *j=este->jogador;
    int r;bool sprint=false;
    if (direto) {
        r=rot_pontos_ap(bola_ap(),uvria_G_vGoalPos[1-este->equipe]);
        este->rot=(int16_t)r;
        sprint=ang_ap(r,j->rot)<0x96c && (abs_ap(uvria_cBall.posicao.y)<=0x108000 || j->distancia_oponente<=0x4000);
    } else {
        uvria_EstadoAIPLAYER_2 *ia=&uvria_tGame.ia[este->equipe];
        r=ia->rot_drible;este->rot=(int16_t)r;
        if (ia->drible==0x1000 && ang_ap(r,j->rot)<0x96c && (abs_ap(uvria_cBall.posicao.y)<=0x108000 || j->distancia_oponente<=0x9000))
            sprint=este->forca_sprint || uvria_XSYS_Random(0x20)==0;
    }
    este->sprint=sprint;return 1;
}

/* _Z23AIPLAYER_OffensiveCrossP11TControlleri @002ac8ac
*/
int uvria_AIPLAYER_OffensiveCross(uvria_ControleAIPLAYER_2 *este,int alvo)
{
    int rot=(1-este->equipe)*0x2000;
    if (ang_ap(este->jogador->rot,rot)<=0x1000 && abs_ap(uvria_cBall.posicao.x)>=0x90000) alvo=255;
    else {
        uvria_JogadorAIPLAYER_2 *j=uvria_tGame.jogadores[este->equipe][alvo];
        rot=rot_pontos_ap(bola_ap(),(uvria_TPoint){j->posicao.x,j->posicao.y});
    }
    int forca=uvria_XMATH_InterpolateClamp(abs_ap(uvria_cBall.posicao.x),0x50000,0x128000,15,30)-uvria_XSYS_Random(7);
    int sorte=uvria_XSYS_Random(100);
    uvria_BotaoAIPLAYER_2 *botao;
    if (sorte<50 || este->jogador->distancia_oponente/1024<49) botao=&este->lob;
    else if (sorte<75 || forca<=14) botao=&este->passe;
    else botao=&este->chute;
    botao->duracao=30;botao->rot=(int16_t)rot;este->rot=(int16_t)rot;botao->forca=(uint8_t)forca;este->alvo=(uint8_t)alvo;
    return 1;
}

/* _Z32AIPLAYER_EvaluateDefensiveTackleP7CPlayer @002ac700
*/
int uvria_AIPLAYER_EvaluateDefensiveTackle(uvria_JogadorAIPLAYER_2 *este)
{
    int time=este->equipe,adv=1-time,valor=0,fator=uvria_tGame.ia[time].escala_desarme;
    if ((uvria_tGame.jogadores[adv][uvria_tGame.alvo_desarme[adv]]->distancia_bola>>16)==0 && uvria_cBall.posicao.z<0x4000) {
        int a=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[time]/1024,0xc0,0x3c0,0,0x1000);
        int b=uvria_XMATH_InterpolateClamp(mult_ap(fator,uvria_tGame.fator_desarme[time])/1024,0x960,0x4b0,0,0x1000);
        int c=uvria_XMATH_InterpolateClamp(mult_ap(fator,uvria_tGame.fator_adversario[adv])/1024,0x1e0,0xf0,0,0x1000);
        int d=uvria_XMATH_InterpolateClamp(mult_ap(fator,uvria_tGame.espera_desarme)/1024,0x1e0,0xf0,0,0x1000);
        if (b<a) a=b;if (c<a) a=c;if (d<a) a=d;valor=0x1000-a;
    }
    uvria_tGame.ia[time].desarme=valor;
    return valor;
}

/* _Z35AIPLAYER_EvaluateDefensiveClearanceP7CPlayer @002abc64
*/
int uvria_AIPLAYER_EvaluateDefensiveClearance(uvria_JogadorAIPLAYER_2 *este)
{
    int t=este->equipe;uvria_EstadoAIPLAYER_2 *ia=&uvria_tGame.ia[t];
    if (!este->numero && (este->cabeca_presa || este->ritmo<20)) {ia->limpeza=0x1000;return 0x1000;}
    if (uvria_tGame.tempo_bola[1-t]>soma_ap(uvria_tGame.tempo_bola[t],30) && este->distancia_oponente>=0x6401) return 0;
    ia->limpeza=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[t]/1024,0x3c0,0x140,0,0x1000);
    if (este->distancia_destino<0x8000) {
        int f=uvria_XMATH_InterpolateClamp(ia->dados[este->numero].distancia/1024,0x140,0xc0,0,0x1000);
        ia->limpeza=mult_ap(ia->limpeza,f)/4096;
    }
    return este->acao && este->espera_acao>=1?0:ia->limpeza;
}

/* _Z30AIPLAYER_OffensiveCrossGetInfoP7CPlayer @002aca34
*/
void uvria_AIPLAYER_OffensiveCrossGetInfo(uvria_JogadorAIPLAYER_2 *este)
{
    int t=este->equipe,lado=1-2*t;
    uvria_EstadoAIPLAYER_2 *ia=&uvria_tGame.ia[t];
    ia->alvo_cruzamento=-1;
    ia->cruzamento=uvria_XMATH_InterpolateClamp(mult_ap(lado,este->posicao.y)/1024,0x420,0x760,0,0x1000);
    int f=uvria_XMATH_InterpolateClamp(abs_ap(este->posicao.x)/1024,0x140,0x2c0,0,0x1000);
    ia->cruzamento=mult_ap(f,ia->cruzamento)/4096;
    int r=uvria_XSYS_Random(0x1000); r=uvria_XSYS_Random(r);
    ia->cruzamento=soma_ap(ia->cruzamento,r);
    if (ia->cruzamento>0xe00) ia->cruzamento=0xe00;
    if (!ia->cruzamento) return;
    int menor=INT32_MAX,alvo=-1;
    for(int i=1;i<=10;i++) {
        if (este->numero==i) continue;
        uvria_JogadorAIPLAYER_2 *j=uvria_tGame.jogadores[t][i];
        if (abs_ap(j->posicao.x)>0xb0000 || mult_ap(j->posicao.y,lado)<0x128000) continue;
        int d=abs_ap(dif_ap((int)j->distancia_bola,0xc0000));
        if(d<menor){menor=d;alvo=i;}
    }
    if (alvo<0 || menor>0x40000) ia->cruzamento=0;
    else ia->alvo_cruzamento=(int8_t)alvo;
}

/* _Z30AIPLAYER_EvaluateOffensiveDeekP7CPlayerP11TController @002acbcc
 * O vetor direcional representa quadrados não negativos da distância dentro do campo. NaN não ocorre no domínio.
*/
void uvria_AIPLAYER_EvaluateOffensiveDeek(uvria_JogadorAIPLAYER_2 *este,uvria_ControleAIPLAYER_2 *controle)
{
    (void)controle;
    int t=este->equipe;
    if (!este->cabeca_presa || uvria_tGame.fator_adversario[t]<=29 || !este->numero || uvria_tGame.tempo_finta<=179 || (cena_ap() && uvria_tGame.tempo_cena<90)) return;
    int f=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[1-t]/1024,0x780,0x1e0,0,0x1000);
    int chance=uvria_XSYS_Random(soma_ap(f,mult_ap(uvria_tGame.fator_adversario[t],4)));
    if (chance>0xfff) chance=0x1000;
    int i=((este->rot+0x200)&0x3fff)>>10;
    int raiz=raiz_ap((int)este->distancias_rot[i]);
    int a=uvria_XMATH_InterpolateClamp(raiz,0x140,0x60,0,0x1000);
    uvria_tGame.ia[t].finta=mult_ap(a,chance)/4096;
}

/* _Z21AIPLAYER_LooseBallGetP7CPlayerP11TController @002aac54
*/
int uvria_AIPLAYER_LooseBallGet(uvria_JogadorAIPLAYER_2 *este,uvria_ControleAIPLAYER_2 *controle)
{
    int t=controle->equipe,ritmo=este->ritmo,rot;
    controle->sprint=uvria_tGame.tempo_bola[t]<soma_ap(ritmo,20);
    if (ritmo>60 || controle->sprint) rot=(int16_t)uvria_CPlayer_GetRotPoint(este,este->destino);
    else if (abs_ap(este->destino.y)>0x1a8000) rot=este->rot<=0x2000?0x1000:0x3000;
    else if (abs_ap(este->destino.x)>0x118000) rot=ang_ap(este->rot,0)<0x1000?0:0x2000;
    else if (cena_ap() && uvria_tGame.tempo_cena<90) rot=(int16_t)(uvria_XSYS_Random(0x1000)+(t?0x2000:0)-0x800);
    else {
        rot=uvria_CPlayer_GetRotPoint(este,uvria_G_vGoalPos[1-t]);
        rot=uvria_GM_BlendAngle(rot,este->rot,0x80);
        int16_t saida=(int16_t)controle->rot;
        uvria_GU_GetPlayerForwardBestSpace(este,rot,1,&saida);
        rot=saida;
    }
    controle->rot=rot;return 1;
}

/* _Z37AIPLAYER_EvaluateDefensiveSlideTackleP7CPlayer @002ac454
 * sqrt de NaN exige quadrado negativo; com coordenadas +/- 2 milhões e divisor 256 não há overflow da soma dos quadrados.
*/
int uvria_AIPLAYER_EvaluateDefensiveSlideTackle(uvria_JogadorAIPLAYER_2 *este)
{
    int t=este->equipe,adv=1-t;
    uvria_JogadorAIPLAYER_2 *j=uvria_tGame.jogadores[adv][uvria_tGame.alvo_deslize[adv]];
    int r=uvria_CPlayer_GetRotPoint_3d(este,uvria_cBall.posicao);
    int dx=dif_ap(este->destino.x,este->posicao.x)/256,dy=dif_ap(este->destino.y,este->posicao.y)/256;
    int d=raiz_ap(soma_ap(mult_ap(dx,dx),mult_ap(dy,dy)))*256;
    if (uvria_PLY_RUN_OK(este)!=1 || uvria_XSYS_Random(100)<=39) return 0;
    int nivel=uvria_tGame.ia[t].nivel_deslize;
    if (uvria_XMATH_InterpolateClamp(nivel,0,3,0,0xdc000)>mult_ap(uvria_cBall.posicao.y,2*t-1)) return 0;
    if (d>soma_ap(uvria_XMATH_InterpolateClamp(nivel,0,3,0x10000,0x8000),0x2000)) return 0;
    if (!uvria_XMATH_InterpolateClamp(d,0x4000,0x10000,0,0x1000)) return 0;
    if (!uvria_XMATH_InterpolateClamp(dif_ap(j->ritmo,este->ritmo),5,1,0,0x1000)) return 0;
    if (ang_ap(r,este->rot)>0x800) return 0;
    if (ang_ap(r,uvria_CPlayer_GetRotBall(j))<0x800 && este->distancia_bola>j->distancia_bola) return 0;
    return 0x1000;
}

/* _Z24AIPLAYER_CPUGetSafetyRotP7CPlayer @002acf10
 * Os quadrados direcionais são unsigned. O segundo sqrt só pode dar NaN fora das dimensões do campo.
*/
int uvria_AIPLAYER_CPUGetSafetyRot(uvria_JogadorAIPLAYER_2 *este)
{
    int base=((este->rot+0x200)&0x3fff)>>10,melhor=0,saida=0;
    for (int i=base-4;i<=base+4;i++) {
        int d=(int)sqrt((double)(float)este->distancias_rot[i&15])*1024;
        if (d>0xa0000) d=0xa0000;
        if (d<=melhor) continue;
        int rot=(i&15)*1024;
        float a=(float)(rot*2)*3.14159274f*6.103515625e-05f;
        int s=(int)((double)sinf(a)*16384.0)/16;
        int c=(int)((double)cosf(a)*16384.0)/16;
        int x=soma_ap(este->posicao.x,mult_ap(s,d)/1024),y=soma_ap(este->posicao.y,mult_ap(-c,d)/1024);
        int xx=x,yy=y;
        if (xx>0x128000) xx=0x128000;else if(xx<-0x128000) xx=-0x128000;
        if (yy>0x1b8000) yy=0x1b8000;else if(yy<-0x1b8000) yy=-0x1b8000;
        if (xx!=x || yy!=y) {
            int dx=dif_ap(xx,este->posicao.x)/256,dy=dif_ap(yy,este->posicao.y)/256;
            d=raiz_ap(soma_ap(mult_ap(dx,dx),mult_ap(dy,dy)))*256;
        }
        if (d<=melhor) continue;
        int n=uvria_GU_GetNearestPlayerInRot(1-este->equipe,(uvria_TPoint){este->posicao.x,este->posicao.y},rot,0x14000,0x800,0,-1);
        if (n<d) d=n;
        if(d>melhor){melhor=d;saida=rot;}
    }
    return saida&0x3fff;
}

/* _Z29AIPLAYER_LooseBallPassReceiveP7CPlayerP11TController @002aa980
*/
int uvria_AIPLAYER_LooseBallPassReceive(uvria_JogadorAIPLAYER_2 *este,uvria_ControleAIPLAYER_2 *controle)
{
    int t=controle->equipe,adv=1-t,ritmo=este->ritmo,lado=1-2*t,rot;
    if (ritmo>15 && (abs_ap(uvria_cBall.posicao.y)>0x1a8000 || abs_ap(uvria_cBall.posicao.x)>0x118000)) {
        controle->rot=(int16_t)uvria_CPlayer_GetRotPoint(este,(uvria_TPoint){0,0});return 1;
    }
    if (cena_ap() && uvria_tGame.tempo_cena<30) {
        int f=uvria_XSYS_Random(0x80);
        controle->rot=(int16_t)uvria_GM_BlendAngle(t*0x2000,controle->jogador->rot,f);return 1;
    }
    if (mult_ap(uvria_cBall.posicao.y,lado)<=mult_ap(uvria_tGame.alvo_ataque[adv],lado)) {
        uvria_JogadorAIPLAYER_2 *outro=uvria_tGame.mais_proximo[adv];
        if (outro->ritmo<soma_ap(ritmo,30)) {
            controle->rot=(int16_t)uvria_CPlayer_GetRotPoint(este,este->destino);
            if (soma_ap(este->ritmo,10)<=outro->ritmo) return 1;
            controle->sprint=1;return 1;
        }
        if (ritmo<=60 && (ritmo<31 || (abs_ap(este->destino.y)<=0x198000 && abs_ap(este->destino.x)<=0x108000))) {
            if (uvria_tGame.espera_passe<15 && este->distancia_oponente>0x6400 && uvria_tGame.distancia_gol[adv]>0x140000) rot=-1;
            else {
                int16_t saida=(int16_t)controle->rot;
                int r=uvria_CPlayer_GetRotPoint(este,uvria_G_vGoalPos[adv]);
                uvria_GU_GetPlayerForwardBestSpace(este,r,2,&saida);
                rot=saida;
            }
            controle->rot=rot;return 1;
        }
    }
    controle->rot=(int16_t)uvria_CPlayer_GetRotPoint(este,este->destino);
    controle->sprint=1;return 1;
}

/* _Z28AIPLAYER_OffensiveExecuteLobP11TControlleri6TPoint @002ae3d4
 * O endereço do ponto recebido por valor e do destino dentro do controle nunca é igual.
*/
int uvria_AIPLAYER_OffensiveExecuteLob(uvria_ControleAIPLAYER_2 *este,int alvo,uvria_TPoint destino)
{
    uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,12);
    uvria_TPoint origem={p.x,p.y};
    int d=uvria_XMATH_Distance(&origem,&destino);
    este->lob.duracao=30;
    este->lob.rot=(int16_t)rot_pontos_ap(origem,destino);este->rot=este->lob.rot;
    este->lob.forca=(uint8_t)uvria_XMATH_InterpolateClamp(d,0,0x1b8000,1,30);
    este->alvo=(uint8_t)alvo;este->pos_alvo=destino;
    uvria_GDIFF_AdjustKick(este->equipe,&este->lob);
    return 1;
}

/* _Z29AIPLAYER_OffensiveExecutePassP11TControlleri6TPoint @002af074
 * O endereço do ponto recebido por valor e do destino dentro do controle nunca é igual.
*/
int uvria_AIPLAYER_OffensiveExecutePass(uvria_ControleAIPLAYER_2 *este,int alvo,uvria_TPoint destino)
{
    uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,12);
    uvria_TPoint origem={p.x,p.y};
    int d=uvria_XMATH_Distance(&origem,&destino);
    este->passe.duracao=30;
    este->passe.rot=(int16_t)rot_pontos_ap(origem,destino);este->rot=este->passe.rot;
    este->passe.forca=(uint8_t)uvria_XMATH_InterpolateClamp(d,0,0xf0000,1,30);
    este->alvo=(uint8_t)alvo;este->pos_alvo=destino;
    uvria_GDIFF_AdjustKick(este->equipe,&este->passe);return 1;
}

/* _Z22AIPLAYER_OffensiveShotP11TController @002af144
*/
int uvria_AIPLAYER_OffensiveShot(uvria_ControleAIPLAYER_2 *este)
{
    int t=este->jogador->equipe;
    uvria_TPoint3D p;
    uvria_CBallProj_GetTimePos3D(&uvria_cBallProj,&p,12);
    uvria_XSYS_Random(2);uvria_XSYS_Random(2);
    int a=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[1-t]/1024,0x180,0x640,1,30);
    int f=uvria_XMATH_Clamp(a+uvria_XSYS_Random(7)-3,3,30);
    int y=(1-2*t)*0x1b8000;
    int r1=uvria_XMATH_ArcTan(dif_ap(p.y,y),dif_ap(-0x20000,p.x));
    int r2=uvria_XMATH_ArcTan(dif_ap(p.y,y),dif_ap(0x20000,p.x));
    int r=uvria_XSYS_Random((int)(((uint32_t)0x2000-r1+r2)&0x3fff)-0x2000);
    este->chute.rot=(int16_t)(((uint32_t)r+r1)&0x3fff);
    este->chute.forca=(uint8_t)f;
    uvria_GDIFF_AdjustKick(este->equipe,&este->chute);
    este->rot=este->chute.rot;
    este->chute.duracao=30;este->alvo=255;return 1;
}

UVRIA_JOGO(_Z36AIPLAYER_OffensiveGetForwardPassInfoP7CPlayer) extern void uvria_AIPLAYER_OffensiveGetForwardPassInfo(uvria_JogadorAIPLAYER_2 *este);
UVRIA_JOGO(_Z33AIPLAYER_OffensiveGetSafePassInfoP7CPlayer) extern void uvria_AIPLAYER_OffensiveGetSafePassInfo(uvria_JogadorAIPLAYER_2 *este);
UVRIA_JOGO(_Z28AIPLAYER_OffensiveLobGetInfoP7CPlayer) extern void uvria_AIPLAYER_OffensiveLobGetInfo(uvria_JogadorAIPLAYER_2 *este);
/* _Z33AIPLAYER_EvaluateOffensivePassingP7CPlayer @002ae4a4
*/
void uvria_AIPLAYER_EvaluateOffensivePassing(uvria_JogadorAIPLAYER_2 *este)
{
    bool cruzar=uvria_tGame.espaco[0]>0x18000 && uvria_tGame.espaco[1]>0x18000 && uvria_tGame.tempo_bola[0]>20 && uvria_tGame.tempo_bola[1]>20;
    uvria_EstadoAIPLAYER_2 *ia=&uvria_tGame.ia[este->equipe];
    ia->avaliar_alto=0;ia->avaliar_frente=0;ia->avaliar_seguro=0;
    uvria_AIPLAYER_OffensiveCrossGetInfo(este);
    ia->avaliar_cruzamento=ia->cruzamento;
    if (cruzar) return;
    uvria_AIPLAYER_OffensiveGetForwardPassInfo(este);
    if (ia->alvo_frente>=0) ia->avaliar_frente=ia->passe_frente;
    uvria_AIPLAYER_OffensiveGetSafePassInfo(este);
    if (ia->alvo_seguro>0) ia->avaliar_seguro=ia->passe_seguro;
    uvria_AIPLAYER_OffensiveLobGetInfo(este);
    ia->avaliar_alto=ia->passe_alto;
}

UVRIA_JOGO(_Z37GC_SelectPlayerEnsurePlayerControlledii) extern void uvria_GC_SelectPlayerEnsurePlayerControlled(int time,int jogador);
UVRIA_JOGO(_Z42AIPLAYER_EvaluateOffensiveDribbleGoalwardsP7CPlayerP11TController) extern int uvria_AIPLAYER_EvaluateOffensiveDribbleGoalwards(uvria_JogadorAIPLAYER_2 *jogador,uvria_ControleAIPLAYER_2 *controle);

