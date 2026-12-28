/* Dificuldade da IA de partida. */
#include "uvria_GDIFF_3.h"
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int x,int a,int b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int x,int a,int b,int minimo,int maximo);
static int uvria_nivel_interpolado_gdiff_3(int v,int min,int max){return uvria_XMATH_InterpolateClamp(v,0,400,min,max);}
/* _Z19GDIFF_SetDifficultyP16TCPUAIDifficultyi @002b3104
*/
void uvria_GDIFF_SetDifficulty(uvria_DificuldadeGDIFF_3 *este,int pontos){
    int n=uvria_XMATH_Clamp(pontos,0,400);este->nivel=n/100;este->fracao=n%100;este->pontos=n;
    este->espera=uvria_nivel_interpolado_gdiff_3(n,480,0);este->passo=uvria_nivel_interpolado_gdiff_3(n,3840,256);
    este->alcance=uvria_nivel_interpolado_gdiff_3(n,98304,49152);este->ritmo=uvria_nivel_interpolado_gdiff_3(n,10,30);
    for(int i=0;i<3;i++)este->variacao[i]=uvria_nivel_interpolado_gdiff_3(n,20,0);
    este->sorteio_curto=uvria_nivel_interpolado_gdiff_3(n,61440,1024);este->sorteio_longo=uvria_nivel_interpolado_gdiff_3(n,37888,1024);
    este->ruido=uvria_nivel_interpolado_gdiff_3(n,192,10);este->distancia=uvria_nivel_interpolado_gdiff_3(n,196608,65536);
    este->antecedencia=uvria_nivel_interpolado_gdiff_3(n,90,20);este->toque=uvria_nivel_interpolado_gdiff_3(n,60,15);
    este->fator=uvria_nivel_interpolado_gdiff_3(n,896,4096);este->erro=uvria_nivel_interpolado_gdiff_3(n,100,5);
    este->arranque=uvria_nivel_interpolado_gdiff_3(n,75,0);este->forca=uvria_nivel_interpolado_gdiff_3(n,3072,4096);
    este->janela=uvria_nivel_interpolado_gdiff_3(n,50,4);este->ajuste=uvria_nivel_interpolado_gdiff_3(n,30,0);este->desarme=uvria_nivel_interpolado_gdiff_3(n,20,0);
}

UVRIA_JOGO(tGame) extern uvria_PartidaGDIFF_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaGDIFF_3 uvria_cBall;
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
static int uvria_abs_dif_3(int n){return n<0?(int)(0u-(unsigned)n):n;}
static void uvria_unica_jogada_dif_3(uvria_PesosGDIFF_3 *e,int qual){
    for(int i=0;i<17;i++)e->pesos[i]=0;e->pesos[qual]=4096;
}
static int uvria_limite_decisao_dif_3(uvria_PesosGDIFF_3 *e,int lado){
    int limite=uvria_tGame.portador[lado]==-1?e->sem_posse:e->com_posse;
    int x=uvria_cBall.posicao.x+60u*uvria_cBall.velocidade.x;
    if(uvria_abs_dif_3(x)>0x128000)return limite/4;
    int y=uvria_cBall.posicao.y+60u*uvria_cBall.velocidade.y;
    if(uvria_abs_dif_3(y)>0x1b8000||uvria_tGame.espaco[1-lado]<0x80000)return limite/4;return limite;
}
/* _Z28GDIFF_AdjustOpenPlayDecisionP11TController @002b3424
*/
void uvria_GDIFF_AdjustOpenPlayDecision(uvria_ControlePartida_3 *este){
    int lado=este->lado;uvria_PesosGDIFF_3 *e=&uvria_tGame.equipe[lado];uvria_CPlayer_3 *j=este->jogador;
    if((uvria_tGame.transicao==15||uvria_tGame.transicao==6)&&uvria_tGame.tempo<60){
        if(uvria_tGame.tempo<30)uvria_unica_jogada_dif_3(e,9);
        else if(uvria_cBall.rapidez_plana<=2669)e->pesos[2]=4096;return;
    }
    const volatile int *p=e->pesos;for(int i=0;i<17;i++)if(p[i]>=8192)return;
    if(uvria_tGame.espaco[lado]<196608)return;
    int limite=uvria_limite_decisao_dif_3(e,lado);
    for(int i=0;i<17;i++)if(e->pesos[i]){int ruido=uvria_XSYS_Random(e->ruido);e->pesos[i]=(int)((unsigned)e->pesos[i]*(ruido+1024u))/1024;}
    if(!uvria_tGame.posse||(j->numero&&este->ultimo_numero==este->numero&&uvria_XSYS_Random(limite)>1024)){
        uvria_unica_jogada_dif_3(e,0);return;
    }
    if(uvria_tGame.lado==1-lado&&uvria_tGame.tempo_lance<=e->reacao/16){
        for(int i=0;i<17;i++)e->pesos[i]=0;
        int op=este->ultimo_numero==este->numero||este->jogador->estado?0:8;e->pesos[op]=4096;return;
    }
    if(uvria_tGame.tempo_lance<e->limite_passes)e->pesos[1]=e->pesos[2]=e->pesos[3]=0;
    if(uvria_tGame.tempo_lance<e->limite_chute)e->pesos[5]=0;
    if(uvria_XSYS_Random(100)<e->chance)e->pesos[14]=0;
}
