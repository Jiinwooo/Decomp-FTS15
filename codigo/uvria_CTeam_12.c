/* Situação do atleta para a tela do elenco. */
#include "uvria_Partida_12.h"
UVRIA_JOGO(tGame) extern uvria_Partida_12 uvria_tGame;
typedef struct { uint8_t desconhecido_0[4], lesao, desconhecido_5[8], suspenso[14], amarelos[14]; } uvria_EstadoTemporada_12;
UVRIA_LAYOUT32(uvria_EstadoTemporada_12, amarelos, 0x1b);
typedef struct uvria_Suspensao_12 uvria_Suspensao_12;
struct uvria_Suspensao_12 { int32_t desconhecido_0; };
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_EstadoTemporada_12 *uvria_CTeamManagement_GetSeasonPlayerStateByID(void *este, int id);
UVRIA_JOGO(_ZN15CTeamManagement7GetTypeEv) extern int uvria_CTeamManagement_GetType(const void *este);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo13GetTournIndexEv) extern int uvria_CSeasonSuspensionInfo_GetTournIndex(const uvria_Suspensao_12 *este);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv) extern int uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(uvria_Suspensao_12 *este);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern uvria_Suspensao_12 *uvria_CSeason_GetSuspensionInfo(void);

enum { UVRIA_MAXIMO_ELENCO_12 = 32 };
enum { UVRIA_MACHUCADO_12 = 1, UVRIA_EXPULSO_12 = 2, UVRIA_SUSPENSO_12 = 4, UVRIA_PENDURADO_12 = 8 };

static int situacao_na_temporada(void *tecnico, int id)
{
    const uvria_EstadoTemporada_12 *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, id);
    uvria_Suspensao_12 *regra = uvria_CSeason_GetSuspensionInfo();
    int marcas = estado->lesao != 0 ? UVRIA_MACHUCADO_12 : 0;
    if (uvria_CSeasonSuspensionInfo_GetTournIndex(regra) == -1) return marcas;
    if (estado->suspenso[uvria_CSeasonSuspensionInfo_GetTournIndex(regra)]) marcas |= UVRIA_SUSPENSO_12;
    const int amarelos = estado->amarelos[uvria_CSeasonSuspensionInfo_GetTournIndex(regra)];
    if (amarelos == uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(regra) - 1) marcas |= UVRIA_PENDURADO_12;
    return marcas;
}

/* _ZN5CTeam22GetPlayerStateFlagByIDEi @00317824 : guarda: id que não está no elenco devolve zero
*/
int uvria_CTeam_GetPlayerStateFlagByID(uvria_Time_12 *este, int id)
{
    if (!uvria_tGame.inverte_uniforme && uvria_CTeamManagement_GetType(este->tecnico) != 0) return situacao_na_temporada(este->tecnico, id);
    for (int i = 0; i < UVRIA_MAXIMO_ELENCO_12; ++i) {
        const uvria_Ficha_12 *ficha = &este->elenco[i];
        if (ficha->id != id) continue;
        int marcas = ficha->condicao < 0x47c7 ? UVRIA_MACHUCADO_12 : 0;
        if (ficha->cartao == 1) marcas |= UVRIA_PENDURADO_12;
        if (ficha->cartao == 2) marcas |= UVRIA_EXPULSO_12;
        return marcas | (ficha->substituicao & 8) << 1 | (ficha->substituicao & 4) << 3 | (ficha->substituicao & 0x10) << 2;
    }
    return 0;
}
