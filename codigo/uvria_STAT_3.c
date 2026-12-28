/* Registro das disputas e conclusão de ações para as estatísticas da partida. */
#include "uvria_CTRL_3.h"
typedef struct {
    uint32_t id;int duelos,tomadas,passes,passes_certos,chutes,no_alvo,extra,tentativas,completas;
    int d28,gols,gols_chute,gols_cabeca,gols_falta,gols_proprios,assistencias,pontos42,d48,amarelos,vermelhos,faltas,d58,tempo_jogado;uint8_t resto[0x2b4-0x60];
} uvria_EstatAtleta_3;
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez;} uvria_InstantaneoSTAT_3;
typedef struct {int inicio,fim,d08,equipe,minuto;uvria_InstantaneoSTAT_3 partida,final;uint8_t replay,d65[3];} uvria_ChuteSTAT_3;
typedef struct {int dados[2][25];uint8_t dC8[12];uvria_ChuteSTAT_3 atual,chutes[2][5];int total_chutes[2];} uvria_EstatTime_3;
UVRIA_TAMANHO_FIXO(uvria_ChuteSTAT_3,0x68);
UVRIA_TAMANHO_FIXO(uvria_EstatTime_3,0x554);
typedef struct {
    int8_t lado_passe;uint8_t longo;int8_t camisa_passe;uint8_t d3;int quadro_passe;int8_t lado;uint8_t tipo;int8_t camisa;uint8_t d0b;int quadro;
    int8_t posse_lado;uint8_t d11;int8_t camisa_chute;uint8_t d13;int quadro_posse;
} uvria_EstadoSTAT_3;
typedef struct {
    int quadro;uint8_t d4[0x10 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11],*goleiros[2];uint8_t d74[0x2840-0x74 + UVRIA_PONTEIROS(8)];uvria_CTeam times[2];
    uint8_t d4a30[0x89fe - 0x4a30 + UVRIA_PONTEIROS(52)], imediato, d89ff;int fase,etapa;uint8_t d8a08[0x34];int numero,lado;uint8_t d8a44[0x24];int lado_toque;uint8_t d8a6c[0x1f],replay_chute,d8a8c[0x20],especial,d8aad[7],placar[2];uint8_t d8ab6[0x91dc-0x8ab6 + UVRIA_PONTEIROS(12)];int relogio;
} uvria_PartidaSTAT_3;
UVRIA_TAMANHO32(uvria_EstatAtleta_3,0x2b4);
UVRIA_LAYOUT32(uvria_PartidaSTAT_3,lado,0x8a40);
UVRIA_JOGO(tGame) extern uvria_PartidaSTAT_3 uvria_tGame;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_EstatAtleta_3 uvria_STAT_tPlayerStats[2][32];
UVRIA_JOGO(STAT_tTeamStats) extern uvria_EstatTime_3 uvria_STAT_tTeamStats;
UVRIA_JOGO(STAT_tData) extern uvria_EstadoSTAT_3 uvria_STAT_tData;
static void uvria_verifica_estat_3(uvria_EstatAtleta_3 *j){
    if(j->tentativas<j->completas)j->tentativas=j->completas;
    if(j->passes<j->passes_certos)j->passes=j->passes_certos;
    if(j->chutes<j->no_alvo)j->chutes=j->no_alvo;
    if(j->duelos<j->tomadas)j->duelos=j->tomadas;
}
static uvria_EstatAtleta_3 *uvria_acha_ficha_stat_3(int t,int n){
    const uvria_TPlayerInfo *f=&uvria_tGame.times[t].jogadores[n];
    if(f)for(int i=0;i<uvria_tGame.times[t].total_jogadores;i++)if(uvria_STAT_tPlayerStats[t][i].id==f->id)return &uvria_STAT_tPlayerStats[t][i];
    return NULL;
}
/* _Z16STAT_TackleStartiih @00291468
*/
void uvria_STAT_TackleStart(int t,int n,uint8_t tipo){
    uvria_STAT_tData.lado=t;uvria_STAT_tData.camisa=n;uvria_STAT_tData.quadro=uvria_tGame.quadro;uvria_STAT_tData.tipo=tipo;
    uvria_STAT_tTeamStats.dados[t][tipo?12:10]++;
    uvria_EstatAtleta_3 *j=uvria_acha_ficha_stat_3(t,n);
    if(j){if(tipo)j->chutes++;else j->passes++;uvria_verifica_estat_3(j);}
}

UVRIA_JOGO(_Z21STAT_ProcessPlayerPosv) extern void uvria_STAT_ProcessPlayerPos(void);
/* _Z12STAT_Processv @00290838
*/
void uvria_STAT_Process(void){
    int t=uvria_STAT_tData.lado;
    if(t>=0){
        int decorrido=(unsigned)uvria_tGame.quadro-uvria_STAT_tData.quadro;
        if((decorrido>=60&&uvria_tGame.lado==t)||uvria_tGame.jogadores[t][uvria_STAT_tData.camisa]->cabeca_presa){
            int tipo=uvria_STAT_tData.tipo;uvria_STAT_tTeamStats.dados[t][tipo?13:11]++;
            uvria_EstatAtleta_3 *j=uvria_acha_ficha_stat_3(t,uvria_STAT_tData.camisa);
            if(j){if(tipo)j->no_alvo++;else j->passes_certos++;uvria_verifica_estat_3(j);}
            uvria_STAT_tData.lado=-1;
        }
        if(decorrido>=60)uvria_STAT_tData.lado=-1;
    }
    if(uvria_STAT_tData.posse_lado>=0&&(int)((unsigned)uvria_tGame.quadro-uvria_STAT_tData.quadro_posse)>240)uvria_STAT_tData.posse_lado=-1;
    uvria_STAT_ProcessPlayerPos();
}

/* _Z17STAT_PassCheckEndv @00290f60
 * O ARM (sbfx r3,r2,#0x10,#8) compara a camisa do jogador, no terceiro byte, e não o tipo de passe sugerido pelo C descompilado.
*/
void uvria_STAT_PassCheckEnd(void){
    int t=uvria_STAT_tData.lado_passe;
    if(t<0)return;int fase=uvria_tGame.fase,lado=uvria_tGame.lado;
    int tipo=uvria_STAT_tData.longo;
    if(t!=lado||fase!=1||uvria_STAT_tData.camisa_passe!=uvria_tGame.numero){
        uvria_STAT_tTeamStats.dados[t][4]++;
        uvria_EstatAtleta_3 *j=uvria_acha_ficha_stat_3(t,uvria_STAT_tData.camisa_passe);
        if(j){j->duelos++;uvria_verifica_estat_3(j);}
        uvria_STAT_tTeamStats.dados[t][tipo==1?8:6]++;
        if(fase==1&&t==lado){
            uvria_STAT_tTeamStats.dados[t][tipo==0?7:9]++;
            uvria_STAT_tTeamStats.dados[t][5]++;
            if(j){j->tomadas++;uvria_verifica_estat_3(j);}
        }
    }
    uvria_STAT_tData.lado_passe=-1;
}

int uvria_STAT_PlayerGetRating(int t,int n);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int uvria_XMATH_Clamp(int x,int a,int b);
static void uvria_classifica_time_stat_3(int t,int notas[18],int *soma,int *contagem){
    int total=uvria_tGame.times[t].total_jogadores;if(total>18)total=18;
    for(int i=0;i<total;i++){
        const uvria_EstatAtleta_3 *j=uvria_acha_ficha_stat_3(t,i);
        if(j&&j->tempo_jogado){int nota=uvria_STAT_PlayerGetRating(t,i);notas[i]=nota;*soma=(unsigned)*soma+nota;(*contagem)++;}
        else if(j)notas[i]=(unsigned)j->gols<<11;
    }
}
/* _Z27STAT_PlayerGetRatingOverallii @002923e0
 * A ampliação de notas[2][18] para [2][19] é equivalente: o limite é 18 na rotina auxiliar e no parâmetro n; esse último elemento nunca é lido/escrito.
*/
int uvria_STAT_PlayerGetRatingOverall(int t,int n){
    int notas[2][18]={{0}},soma=0,contagem=0;
    if(n>=18)return 0;
    for(int i=0;i<2;i++)uvria_classifica_time_stat_3(i,notas[i],&soma,&contagem);
    int media=contagem?soma/contagem:0;
    int d=uvria_tGame.placar[t]-uvria_tGame.placar[t^1];int bonus=(int)((float)(d+d/18)*0.5f*3.f);
    bonus=uvria_XMATH_Clamp(bonus,1,bonus);if(media<0)media=0;
    int nota=(int)((unsigned)notas[t][n]-media)/(media/8+25);
    return uvria_XMATH_Clamp((unsigned)nota+bonus+60,0,100);
}

/* _Z20STAT_PlayerGetRatingii @00292e7c
 * Cobertura parcial: o salto 0x293210 compara de novo r3 (o total do elenco). Para chegar aí ele já precisou ser diferente de zero, sem chamadas ou mudanças de r3 nesse caminho; a segunda saída para elenco vazio nunca é usada.
*/
int uvria_STAT_PlayerGetRating(int t,int n){
    int total=uvria_tGame.times[t].total_jogadores;if(!total)return 0;
    uvria_TPlayerInfo *const volatile *lista=&uvria_tGame.times[t].jogadores;uint16_t id=(*lista)[n].id;
    const uvria_EstatAtleta_3 *j=NULL;for(int i=0;i<total;i++)if(uvria_STAT_tPlayerStats[t][i].id==id){j=&uvria_STAT_tPlayerStats[t][i];break;}
    if(!j)return 0;
    unsigned nota=(unsigned)j->extra*256u+(unsigned)j->completas*512u+(unsigned)j->tomadas*192u-(unsigned)j->duelos*64u
        +(unsigned)(j->pontos42/2)+((unsigned)j->passes_certos+j->no_alvo)*256u+(unsigned)j->gols*2048u+(unsigned)j->assistencias*1536u
        -(unsigned)j->gols_proprios*2048u-(unsigned)j->faltas*128u-(unsigned)j->amarelos*512u-(unsigned)j->vermelhos*1024u;
    return (int)nota<0?0:(int)nota;
}

typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez;uint8_t d28[0xb8-0x28];int tempo_proj;uvria_TPoint3D proj;} uvria_BolaSTAT_3;
UVRIA_JOGO(cBall) extern uvria_BolaSTAT_3 uvria_cBall;
UVRIA_JOGO(_Z14STAT_ShotStartii) extern void uvria_STAT_ShotStart(int t,int n);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
static void uvria_confirma_chute_stat_3(void){
    int t=uvria_STAT_tData.posse_lado,n=uvria_STAT_tData.camisa_chute;
    uvria_STAT_tTeamStats.dados[t][3]++;
    uvria_EstatAtleta_3 *j=uvria_acha_ficha_stat_3(t,n);if(j){j->completas++;uvria_verifica_estat_3(j);}
}
static bool uvria_chute_certo_stat_3(int t,bool avalia){
    bool certo=uvria_tGame.fase==3||(uvria_tGame.fase==1&&uvria_tGame.etapa==2);
    if(uvria_cBall.tempo_proj<320&&avalia){
        const volatile int *px=&uvria_cBall.proj.x;int x=*px;if(x<0)x=(int)(0u-x);
        if(uvria_cBall.proj.z>=0x15555||x>=0x20000)return certo;
        int dist=uvria_XMATH_Distance((const uvria_TPoint *)&uvria_cBall.posicao,(const uvria_TPoint *)&uvria_cBall.proj);
        const uvria_CPlayer_3 *g=uvria_tGame.goleiros[1-t];
        int dx=(int)((unsigned)uvria_cBall.proj.x-g->posicao.x)/256,dy=(int)((unsigned)uvria_cBall.proj.y-g->posicao.y)/256;
        double raiz=__builtin_sqrt((double)(float)(int)((unsigned)dx*dx+(unsigned)dy*dy));
        return certo||dist<(int)((unsigned)(int)raiz*256+16384);
    }
    return certo;
}
static void uvria_registra_chute_stat_3(int t){
    uvria_EstatTime_3 *e=&uvria_STAT_tTeamStats;int n=e->total_chutes[t];if(n>=5){n=4;e->total_chutes[t]=4;}
    uvria_ChuteSTAT_3 *c=&e->chutes[t][n];*c=e->atual;
    c->inicio=(unsigned)uvria_tGame.quadro-c->inicio;c->minuto=(int)(2700u-uvria_tGame.relogio)/60;
    if(uvria_tGame.replay_chute)c->replay=1;
    c->final.posicao=uvria_cBall.posicao;c->final.velocidade=uvria_cBall.velocidade;c->final.giro=uvria_cBall.giro;c->final.rapidez=uvria_cBall.rapidez;
    e->atual.fim=uvria_tGame.quadro;
}
/* _Z12STAT_ShotEndb @00291b94
*/
void uvria_STAT_ShotEnd(bool avalia){
    uvria_EstatTime_3 *e=&uvria_STAT_tTeamStats;int t=e->atual.equipe;
    if(uvria_tGame.especial)return;
    if(!e->atual.inicio){
        if(uvria_tGame.fase==1&&uvria_tGame.etapa==2&&uvria_tGame.imediato&&(uvria_cBall.posicao.y<=0)==uvria_tGame.lado_toque){
            uvria_STAT_ShotStart(uvria_cBall.posicao.y<=0,uvria_tGame.numero);uvria_confirma_chute_stat_3();
        }
        return;
    }
    if(uvria_STAT_tData.posse_lado>=0){
        if(uvria_chute_certo_stat_3(t,avalia))uvria_confirma_chute_stat_3();
        uvria_STAT_tData.posse_lado=-1;
    }
    if(!e->atual.fim)uvria_registra_chute_stat_3(t);
    int n=e->total_chutes[t];
    if(avalia&&(e->chutes[t][n].fim||e->atual.fim==uvria_tGame.quadro))return;
    e->total_chutes[t]=n+1;e->atual.inicio=0;
}
