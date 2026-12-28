/* O que foi escolhido para a próxima partida: times, lado de cada controle e jogador fixo. */
#include "uvria_fts15_tipos.h"

UVRIA_JOGO(_ZN10CGameSetup10ms_iHomeIDE) extern int32_t uvria_CGameSetup_ms_iHomeID;
UVRIA_JOGO(_ZN10CGameSetup10ms_iAwayIDE) extern int32_t uvria_CGameSetup_ms_iAwayID;
UVRIA_JOGO(_ZN10CGameSetup8ms_iSideE) extern int32_t uvria_CGameSetup_ms_iSide[4];
UVRIA_JOGO(_ZN10CGameSetup22ms_bFixedPlayerControlE) extern bool uvria_CGameSetup_ms_bFixedPlayerControl[2];
UVRIA_JOGO(_ZN10CGameSetup27ms_iFixedPlayerControlIndexE) extern int32_t uvria_CGameSetup_ms_iFixedPlayerControlIndex[2];

/* _ZN10CGameSetup8SetTeamsEii @0019e3c8 */
void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora)
{
    uvria_CGameSetup_ms_iHomeID = casa;
    uvria_CGameSetup_ms_iAwayID = fora;
}
/* _ZN10CGameSetup8GetTeamsERiS0_ @0019e3f8 */
void uvria_CGameSetup_GetTeams(int32_t *casa, int32_t *fora)
{
    *casa = uvria_CGameSetup_ms_iHomeID;
    *fora = uvria_CGameSetup_ms_iAwayID;
}
/* _ZN10CGameSetup13SetPlayerSideEii @0019e430 */
void uvria_CGameSetup_SetPlayerSide(int32_t controle, int32_t lado) { uvria_CGameSetup_ms_iSide[controle] = lado; }
/* _ZN10CGameSetup13GetPlayerSideEi @0019e450 */
int32_t uvria_CGameSetup_GetPlayerSide(int32_t controle) { return uvria_CGameSetup_ms_iSide[controle]; }
/* _ZN10CGameSetup21SetFixedPlayerControlEib @0019e470 */
void uvria_CGameSetup_SetFixedPlayerControl(int32_t lado, bool fixo) { uvria_CGameSetup_ms_bFixedPlayerControl[lado] = fixo; }
/* _ZN10CGameSetup21GetFixedPlayerControlEi @0019e490 */
bool uvria_CGameSetup_GetFixedPlayerControl(int32_t lado) { return uvria_CGameSetup_ms_bFixedPlayerControl[lado]; }
/* _ZN10CGameSetup23SetFixedPlayerControlIDEii @0019e4b0 */
void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t jogador) { uvria_CGameSetup_ms_iFixedPlayerControlIndex[lado] = jogador; }
/* _ZN10CGameSetup23GetFixedPlayerControlIDEi @0019e4d0 */
int32_t uvria_CGameSetup_GetFixedPlayerControlID(int32_t lado) { return uvria_CGameSetup_ms_iFixedPlayerControlIndex[lado]; }
