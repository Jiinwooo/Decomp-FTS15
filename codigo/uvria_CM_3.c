/* Restaura o instantâneo já lido da partida. */
#include "uvria_CM_3.h"
UVRIA_JOGO(tGame) extern uvria_JogoSalvo_3 uvria_tGame;
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_EstadoPartida_3 uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(cBall) extern uvria_BolaSalva_3 uvria_cBall;
UVRIA_JOGO(cBallProj) extern uvria_ProjecaoSalva_3 uvria_cBallProj;
UVRIA_JOGO(STAT_tData) extern uvria_EstatPartida_3 uvria_STAT_tData;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_EstatTimes_3 uvria_STAT_tTeamStats;
UVRIA_JOGO(STAT_tPlayerStats) extern uvria_EstatAtleta_3 uvria_STAT_tPlayerStats[2][32];
UVRIA_JOGO(_ZN5TGameaSERKS_) extern uvria_JogoSalvo_3 *uvria_TGame_atribui(uvria_JogoSalvo_3 *este,const uvria_JogoSalvo_3 *origem);
UVRIA_JOGO(_Z22STAT_RebuildScoreBoardv) extern void uvria_STAT_RebuildScoreBoard(void);
UVRIA_JOGO(_ZN11CMatchSetup23GetInGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetInGameTeamManagement(int lado);
UVRIA_JOGO(_ZN5CTeam10SetTeamManEP15CTeamManagement) extern void uvria_CTeam_SetTeamMan(uvria_CTeam *este,uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_Z8NIS_Initv) extern void uvria_NIS_Init(void);
static void uvria_restaura_bola_estatisticas_3(void)
{
    uvria_cBall=uvria_CM_tSaveMatchStatus.bola;uvria_cBallProj=uvria_CM_tSaveMatchStatus.projecao;
    uvria_STAT_tData=uvria_CM_tSaveMatchStatus.estat;uvria_STAT_tTeamStats=uvria_CM_tSaveMatchStatus.times;
    memcpy(uvria_STAT_tPlayerStats,uvria_CM_tSaveMatchStatus.jogadores,sizeof(uvria_STAT_tPlayerStats));
}
/* As comparações de autoatribuição entre cBall/cBallProj e os subobjetos do instantâneo são sempre falsas: são globais independentes. O trecho 0x31a33c–0x31a3a4 (27 instruções) exigiria que o endereço de cBall fosse igual ao de CM_tSaveMatchStatus.bola. */
/* _Z31CM_ApplySavedMatchStateCallbackv @0031a2ec
*/
void uvria_CM_ApplySavedMatchStateCallback(void)
{
    uvria_TGame_atribui(&uvria_tGame,&uvria_CM_tSaveMatchStatus.jogo);
    uvria_restaura_bola_estatisticas_3();uvria_STAT_RebuildScoreBoard();
    int lado=uvria_CM_tSaveMatchStatus.jogo.lado&1;
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[lado],uvria_CMatchSetup_GetInGameTeamManagement(0));
    uvria_CTeam_SetTeamMan(&uvria_tGame.times[lado^1],uvria_CMatchSetup_GetInGameTeamManagement(1));
    uvria_NIS_Init();
}
