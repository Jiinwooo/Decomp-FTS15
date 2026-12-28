/* Cores e visibilidade do placar de pênaltis. */
#include "uvria_CHudCores_2.h"
UVRIA_JOGO(tGame) extern uvria_TGameCores_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchSetupCores_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
typedef struct { uvria_CHudComponent peca; uint32_t cores[2]; } uvria_CHudCompPenaltyScore_2;

/* _ZN20CHudCompPenaltyScore10SetColoursEv @00281860
*/
void uvria_CHudCompPenaltyScore_SetColours(uvria_CHudCompPenaltyScore_2 *este)
{
    for(int32_t lado=0;lado<2;++lado)
        este->cores[lado]=uvria_tGame.times[uvria_tGame.lados_invertidos^lado].uniformes[uvria_CMatchSetup_ms_tInfo.uniformes[lado]!=0].cor;
}

/* _ZN20CHudCompPenaltyScore7ProcessEi @00281130
*/
void uvria_CHudCompPenaltyScore_Process(uvria_CHudComponent *este,int32_t jogador)
{
    (void)jogador;
    bool visivel=!uvria_CGameLoop_IsPaused() && !uvria_NIS_Active(true) && uvria_NIS_QueueCount()<1 &&
        uvria_tGame.penaltis && uvria_tGame.fase_penaltis!=10000 && (!uvria_tGame.transicao || !uvria_tGame.bloqueio);
    este->vt->SetState(este,visivel?2:0,-1);
}
