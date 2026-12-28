/* O que aconteceu na rodada atual da carreira. */
#include "uvria_CSeasonInfo.h"

UVRIA_JOGO(_ZN7CSeason23SetFoundFirstActiveTurnEb) extern void uvria_CSeason_SetFoundFirstActiveTurn(bool achou);

/* _ZN18CSeasonPerTurnInfo24SetCurUserMatchScoreInfoE21TSeasonMatchScoreInfo @00347094 */
void uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este, uvria_TSeasonMatchScoreInfo placar)
{
    este->placar = placar;
}

/* _ZN18CSeasonPerTurnInfo24GetCurUserMatchScoreInfoEv @003470c0 */
uvria_TSeasonMatchScoreInfo *uvria_CSeasonPerTurnInfo_GetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este)
{
    return &este->placar;
}

/* _ZN18CSeasonPerTurnInfo24SetCurUserMatchOtherInfoE21TSeasonMatchOtherInfo @003470c8 */
void uvria_CSeasonPerTurnInfo_SetCurUserMatchOtherInfo(uvria_CSeasonPerTurnInfo *este, uvria_TSeasonMatchOtherInfo outros)
{
    este->outros = outros;
}

/* _ZN18CSeasonPerTurnInfo24GetCurUserMatchOtherInfoEv @003470d4 */
uvria_TSeasonMatchOtherInfo *uvria_CSeasonPerTurnInfo_GetCurUserMatchOtherInfo(uvria_CSeasonPerTurnInfo *este)
{
    return &este->outros;
}

/* _ZN18CSeasonPerTurnInfo18GetSimmedLastMatchEv @003470dc */
bool uvria_CSeasonPerTurnInfo_GetSimmedLastMatch(const uvria_CSeasonPerTurnInfo *este)
{
    return este->simulou_ultima;
}

/* _ZN18CSeasonPerTurnInfo5ResetEv @003470e4 */
void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *este)
{
    memset(&este->placar, 0, sizeof este->placar);
    este->placar.time_casa = -2;
    este->placar.time_fora = -2;
    este->outros.desconhecido_0 = -1;
    este->outros.desconhecido_4 = 0;
    este->simulou_ultima = false;
    este->achou_proxima = false;
    este->desconhecido_110 = false;
    este->creditos_objetivos = 0;
    este->xp_objetivos = 0;
}

/* _ZN18CSeasonPerTurnInfo21ResetObjectiveAmountsEv @00347134 */
void uvria_CSeasonPerTurnInfo_ResetObjectiveAmounts(uvria_CSeasonPerTurnInfo *este)
{
    este->creditos_objetivos = 0;
    este->xp_objetivos = 0;
}

/* _ZN18CSeasonPerTurnInfo23GetNumCreditsObjectivesEv @00347140 */
int uvria_CSeasonPerTurnInfo_GetNumCreditsObjectives(const uvria_CSeasonPerTurnInfo *este)
{
    return este->creditos_objetivos;
}

/* _ZN18CSeasonPerTurnInfo15GetXPObjectivesEv @00347148 */
int uvria_CSeasonPerTurnInfo_GetXPObjectives(const uvria_CSeasonPerTurnInfo *este)
{
    return este->xp_objetivos;
}

/* _ZN18CSeasonPerTurnInfo16GetFoundNextTurnEv @00347150 */
bool uvria_CSeasonPerTurnInfo_GetFoundNextTurn(const uvria_CSeasonPerTurnInfo *este)
{
    return este->achou_proxima;
}

/* _ZN18CSeasonPerTurnInfo16SetFoundNextTurnEb @00347158 */
void uvria_CSeasonPerTurnInfo_SetFoundNextTurn(uvria_CSeasonPerTurnInfo *este, bool achou)
{
    este->achou_proxima = achou;
    uvria_CSeason_SetFoundFirstActiveTurn(true);
}

/* _ZN18CSeasonPerTurnInfo20IncCreditsObjectivesEi @00347174 */
void uvria_CSeasonPerTurnInfo_IncCreditsObjectives(uvria_CSeasonPerTurnInfo *este, int32_t creditos)
{
    este->creditos_objetivos += creditos;
}

/* _ZN18CSeasonPerTurnInfo15IncXPObjectivesEi @00347184 */
void uvria_CSeasonPerTurnInfo_IncXPObjectives(uvria_CSeasonPerTurnInfo *este, int32_t xp)
{
    este->xp_objetivos += xp;
}

/* _ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb @003471e8 */
void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este, bool simulou)
{
    este->simulou_ultima = simulou;
}
