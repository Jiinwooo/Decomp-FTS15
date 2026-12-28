/* Cores das mensagens na partida. */
#include "uvria_CHudCores_2.h"
UVRIA_JOGO(tGame) extern uvria_TGameCores_2 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_MatchSetupCores_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time,int32_t uniforme);

typedef struct {
    uvria_CHudComponent peca;
    uint32_t cores[2],texto[2];
} uvria_CHudCompTopMessage_2;
/* _ZN18CHudCompTopMessage10SetColoursEv @00289558
*/
void uvria_CHudCompTopMessage_SetColours(uvria_CHudCompTopMessage_2 *este)
{
    for(int32_t lado=0;lado<2;++lado) {
        int32_t time=uvria_tGame.lados_invertidos^lado;
        int32_t uniforme=uvria_CMatchSetup_ms_tInfo.uniformes[lado]!=0;
        este->cores[lado]=uvria_tGame.times[time].uniformes[uniforme].cor;
        este->texto[lado]=uvria_CHudComponent_GetBestTextTeamColourBW(time,uniforme);
    }
}
