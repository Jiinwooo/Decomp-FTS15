/* Carreira: configuração do ano e cumprimento dos objetivos. */
#include "uvria_CSeason.h"
typedef struct {
    uint8_t desconhecido_0[0x2dc];
    int32_t ano_base, desconhecido_2e0;
} uvria_TInfoAno;
UVRIA_TAMANHO_FIXO(uvria_TInfoAno, 0x2e4);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TInfoAno uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);

/* _ZN7CSeason13ReadStartYearE9ESeasonID @00320e68
*/
void uvria_CSeason_ReadStartYear(uint32_t competicao)
{
    int32_t ajuste = uvria_CConfig_GetVar(11);
    uvria_temporada->ano_inicial = (uint16_t)((uint32_t)uvria_MC_tSeasonInfo[competicao].ano_base + (uint32_t)ajuste);
}

/* _ZN7CSeason30GetAllSeasonObjectivesCompleteEv @0034635c
*/
bool uvria_CSeason_GetAllSeasonObjectivesComplete(void)
{
    for (unsigned i = 0; i < uvria_temporada->quantos_objetivos; ++i)
        if (uvria_temporada->objetivos[i].situacao != 1) return false;
    return true;
}
