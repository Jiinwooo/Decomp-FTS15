/* Acesso ao estado da carreira: clube. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;

/* _ZN7CSeason17GetTeamManagementEv @0032addc */
uvria_CTeamManagement * uvria_CSeason_GetTeamManagement(void)
{
    return &uvria_temporada->gestao;
}

/* _ZN7CSeason21GetCurClubSeasonCountEv @00330f58 */
int32_t uvria_CSeason_GetCurClubSeasonCount(void)
{
    return uvria_temporada->temporadas_no_clube;
}

/* _ZN7CSeason13GetUserTeamIDEv @003223f4 */
int32_t uvria_CSeason_GetUserTeamID(void)
{
    return uvria_temporada->time_do_usuario;
}

/* _ZN7CSeason17GetUserPopularityEv @00333918 */
float uvria_CSeason_GetUserPopularity(void)
{
    return uvria_temporada->popularidade;
}

UVRIA_JOGO(_ZN15CTeamManagement8CopyDataEPKS_) extern void uvria_CTeamManagement_CopyData(uvria_CTeamManagement *este, const uvria_CTeamManagement *outro);
UVRIA_JOGO(_ZN15CTeamManagement22GetNumPermanentPlayersERi) extern int32_t uvria_CTeamManagement_GetNumPermanentPlayers(uvria_CTeamManagement *este, int32_t *quantos);
UVRIA_JOGO(_ZN15CTeamManagement8ValidateEbb) extern void uvria_CTeamManagement_Validate(uvria_CTeamManagement *este, bool plantel, bool forcado);

/* _ZN7CSeason17GetSuspensionInfoEv @0032b02c */
uvria_SuspensoesTemporada * uvria_CSeason_GetSuspensionInfo(void)
{
    return &uvria_temporada->suspensoes;
}

/* _ZN7CSeason25GetTeamManTournamentIndexEv @00334194 */
int32_t uvria_CSeason_GetTeamManTournamentIndex(void)
{
    return uvria_temporada->suspensoes.torneio;
}

/* _ZN7CSeason17SetTeamManagementEP15CTeamManagement @0033c188 */
void uvria_CSeason_SetTeamManagement(const uvria_CTeamManagement *outro)
{
    uvria_CTeamManagement_CopyData(&uvria_temporada->gestao, outro);
}

/* _ZN7CSeason22GetNumPermanentPlayersERi @0033410c */
int32_t uvria_CSeason_GetNumPermanentPlayers(int32_t *quantos)
{
    return uvria_CTeamManagement_GetNumPermanentPlayers(&uvria_temporada->gestao, quantos);
}

/* _ZN7CSeason22ValidateTeamManagementEbb @003344cc */
void uvria_CSeason_ValidateTeamManagement(bool plantel, bool forcado)
{
    uvria_CTeamManagement_Validate(&uvria_temporada->gestao, plantel, forcado);
}
