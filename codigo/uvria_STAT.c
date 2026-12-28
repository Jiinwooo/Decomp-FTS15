/* Estatísticas locais da partida, placar e medições de passe. */
#include "uvria_CBall.h"
typedef struct { uint32_t id;int duelos,tomadas,passes,passes_certos,chutes,no_alvo,extra,tentativas,completas;int resto[0xad-10]; } uvria_Estatistica_j;
UVRIA_TAMANHO_FIXO(uvria_Estatistica_j,0x2b4);
typedef struct { int categorias[2][25],resto[3],chutes[0x480/4]; } uvria_Estatistica_e;
UVRIA_TAMANHO_FIXO(uvria_Estatistica_e,0x554);
typedef struct { uint32_t dados[0x208/4]; } uvria_Gol_placar;
typedef struct { uint8_t time,longo,camisa,outro;int quadro;uint8_t time_anterior,desc_9[3];int dados[3]; } uvria_Estado_stat;
typedef struct { uint8_t desc[0x108], total, resto[0x10f8 - 0x109 + UVRIA_PONTEIROS(3)]; } uvria_Equipe_stat;
typedef struct { int quadro;uint8_t anterior[0x2840 - 4 + UVRIA_PONTEIROS(35)];uvria_Equipe_stat equipes[2]; } uvria_TGame_stat;
typedef struct { uint16_t id; } uvria_Ficha_stat;
UVRIA_JOGO(tGame) extern uvria_TGame_stat uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_Estatistica_e uvria_STAT_tTeamStats;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_Estatistica_j uvria_STAT_tPlayerStats[2][32];
UVRIA_JOGO(STAT_tScoreBoard) extern uvria_Gol_placar uvria_STAT_tScoreBoard[2][32];
UVRIA_JOGO(STAT_tData) extern uvria_Estado_stat uvria_STAT_tData;
UVRIA_JOGO(STAT_tScores) extern uint32_t uvria_gols_stat[4];
UVRIA_JOGO(iGameStatText) extern const int uvria_iGameStatText[25];
/* _Z10STAT_Resetv @002906ac */
void uvria_STAT_Reset(void)
{
    memset(&uvria_STAT_tTeamStats,0,sizeof(uvria_STAT_tTeamStats));memset(uvria_STAT_tPlayerStats,0,sizeof(uvria_STAT_tPlayerStats));
    memset(uvria_STAT_tScoreBoard,0,sizeof(uvria_STAT_tScoreBoard));memset(uvria_gols_stat,0,sizeof(uvria_gols_stat));
    memset(&uvria_STAT_tData,0,sizeof(uvria_STAT_tData));uvria_STAT_tData.time=255;uvria_STAT_tData.time_anterior=255;
}
/* _Z14STAT_SwapTeamsv @0029076c */
void uvria_STAT_SwapTeams(void)
{
    for(int i=0;i<25;++i){int aux=uvria_STAT_tTeamStats.categorias[0][i];uvria_STAT_tTeamStats.categorias[0][i]=uvria_STAT_tTeamStats.categorias[1][i];uvria_STAT_tTeamStats.categorias[1][i]=aux;}
    for(int i=0;i<32;++i){uvria_Estatistica_j aux=uvria_STAT_tPlayerStats[0][i];uvria_STAT_tPlayerStats[0][i]=uvria_STAT_tPlayerStats[1][i];uvria_STAT_tPlayerStats[1][i]=aux;}
    uvria_STAT_tData.time=255;uvria_STAT_tData.time_anterior=255;
}
/* _Z25STAT_GetPlayerStatPointeriP11TPlayerInfo @00290ed4
*/
uvria_Estatistica_j * uvria_STAT_GetPlayerStatPointer(int time,const uvria_Ficha_stat *ficha)
{
    for(int i=0;i<uvria_tGame.equipes[time].total;++i) if(uvria_STAT_tPlayerStats[time][i].id==ficha->id)return &uvria_STAT_tPlayerStats[time][i];return NULL;
}
/* _Z14STAT_PassStartii @002913b8
*/
void uvria_STAT_PassStart(int time,int camisa)
{
    uvria_STAT_tData.time=time;uvria_STAT_tData.quadro=uvria_tGame.quadro;uvria_STAT_tData.camisa=camisa;
    uvria_TPoint3D v=uvria_cBall.velocidade;uint32_t soma=(uint32_t)v.x*v.x+(uint32_t)v.y*v.y+(uint32_t)v.z*v.z;
    double velocidade=sqrt((double)(float)(int32_t)soma);uvria_STAT_tData.longo=velocidade>=14686.0;
}
/* _Z19STAT_PlayerValidateP7TPStats @0029191c */
void uvria_STAT_PlayerValidate(uvria_Estatistica_j *j)
{
    if(j->tentativas<j->completas)j->tentativas=j->completas;
    if(j->passes<j->passes_certos)j->passes=j->passes_certos;if(j->chutes<j->no_alvo)j->chutes=j->no_alvo;
    if(j->duelos<j->tomadas)j->duelos=j->tomadas;
}
/* _Z18STAT_ShotStatResetv @00291b64 */
void uvria_STAT_ShotStatReset(void)
{
    memset(uvria_STAT_tTeamStats.chutes,0,sizeof(uvria_STAT_tTeamStats.chutes));
}
/* _Z23STAT_GetScoreBoardEntryii @00293ec0
*/
uvria_Gol_placar * uvria_STAT_GetScoreBoardEntry(int time,int posicao)
{
    return &uvria_STAT_tScoreBoard[time][posicao];
}
/* _Z16STAT_GetStatTexti @00293fac
*/
int uvria_STAT_GetStatText(int indice)
{
    return uvria_iGameStatText[indice];
}
