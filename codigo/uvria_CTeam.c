/* O time de uma partida: fichas dos jogadores, substituições e técnico. */
#include "uvria_CTeam.h"

UVRIA_JOGO(_ZN15CTeamManagement13SetOwnerCTeamEP5CTeam) extern void uvria_CTeamManagement_SetOwnerCTeam(uvria_CTeamManagement *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);

/* _ZN5CTeamC2Ev @00317330 */
uvria_CTeam *uvria_CTeam_cria(uvria_CTeam *este)
{
    este->jogadores = NULL;
    este->desconhecido_10f0 = NULL;
    este->tecnico = NULL;
    return este;
}

/* _ZN5CTeamD1Ev @00317350 */
uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este)
{
    return este;
}

/* _ZN5CTeam14GetPlayerIndexEi @00317354
*/
int uvria_CTeam_GetPlayerIndex(const uvria_CTeam *este, int32_t id)
{
    for (int i = 0; i < este->total_jogadores; i++)
        if (este->jogadores[i].id == id) return i;
    return -1;
}

/* _ZN5CTeam11GetPlayerIDEi @003173a0
*/
int uvria_CTeam_GetPlayerID(const uvria_CTeam *este, int32_t lugar)
{
    return este->jogadores[lugar].id;
}

/* _ZN5CTeam13GetPlayerInfoEi @003173b8
*/
uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *este, int32_t lugar)
{
    return &este->jogadores[lugar];
}

/* _ZN5CTeam17GetPlayerInfoByIDEi @003173cc
*/
uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int32_t id)
{
    for (int i = 0; i < este->total_jogadores; i++)
        if (este->jogadores[i].id == id) return &este->jogadores[i];
    return NULL;
}

/* conta as trocas entre os 7 do banco; sem `todas`, só as que já entraram em campo */
static int uvria_trocas(const uvria_CTeam *este, bool todas)
{
    int limite = este->total_jogadores > 18 ? 18 : este->total_jogadores, feitas = 0;
    for (int i = 11; i < limite; i++) {
        uint8_t s = este->jogadores[i].substituicao;
        if (s && ((s & UVRIA_SUB_JOGOU) || todas)) feitas++;
    }
    return feitas;
}

/* _ZN5CTeam14GetNumSubsUsedEb @00317418
*/
int uvria_CTeam_GetNumSubsUsed(const uvria_CTeam *este, bool todas)
{
    return uvria_trocas(este, todas);
}

/* _ZN5CTeam14GetNumSubsLeftEiib @0031748c : são sempre 3 trocas
*/
int uvria_CTeam_GetNumSubsLeft(const uvria_CTeam *este, int32_t a, int32_t b, bool todas)
{
    (void)a;
    (void)b;
    return 3 - uvria_trocas(este, todas);
}

/* _ZN5CTeam13GetSubPendingEi @00317500
*/
bool uvria_CTeam_GetSubPending(const uvria_CTeam *este, int32_t lugar)
{
    return este->jogadores[lugar].substituicao & UVRIA_SUB_PENDENTE;
}

/* _ZN5CTeam9IsInjuredEi @00317540
*/
bool uvria_CTeam_IsInjured(const uvria_CTeam *este, int32_t lugar)
{
    return este->jogadores[lugar].condicao < 0x47c7;
}

/* _ZN5CTeam10SetTeamManEP15CTeamManagement @0031830c
*/
void uvria_CTeam_SetTeamMan(uvria_CTeam *este, uvria_CTeamManagement *tecnico)
{
    este->tecnico = tecnico;
    if (!tecnico) return;
    uvria_CTeamManagement_SetOwnerCTeam(tecnico, este);
    este->formacao = uvria_CTeamManagement_GetTactics(este->tecnico)->formacao;
    este->estilo = uvria_CTeamManagement_GetTactics(este->tecnico)->estilo;
}

/* _ZN5CTeam10GetTeamManEv @00318358 */
uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este)
{
    return este->tecnico;
}

/* _ZN5CTeam11SwapPlayersEii @00318364
*/
void uvria_CTeam_SwapPlayers(uvria_CTeam *este, int32_t a, int32_t b)
{
    uvria_TPlayerInfo troca = este->jogadores[a];
    este->jogadores[a] = este->jogadores[b];
    este->jogadores[b] = troca;
}
