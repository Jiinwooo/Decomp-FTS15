/* Estatísticas dos jogadores e da partida. */
#include "uvria_CPlayer.h"
#include "uvria_CTeam.h"

typedef struct {
    uint32_t quadro;
    uint8_t desconhecido_4[0x10 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *escalacao[2][11];
    uint8_t desconhecido_6c[0x2840-0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x8a00-0x4a30 + UVRIA_PONTEIROS(52)];
    int32_t fase;
    uint8_t desconhecido_8a04[0x8aac-0x8a04];
    bool modo_especial;
} uvria_TGame_STAT_2;
UVRIA_LAYOUT32(uvria_TGame_STAT_2,times,0x2840);
UVRIA_LAYOUT32(uvria_TGame_STAT_2,fase,0x8a00);

typedef struct { int32_t minuto,tipo; } uvria_TGoalTime_STAT_2;
typedef struct {
    uint32_t id;
    int32_t estatisticas[43];
    int32_t total_gols;
    uvria_TGoalTime_STAT_2 gols[64];
} uvria_EstatJogador_STAT_2;
UVRIA_LAYOUT32(uvria_EstatJogador_STAT_2,total_gols,0xb0);
UVRIA_TAMANHO32(uvria_EstatJogador_STAT_2,0x2b4);

typedef struct {
    int32_t total;
    uint8_t desconhecido_4[0x208-4];
} uvria_Placar_STAT_2;
UVRIA_TAMANHO32(uvria_Placar_STAT_2,0x208);
typedef struct {
    int32_t desconhecido_0[2],chutes,chutes_no_gol;
    uint8_t desconhecido_10[0x64-0x10];
} uvria_RegTime_STAT_2;
UVRIA_TAMANHO32(uvria_RegTime_STAT_2,0x64);
typedef struct {
    uvria_TPoint3D posicao,passo,spin;
    int32_t velocidade;
} uvria_Bola_STAT_2;
UVRIA_TAMANHO32(uvria_Bola_STAT_2,40);
typedef struct {
    uvria_RegTime_STAT_2 time[2];
    int32_t desconhecido_c8[3];
    uint32_t quadro_chute;
    int32_t flag_chute,jogador_chute,time_chute,desconhecido_e4;
    uvria_Bola_STAT_2 bola_chute;
} uvria_TeamStats_STAT_2;
UVRIA_LAYOUT32(uvria_TeamStats_STAT_2,bola_chute,0xe8);
typedef struct {
    uint8_t desconhecido_0[0x10];
    uint8_t time,desconhecido_11,jogador,desconhecido_13;
    uint32_t quadro;
} uvria_Data_STAT_2;
UVRIA_TAMANHO32(uvria_Data_STAT_2,0x18);

UVRIA_JOGO(tGame) extern uvria_TGame_STAT_2 uvria_tGame;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_EstatJogador_STAT_2 uvria_STAT_tPlayerStats[2][32];
UVRIA_JOGO(STAT_tScoreBoard) extern uvria_Placar_STAT_2 uvria_STAT_tScoreBoard[2][32];
UVRIA_JOGO(STAT_tTeamStats) extern uvria_TeamStats_STAT_2 uvria_STAT_tTeamStats;
UVRIA_JOGO(STAT_tData) extern uvria_Data_STAT_2 uvria_STAT_tData;
UVRIA_JOGO(cBall) extern uvria_Bola_STAT_2 uvria_cBall;

static uvria_EstatJogador_STAT_2 *acha_stat(int time,uint16_t id)
{
    for (int i=0;i<uvria_tGame.times[time].total_jogadores;++i) {
        uvria_EstatJogador_STAT_2 *p=&uvria_STAT_tPlayerStats[time][i];
        if (p->id==id) return p;
    }
    return NULL;
}

/* _Z18STAT_PlayerGetStatiP11TPlayerInfo15EPlayerGameStat @00293eec
*/
int uvria_STAT_PlayerGetStat(int time,uvria_TPlayerInfo *jogador,int tipo)
{
    if (!uvria_tGame.times[time].total_jogadores) return 0;
    uvria_EstatJogador_STAT_2 *p=acha_stat(time,jogador->id);
    return p?p->estatisticas[tipo]:0;
}

/* _Z9STAT_Initv @002905a0
*/
void uvria_STAT_Init(void)
{
    for (size_t t=0;t<sizeof uvria_tGame.times/sizeof *uvria_tGame.times;++t)
        for (int i=0;i<uvria_tGame.times[t].total_jogadores;++i) {
            uvria_STAT_tPlayerStats[t][i].id=uvria_tGame.times[t].jogadores[i].id;
            uvria_STAT_tScoreBoard[t][i].total=-1;
        }
    uvria_STAT_tTeamStats.desconhecido_c8[0]=uvria_STAT_tTeamStats.desconhecido_c8[1]=uvria_STAT_tTeamStats.desconhecido_c8[2]=0;
}

/* _Z17STAT_GetGoalTimesiP11TPlayerInfoRiP9TGoalTime @00293a5c
*/
void uvria_STAT_GetGoalTimes(int time,uvria_TPlayerInfo *jogador,int *quantidade,uvria_TGoalTime_STAT_2 *gols)
{
    int n=0;
    if (uvria_tGame.times[time].total_jogadores) {
        uvria_EstatJogador_STAT_2 *p=acha_stat(time,jogador->id);
        if (p) {
            n=p->total_gols;
            for (int i=0;i<n;++i) gols[i]=p->gols[i];
        }
    }
    *quantidade=n;
}

static void cobre_pares(uvria_EstatJogador_STAT_2 *p)
{
    const int a[]={7,2,4,0};
    for (int i=0;i<4;++i)
        if (p->estatisticas[a[i]]<p->estatisticas[a[i]+1]) p->estatisticas[a[i]]=p->estatisticas[a[i]+1];
}

/* _Z13STAT_Validatev @00291784
*/
void uvria_STAT_Validate(void)
{
    for (size_t t=0;t<sizeof uvria_tGame.times/sizeof *uvria_tGame.times;++t) {
        uvria_RegTime_STAT_2 *time=&uvria_STAT_tTeamStats.time[t];
        if (time->chutes<time->chutes_no_gol) time->chutes=time->chutes_no_gol;
        for (int i=0;i<uvria_tGame.times[t].total_jogadores;++i) cobre_pares(&uvria_STAT_tPlayerStats[t][i]);
    }
}

static int32_t incrementa(int32_t x) { return (int32_t)((uint32_t)x+1); }

/* _Z14STAT_ShotStartii @00291960
*/
void uvria_STAT_ShotStart(int time,int jogador)
{
    if (uvria_tGame.modo_especial) return;
    uvria_TPlayerInfo *j=&uvria_tGame.times[time].jogadores[jogador];
    uvria_STAT_tData.time=(uint8_t)time;
    uvria_STAT_tData.quadro=uvria_tGame.quadro;
    uvria_STAT_tData.jogador=(uint8_t)jogador;
    uvria_RegTime_STAT_2 *t=&uvria_STAT_tTeamStats.time[time];
    t->chutes=incrementa(t->chutes);
    if (j && uvria_tGame.times[time].total_jogadores) {
        uvria_EstatJogador_STAT_2 *p=acha_stat(time,j->id);
        if (p) {
            p->estatisticas[7]=incrementa(p->estatisticas[7]);
            cobre_pares(p);
        }
    }
    uvria_STAT_tTeamStats.quadro_chute=uvria_tGame.quadro;
    uvria_STAT_tTeamStats.flag_chute=0;
    uvria_STAT_tTeamStats.jogador_chute=jogador;
    uvria_STAT_tTeamStats.time_chute=time;
    uvria_STAT_tTeamStats.bola_chute=uvria_cBall;
}

UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);

/* _Z21STAT_ProcessPlayerPosv @00290c4c
*/
void uvria_STAT_ProcessPlayerPos(void)
{
    if ((uvria_tGame.quadro&15) || uvria_NIS_Active(false) || uvria_tGame.fase!=1) return;
    for (size_t t=0;t<sizeof uvria_tGame.times/sizeof *uvria_tGame.times;++t)
        for (int i=0;i<11;++i) {
            if (!uvria_tGame.times[t].total_jogadores) continue;
            uvria_CPlayer *j=uvria_tGame.escalacao[t][i];
            int x=j->posicao.x,y=j->posicao.y;
            uvria_EstatJogador_STAT_2 *p=acha_stat(t,uvria_tGame.times[t].jogadores[i].id);
            if (p) {
                int zona=((int32_t)((uint32_t)x+0x128000u))/0x94000+((int32_t)((uint32_t)y+0x1b8000u))/0xb0000;
                p->estatisticas[23+zona]=incrementa(p->estatisticas[23+zona]);
            }
        }
}

UVRIA_JOGO(_Z27STAT_PlayerGetRatingOverallii) extern int uvria_STAT_PlayerGetRatingOverall(int time,int jogador);

/* _Z18STAT_ManOfTheMatchRiS_ @0029231c
*/
void uvria_STAT_ManOfTheMatch(int *time,int *jogador)
{
    uvria_STAT_Validate();
    int melhor=0;
    for (size_t t=0;t<sizeof uvria_tGame.times/sizeof *uvria_tGame.times;++t)
        for (int i=0;i<uvria_tGame.times[t].total_jogadores;++i) {
            int nota=uvria_STAT_PlayerGetRatingOverall(t,i);
            if (nota>melhor) {
                melhor=nota;*time=t;*jogador=i;
            }
        }
}
