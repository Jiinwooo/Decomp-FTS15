/* Ciclo de vida da temporada. */
#include "uvria_CSeason.h"
UVRIA_TAMANHO32(uvria_CSeason, 0x2654);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN15CSeasonScheduleC2Ev) extern uvria_CSeasonSchedule *uvria_CSeasonSchedule_cria(uvria_CSeasonSchedule *calendario);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfoC2Ev) extern uvria_CSeasonMonthlyInfo *uvria_CSeasonMonthlyInfo_cria(uvria_CSeasonMonthlyInfo *mes);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *gestao);
UVRIA_JOGO(_ZN7CSeason27InitGeneratedTournamentInfoEv) extern void uvria_CSeason_InitGeneratedTournamentInfo(void);

/* _ZN7CSeason4InitEv @0031f7f0
*/
void uvria_CSeason_Init(void)
{
    if (!uvria_temporada) {
        uvria_CSeason *nova = uvria_novo(sizeof(*nova), 0, 0);
        uvria_CSeasonSchedule_cria(&nova->calendario);
        uvria_CSeasonMonthlyInfo_cria(&nova->resumo_mensal);
        for (unsigned i=0; i<14; ++i) nova->torneios[i] = NULL;
        uvria_CTeamManagement_cria(&nova->gestao);
        memset(nova, 0, sizeof(*nova));
        uvria_temporada=nova;
    }
    uvria_CSeason_InitGeneratedTournamentInfo();
}
