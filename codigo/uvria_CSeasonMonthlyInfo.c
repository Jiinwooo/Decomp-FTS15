/* O que o técnico fez no mês, contado para os objetivos da carreira. */
#include "uvria_CSeasonInfo.h"

UVRIA_JOGO(_ZN7CSeason22ResetMontlyCleanSheetsEv) extern void uvria_CSeason_ResetMontlyCleanSheets(void);
UVRIA_JOGO(_ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb) extern void uvria_CSeason_CheckMonthlyObjectivesComplete(bool fim_do_mes, bool avisar, bool salvar);

/* _ZN18CSeasonMonthlyInfoC2Ev @00343948 */
uvria_CSeasonMonthlyInfo *uvria_CSeasonMonthlyInfo_cria(uvria_CSeasonMonthlyInfo *este)
{
    return este;
}

/* _ZN18CSeasonMonthlyInfoD1Ev @0034394c */
uvria_CSeasonMonthlyInfo *uvria_CSeasonMonthlyInfo_destroi(uvria_CSeasonMonthlyInfo *este)
{
    memset(este, 0, sizeof *este);
    uvria_CSeason_ResetMontlyCleanSheets();
    return este;
}

/* _ZN18CSeasonMonthlyInfo11IncGoalsForEi @00343984 */
void uvria_CSeasonMonthlyInfo_IncGoalsFor(uvria_CSeasonMonthlyInfo *este, int32_t gols)
{
    este->gols_feitos += gols;
}

/* _ZN18CSeasonMonthlyInfo14IncYellowCardsEv @00343994 */
void uvria_CSeasonMonthlyInfo_IncYellowCards(uvria_CSeasonMonthlyInfo *este)
{
    este->amarelos++;
}

/* _ZN18CSeasonMonthlyInfo15IncGoalsAgainstEi @003439a4 */
void uvria_CSeasonMonthlyInfo_IncGoalsAgainst(uvria_CSeasonMonthlyInfo *este, int32_t gols)
{
    este->gols_sofridos += gols;
}

/* _ZN18CSeasonMonthlyInfo23IncTeamTrainingSessionsEv @003439b4 */
void uvria_CSeasonMonthlyInfo_IncTeamTrainingSessions(uvria_CSeasonMonthlyInfo *este)
{
    este->treinos_time++;
}

/* _ZN18CSeasonMonthlyInfo29IncIndividualTrainingSessionsEv @003439c4 */
void uvria_CSeasonMonthlyInfo_IncIndividualTrainingSessions(uvria_CSeasonMonthlyInfo *este)
{
    este->treinos_individuais++;
}

/* _ZN18CSeasonMonthlyInfo14IncNumSigningsEv @003439d4 */
void uvria_CSeasonMonthlyInfo_IncNumSignings(uvria_CSeasonMonthlyInfo *este)
{
    este->contratacoes++;
}

/* _ZN18CSeasonMonthlyInfo15IncCoachesHiredEv @003439e4 */
void uvria_CSeasonMonthlyInfo_IncCoachesHired(uvria_CSeasonMonthlyInfo *este)
{
    este->treinadores++;
    uvria_CSeason_CheckMonthlyObjectivesComplete(false, true, true);
}

/* _ZN18CSeasonMonthlyInfo9SetBeatenEv @00344000 */
void uvria_CSeasonMonthlyInfo_SetBeaten(uvria_CSeasonMonthlyInfo *este)
{
    este->derrotas++;
}

/* _ZN18CSeasonMonthlyInfo10SetWonGameEv @00344010 */
void uvria_CSeasonMonthlyInfo_SetWonGame(uvria_CSeasonMonthlyInfo *este)
{
    este->vitorias++;
}

/* _ZN18CSeasonMonthlyInfo23SetSignedStarGoalkeeperEv @00344020 */
void uvria_CSeasonMonthlyInfo_SetSignedStarGoalkeeper(uvria_CSeasonMonthlyInfo *este)
{
    este->contratou_goleiro = true;
}

/* _ZN18CSeasonMonthlyInfo21SetSignedStarDefenderEv @0034402c */
void uvria_CSeasonMonthlyInfo_SetSignedStarDefender(uvria_CSeasonMonthlyInfo *este)
{
    este->contratou_zagueiro = true;
}

/* _ZN18CSeasonMonthlyInfo18SetUpgradedStadiumEv @00344038 */
void uvria_CSeasonMonthlyInfo_SetUpgradedStadium(uvria_CSeasonMonthlyInfo *este)
{
    este->ampliou_estadio = true;
    uvria_CSeason_CheckMonthlyObjectivesComplete(false, true, true);
}

/* _ZN18CSeasonMonthlyInfo24SetRenewedPlayerContractEv @00344050 */
void uvria_CSeasonMonthlyInfo_SetRenewedPlayerContract(uvria_CSeasonMonthlyInfo *este)
{
    este->renovou_contrato = true;
    uvria_CSeason_CheckMonthlyObjectivesComplete(false, true, true);
}

/* _ZN18CSeasonMonthlyInfo11IncRedCardsEv @00344068 */
void uvria_CSeasonMonthlyInfo_IncRedCards(uvria_CSeasonMonthlyInfo *este)
{
    este->vermelhos++;
}

/* _ZN18CSeasonMonthlyInfo23SetSignedStarMidfielderEv @00344078 */
void uvria_CSeasonMonthlyInfo_SetSignedStarMidfielder(uvria_CSeasonMonthlyInfo *este)
{
    este->contratou_meia = true;
}

/* _ZN18CSeasonMonthlyInfo20SetSignedStarStrikerEv @00344084 */
void uvria_CSeasonMonthlyInfo_SetSignedStarStriker(uvria_CSeasonMonthlyInfo *este)
{
    este->contratou_atacante = true;
}

/* _ZN18CSeasonMonthlyInfo17SetInvestedInClubEv @00344090 */
void uvria_CSeasonMonthlyInfo_SetInvestedInClub(uvria_CSeasonMonthlyInfo *este)
{
    este->investiu_no_clube = true;
    uvria_CSeason_CheckMonthlyObjectivesComplete(false, true, true);
}

/* _ZN18CSeasonMonthlyInfo17GetInvestedInClubEv @0034415c */
bool uvria_CSeasonMonthlyInfo_GetInvestedInClub(const uvria_CSeasonMonthlyInfo *este)
{
    return este->investiu_no_clube;
}
