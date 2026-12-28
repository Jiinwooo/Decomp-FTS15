/* Carreira: premiacoes. */
#include "uvria_CSeason.h"
typedef struct { uint8_t desconhecido_0[0x10c]; int32_t pais; } uvria_AgenteClube;
typedef struct { uint8_t desconhecido_0[6], diretas,repescagem; } uvria_RegraContinental;
typedef struct { uint8_t desconhecido_0[0x8a80 + UVRIA_PONTEIROS(6)], registrou_investimento, desconhecido_8a81[0x813]; } uvria_PerfilCarreira;
typedef struct { uint32_t tipo; uint8_t possivel[3], desconhecido_7; } uvria_DadoObjetivoMes;
UVRIA_JOGO(MC_tMonthlyObjectiveData) extern const uvria_DadoObjetivoMes uvria_dados_mensais[18];
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN7CSeason18GetCurMonthHasGameERiRb) extern bool uvria_CSeason_GetCurMonthHasGame(int32_t *quantos,bool *oficial);;
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela,int32_t *semanas);;

/* _ZN7CSeason23IsMonthlyObjectiveValidE17EMonthlyObjectivei @003463f0
*/
bool uvria_CSeason_IsMonthlyObjectiveValid(uint32_t objetivo, int32_t posicao)
{
    for (int i=0;i<posicao;++i)
        if ((uint32_t)uvria_temporada->objetivos_mensais[3*i] == objetivo) return false;
    if ((uint32_t)posicao<3 && !uvria_dados_mensais[objetivo].possivel[posicao]) return false;
    int32_t quantos; bool oficial;
    bool tem_jogo=uvria_CSeason_GetCurMonthHasGame(&quantos,&oficial);
    if (objetivo>16) return true;
    uint32_t bit=1u<<objetivo;
    if (bit & 0x6187u) return tem_jogo;
    if (!(bit & 0x18620u)) return objetivo!=11;
    for (int i=0;i<posicao;++i) {
        uint32_t outro=(uint32_t)uvria_temporada->objetivos_mensais[3*i]-5;
        if (outro<12 && ((1u<<outro)&0xc31u)) return false;
    }
    int32_t janela, semanas;
    return uvria_CSeason_GetInTransferWindow(&janela,&semanas) && semanas>2;
}
