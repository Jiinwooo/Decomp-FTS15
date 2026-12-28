/* IA individual: escolha de rota, drible e finalização. */
#include "uvria_AIPLAYER_3.h"
UVRIA_JOGO(cBall) extern uvria_BolaIA_3 uvria_cBall;
UVRIA_JOGO(_Z24GU_GetNearestPlayerInRoti6TPointiiiPP7CPlayeri) extern int uvria_GU_GetNearestPlayerInRot(int time,uvria_TPoint p,int rot,int distancia,int abertura,uvria_CPlayer_3 **achado,int exclui);
UVRIA_JOGO(_ZN7CPlayer11GetRotPointE6TPoint) extern int uvria_CPlayer_GetRotPoint(uvria_CPlayer_3 *j,uvria_TPoint p);
static int uvria_sub_ia_3(int a,int b){return (int32_t)((uint32_t)a-b);}
static int uvria_abs_ia_3(int a){return a<0?(int32_t)(0u-a):a;}
static bool uvria_tenta_lado_drible_3(uvria_ControleIA_3 *c,int rot,int sentido)
{
    float ang=(float)(int32_t)(2u*rot)*3.14159274f*0.00006103515625f;
    int sn=(int)((double)sinf(ang)*16384.0)/16,cs=(int)((double)cosf(ang)*16384.0)/16;
    int dy=-160*cs;if((int32_t)((uint32_t)dy*sentido)<0)return false;
    uvria_TPoint alvo={(uint32_t)uvria_cBall.pos.x+160u*sn,(uint32_t)uvria_cBall.pos.y+dy};
    int para=uvria_CPlayer_GetRotPoint(c->jogador,alvo);uvria_CPlayer_3 *j=c->jogador;
    int x=uvria_sub_ia_3(alvo.x,j->posicao.x)/1024,y=uvria_sub_ia_3(alvo.y,j->posicao.y)/1024;
    int desvio=(int)(((uint32_t)para+8192-j->rot)&16383)-8192;
    c->rot=(int16_t)para;c->pique=(int32_t)((uint32_t)x*x+(uint32_t)y*y)>0x9000 && uvria_abs_ia_3(desvio)<2048;return true;
}
/* _Z37AIPLAYER_OffensiveDribbleBeatOpponentP7CPlayerP11TController @002ad248
*/
bool uvria_AIPLAYER_OffensiveDribbleBeatOpponent(uvria_CPlayer_3 *j,uvria_ControleIA_3 *c)
{
    int outro=1-j->time,sentido=1-2*j->time;uvria_CPlayer_3 *frente=0,*lateral;
    int centro=uvria_GU_GetNearestPlayerInRot(outro,uvria_cBall.pos,j->rot,0x14000,2048,&frente,-1);
    int esq=uvria_GU_GetNearestPlayerInRot(outro,uvria_cBall.pos,j->rot-2048,0x14000,2048,&lateral,-1);
    int dir=uvria_GU_GetNearestPlayerInRot(outro,uvria_cBall.pos,j->rot+2048,0x14000,2048,&lateral,-1);
    if(esq>centro && esq>dir)return uvria_tenta_lado_drible_3(c,j->rot-2048,sentido);
    if(dir>centro)return uvria_tenta_lado_drible_3(c,j->rot+2048,sentido);
    c->rot=(int16_t)j->rot;return true;
}

UVRIA_JOGO(tGame) extern uvria_PartidaIA_3 uvria_tGame;
UVRIA_JOGO(G_vGoalPos) extern const uvria_TPoint uvria_G_vGoalPos[2];
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z30GU_GetFutureNearestPlayerInRoti6TPointiiPP7CPlayeri) extern int uvria_GU_GetFutureNearestPlayerInRot(int time,uvria_TPoint origem,int rot,int abertura,uvria_CPlayer_3 **achado,int exclui);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor,int a,int b,int minimo,int maximo);
static int uvria_min_ia_3(int a,int b){return a<b?a:b;}
static int uvria_nota_ia_3(int a,int b){return (int32_t)((uint32_t)a*b)/4096;}
static int uvria_mira_drible_3(uvria_TPoint p)
{return uvria_XMATH_ArcTan(uvria_sub_ia_3(uvria_cBall.pos.y,p.y),uvria_sub_ia_3(p.x,uvria_cBall.pos.x));}
static int uvria_via_drible_3(int time,int rot,uvria_CPlayer_3 **outro)
{return uvria_min_ia_3(uvria_GU_GetFutureNearestPlayerInRot(time,uvria_cBall.pos,rot,2048,outro,-1),0x78000);}
static int uvria_espaco_lateral_3(int adversario,int sentido,int rot,const uvria_TPoint *lateral)
{
    if(uvria_tGame.distancia_gol[adversario]<0xc0000 || uvria_abs_ia_3(uvria_cBall.pos.y)>0x168000)return 0;
    int via=uvria_via_drible_3(adversario,rot,0);
    int dist=uvria_XMATH_Distance(&uvria_cBall.pos,lateral);
    return uvria_XMATH_InterpolateClamp((int32_t)((uint32_t)uvria_cBall.pos.y*sentido),0x1b8000,0x128000,0,uvria_min_ia_3(via,dist));
}
/* _Z42AIPLAYER_EvaluateOffensiveDribbleGoalwardsP7CPlayerP11TController @002ad548
*/
int uvria_AIPLAYER_EvaluateOffensiveDribbleGoalwards(uvria_CPlayer_3 *j,uvria_ControleIA_3 *controle)
{
    (void)controle;int time=j->time,adv=1-time,sentido=1-2*time;uvria_TPoint gol=uvria_G_vGoalPos[adv];
    int rot=uvria_mira_drible_3(gol),a=uvria_mira_drible_3((uvria_TPoint){-0x20000,gol.y}),b=uvria_mira_drible_3((uvria_TPoint){0x20000,gol.y});
    uvria_TPoint lateral={uvria_cBall.pos.x<0?-0x108000:0x108000,sentido*0x1b8000};
    int fora=uvria_mira_drible_3(lateral);uvria_CPlayer_3 *je,*jd;
    int e=uvria_via_drible_3(adv,a,&je),d=uvria_via_drible_3(adv,b,&jd);
    if(e!=d){rot=e>d?a:b;if(d>e)e=d;}
    int alternativo=uvria_espaco_lateral_3(adv,sentido,fora,&lateral);
    if(je!=uvria_tGame.goleiros[adv] && jd!=uvria_tGame.goleiros[adv] && e<alternativo){rot=fora;e=alternativo;}
    uvria_PlanoIA_3 *plano=&uvria_tGame.planos[time];plano->rot_drible=rot;
    plano->aval_drible=uvria_XMATH_InterpolateClamp(e,0x20000,0x40000,0,4096);
    uvria_CPlayer_3 *marcador=uvria_tGame.adversarios[adv];int espera=uvria_XMATH_InterpolateClamp(marcador->espera_giro,20,45,0,4096);
    int tempo=uvria_XMATH_InterpolateClamp(marcador->tempo_bola>>10,32,64,0,4096);
    plano->aval_drible=uvria_min_ia_3(plano->aval_drible,uvria_min_ia_3(espera,tempo));
    int peso=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[adv]/1024,192,576,0,4096);
    peso=uvria_nota_ia_3(peso,plano->aval_drible);
    int campo=uvria_XMATH_InterpolateClamp((int32_t)((uint32_t)uvria_cBall.pos.y*sentido)/1024,1760,1440,0,4096);
    return uvria_nota_ia_3(campo,peso);
}

UVRIA_JOGO(_Z10PLY_ACT_OKP7CPlayer) extern bool uvria_PLY_ACT_OK(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z36CTRL_ControllersCanRequestCPUActionsi) extern bool uvria_CTRL_ControllersCanRequestCPUActions(int time);
UVRIA_JOGO(_Z32GC_GetPlayerControllerFromPlayerP7CPlayer) extern uvria_ControleIA_3 *uvria_GC_GetPlayerControllerFromPlayer(uvria_CPlayer_3 *j);
UVRIA_JOGO(_Z8GU_IsRotii) extern bool uvria_GU_IsRot(int direcao,int alvo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
static bool uvria_chute_pedido_3(uvria_CPlayer_3 *j,int time,const uvria_TPoint *gol)
{
    uvria_GrupoControleIA_3 *g=&uvria_tGame.grupos[time];
    if(!uvria_CTRL_ControllersCanRequestCPUActions(time))return false;
    for(int i=0;i<g->total;++i){
        uvria_ControleIA_3 *c=g->controles[i];if(!c->pede_chute)continue;
        uvria_CPlayer_3 *autor=c->jogador;uvria_ControleIA_3 *origem=uvria_GC_GetPlayerControllerFromPlayer(autor);
        if(origem && origem->pede_chute && (autor->tempo_bola>>18)<3){
            uvria_tGame.planos[time].aval_chute=8192;uvria_tGame.planos[time].abertura_chute=8192;
            int rot=uvria_CPlayer_GetRotPoint(j,*gol);g->controles[5]->rot_pedida=(int16_t)rot;return true;
        }
        break;
    }
    return false;
}
static int uvria_angulo_chute_3(uvria_CPlayer_3 *j,int time,const uvria_CPlayer_3 *goleiro)
{
    const uvria_TPoint p=j->ponto_tomada;int lado=time?-0x1f000:0x1f000,linha=time?-0x1b8000:0x1b8000;
    int g=uvria_XMATH_ArcTan(uvria_sub_ia_3(p.y,goleiro->posicao.y),uvria_sub_ia_3(goleiro->posicao.x,p.x));
    int a=uvria_XMATH_ArcTan(uvria_sub_ia_3(p.y,linha),uvria_sub_ia_3(lado,p.x));
    int b=uvria_XMATH_ArcTan(uvria_sub_ia_3(p.y,linha),uvria_sub_ia_3(-lado,p.x));
    int x=(int)(((uint32_t)g+8192-a)&16383)-8192,y=(int)(((uint32_t)b+8192-g)&16383)-8192;
    if(x>0 && y>0)return x>y?x:y;
    return uvria_abs_ia_3((int)(((uint32_t)b+8192-a)&16383)-8192);
}
/* _Z30AIPLAYER_EvaluateOffensiveShotP7CPlayer @002af284
*/
int uvria_AIPLAYER_EvaluateOffensiveShot(uvria_CPlayer_3 *j)
{
    int time=j->time,adv=1-time,sentido=1-2*time;const uvria_TPoint *gol=&uvria_G_vGoalPos[adv];
    bool livre=(int32_t)((uint32_t)uvria_cBall.pos.y*sentido)>0xa0000 && uvria_abs_ia_3(uvria_tGame.goleiros[adv]->posicao.y)<0x158000;
    int rot=uvria_mira_drible_3(*gol);if(!uvria_PLY_ACT_OK(j) && j->estado!=2 && j->estado!=5)return 0;
    if(uvria_chute_pedido_3(j,time,gol))return 8192;
    int minimo=960,maximo=320;
    if(uvria_tGame.risco[time]!=4096){
        if(uvria_tGame.espaco[adv][0]<65536)maximo=480;else {minimo=1280;maximo=640;}
    }
    int dist=uvria_XMATH_Distance(&j->ponto_tomada,gol);
    uvria_PlanoIA_3 *p=&uvria_tGame.planos[time];
    p->aval_chute=uvria_XMATH_InterpolateClamp(dist/1024,minimo,maximo,0,4096);
    if(!p->aval_chute){if((uvria_tGame.goleiros[adv]->dist_bola>>14)==0)p->aval_chute=4096;}
    else if(uvria_abs_ia_3(j->ponto_tomada.x)>0xb0000)p->aval_chute=0;
    if(uvria_tGame.distancia_gol[adv]>0x20000 && !uvria_GU_IsRot(rot,time?0:8192))p->aval_chute/=2;
    if(livre)return 4096;
    int amplitude=uvria_angulo_chute_3(j,time,uvria_tGame.goleiros[adv]);
    p->abertura_chute=uvria_XMATH_InterpolateClamp(amplitude,227,682,0,4096);
    int nota=uvria_nota_ia_3(p->aval_chute,p->abertura_chute);
    if(p->abertura_chute>1024 && uvria_tGame.distancia_gol[adv]<0xf0000){int teto=uvria_XSYS_Random(1024);nota=(uint32_t)nota+uvria_XSYS_Random(teto);}
    return nota;
}

UVRIA_JOGO(_ZN7CPlayer18GetAverageRunSpeedEv) extern int uvria_CPlayer_GetAverageRunSpeed(uvria_CPlayer_3 *j);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer_3 *j,uvria_TPoint alvo);
static int uvria_fator_pressao_3(int tempo,int peso,int baixo,int alto)
{return uvria_XMATH_InterpolateClamp((int32_t)((uint32_t)tempo*peso)/1024,baixo,alto,0,4096);}
static int uvria_frac_pressao_3(int num,int impar)
{return num==INT32_MIN && impar==-1?INT32_MIN:num/impar;}
static bool uvria_fecha_linha_3(int time,uvria_CPlayer_3 *j,uvria_TPoint *alvo)
{
    uvria_PlanoIA_3 *plano=&uvria_tGame.planos[time];int peso=plano->peso_pressao;
    int f=uvria_XMATH_InterpolateClamp(uvria_tGame.distancia_gol[time]/1024,192,960,0,4096);
    int defesa=uvria_fator_pressao_3(uvria_tGame.defesa[time],peso,2400,1200);
    int ataque=uvria_fator_pressao_3(uvria_tGame.ataque[1-time],peso,480,240);
    int posse=uvria_fator_pressao_3(uvria_tGame.duracao_posse,peso,480,240);
    f=uvria_min_ia_3(uvria_min_ia_3(f,defesa),uvria_min_ia_3(ataque,posse));
    int recuo=(int32_t)((uint32_t)(f/1024)*plano->recuo_pressao)/4;
    *alvo=uvria_G_vGoalPos[time];int transicao=uvria_tGame.transicao;
    int d=uvria_XMATH_Distance(&j->ponto_tomada,&uvria_cBall.futura);
    int passo=uvria_XMATH_InterpolateClamp(transicao,30,90,(int32_t)(3u*d)/4,0);
    int alcance=uvria_XMATH_Distance(alvo,&uvria_cBall.futura);
    int fracao=uvria_frac_pressao_3((uint32_t)(recuo+(uint32_t)passo)*1024,alcance|1);
    if(fracao>256)fracao=256;if(fracao<32)fracao=32;
    alvo->x=(uint32_t)uvria_cBall.futura.x+(int32_t)((uint32_t)uvria_sub_ia_3(alvo->x,uvria_cBall.pos.x)*fracao)/1024;
    alvo->y=(uint32_t)uvria_cBall.futura.y+(int32_t)((uint32_t)uvria_sub_ia_3(alvo->y,uvria_cBall.pos.y)*fracao)/1024;
    return f<512;
}
static void uvria_antecipa_pressao_3(uvria_CPlayer_3 *j,uvria_CPlayer_3 *adv,int time,uvria_TPoint *alvo)
{
    *alvo=j->ponto_tomada;if(j->espera_giro<adv->espera_giro)return;
    int rot=uvria_XMATH_ArcTan(uvria_sub_ia_3(alvo->y,uvria_G_vGoalPos[time].y),uvria_sub_ia_3(uvria_G_vGoalPos[time].x,alvo->x));
    float ang=(float)(int32_t)(2u*rot)*3.14159274f*0.00006103515625f;
    int sn=(int)((double)sinf(ang)*16384.0)/16,cs=(int)((double)cosf(ang)*16384.0)/16;
    unsigned tempo=(uint32_t)j->espera_giro-adv->espera_giro;int vel=uvria_CPlayer_GetAverageRunSpeed(j);
    alvo->x=(uint32_t)alvo->x+(int32_t)(tempo*sn*vel)/1024;
    alvo->y=(uint32_t)alvo->y+(int32_t)(tempo*(0u-cs)*vel)/1024;
}
/* _Z26AIPLAYER_DefensivePressureP11TController @002abed8
*/
int uvria_AIPLAYER_DefensivePressure(uvria_ControleIA_3 *c)
{
    uvria_CPlayer_3 *j=c->jogador;int time=j->time,outro=1-time;
    uvria_CPlayer_3 *adv=uvria_tGame.elenco[outro][uvria_tGame.marca[outro]];uvria_TPoint alvo=j->destino;bool pique=false;
    if(adv->espera_giro<31)pique=uvria_fecha_linha_3(time,j,&alvo);else uvria_antecipa_pressao_3(j,adv,time,&alvo);
    int dx=uvria_sub_ia_3(alvo.x,j->posicao.x)/256,dy=uvria_sub_ia_3(alvo.y,j->posicao.y)/256;
    int q=(int32_t)((uint32_t)dx*dx+(uint32_t)dy*dy);int d=(uint32_t)(int)sqrt((double)(float)q)*256;
    int base=(int32_t)((uint32_t)uvria_sub_ia_3(uvria_cBall.pos.y,uvria_tGame.linha_pressao[time])*(1-2*time))/1024;
    int limiar=uvria_XMATH_InterpolateClamp(base,64,1280,0x20000,0xf0000);
    c->pique=pique || d>limiar;int rot=-1;
    /* d é a raiz inteira multiplicada por 256; mudar o limite para 16385 não altera a decisão. */
    if(d>16384){uvria_CPlayer_SetMoveDest_ponto(j,alvo);rot=(int16_t)uvria_CPlayer_GetRotPoint(j,j->destino);}
    c->rot=rot;uvria_tGame.planos[time].destino_pressao=alvo;return 1;
}
