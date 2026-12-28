/* O estádio do time do usuário: visual com e sem obra, e o andamento das obras. */
#include "uvria_CClubHistory_11.h"

UVRIA_JOGO(_ZN7CGfxEnv22SetSectionConstructingER10TEnvConfig15EStadiumSection) extern void uvria_CGfxEnv_SetSectionConstructing(uvria_AmbienteDoEstadio_11 *config, int32_t setor);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino, const char *origem, uint32_t cabe);

/* _ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb @002578e8
*/
void uvria_TSeasonStadiumInfo_GetEnvConfig(const uvria_Estadio_11 *este, uvria_AmbienteDoEstadio_11 *config, bool pronto)
{
    *config = este->ambiente;
    if (pronto) return;
    for (int32_t s = 0; s < UVRIA_SETORES_11; s++)
        if (este->obras.semanas[s] > 0) uvria_CGfxEnv_SetSectionConstructing(config, s);
}

/* _ZN18TSeasonStadiumInfo12SetEnvConfigERK10TEnvConfig @00258f74 : o desenho de obra nunca é guardado, fica o de antes
*/
void uvria_TSeasonStadiumInfo_SetEnvConfig(uvria_Estadio_11 *este, const uvria_AmbienteDoEstadio_11 *novo_ambiente)
{
    uvria_AmbienteDoEstadio_11 antes = este->ambiente;
    este->ambiente = *novo_ambiente;
    for (int32_t i = 0; i < UVRIA_TEXTURAS_DO_ESTADIO_11; i++)
        if (strstr(este->ambiente.texturas[i].nome, "construction"))
            uvria_strlcpy(este->ambiente.texturas[i].nome, antes.texturas[i].nome, sizeof antes.texturas[i].nome);
}

/* _ZN24TStadiumConstructionInfo23ProcessConstructionWeekEv @0033c5c4 : devolve se alguma obra acabou nesta semana
*/
bool uvria_TStadiumConstructionInfo_ProcessConstructionWeek(uvria_Obras_11 *este)
{
    bool acabou = false;
    for (int32_t s = 0; s < UVRIA_SETORES_11; s++)
        if (este->semanas[s] > 0 && !--este->semanas[s]) acabou = true;
    return acabou;
}
