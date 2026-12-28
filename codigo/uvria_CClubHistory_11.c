/* Histórico de clubes: guarda o estádio de cada clube por onde o técnico passou. */
#include "uvria_CClubHistory_11.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a, const char *nome);

/* new[] com o construtor: sem obras, sem público */
static uvria_ClubeDoHistorico_11 *novos_clubes(int32_t total)
{
    uvria_ClubeDoHistorico_11 *lista = uvria_novo_vetor(total * sizeof *lista, 0, 0);
    for (int32_t i = 0; i < total; i++) {
        for (int32_t s = 0; s < UVRIA_SETORES_11; s++) lista[i].estadio.obras.semanas[s] = -1;
        lista[i].estadio.publico = lista[i].estadio.jogos_em_casa = 0;
    }
    return lista;
}

/* _ZN12CClubHistoryC1Ev @0033f630 */
uvria_CClubHistory *uvria_CClubHistory_cria(uvria_CClubHistory *este)
{
    este->total = 0;
    este->clubes = NULL;
    return este;
}

/* _ZN12CClubHistoryC2EiP18TSeasonStadiumInfo @0033f668
*/
uvria_CClubHistory *uvria_CClubHistory_cria_com(uvria_CClubHistory *este, int32_t time, const uvria_Estadio_11 *estadio)
{
    este->total = 1;
    este->clubes = novos_clubes(1);
    este->clubes->time = (uint16_t)time;
    este->clubes->estadio = *estadio;
    este->clubes->desconhecido_100c = 0;
    return este;
}

/* _ZN12CClubHistoryC1EPS_ @0033f6f4
*/
uvria_CClubHistory *uvria_CClubHistory_copia(uvria_CClubHistory *este, const uvria_CClubHistory *outro)
{
    este->total = outro->total;
    este->clubes = NULL;
    if (!este->total) return este;
    este->clubes = novos_clubes(este->total);
    memcpy(este->clubes, outro->clubes, este->total * sizeof *este->clubes);
    return este;
}

/* _ZN12CClubHistoryD2Ev @0033f63c */
uvria_CClubHistory *uvria_CClubHistory_destroi(uvria_CClubHistory *este)
{
    este->total = 0;
    if (este->clubes) { uvria_apaga_vetor(este->clubes); este->clubes = NULL; }
    return este;
}

/* _ZN12CClubHistory4LoadEP8CXGSFile @0033f7a8
*/
void uvria_CClubHistory_Load(uvria_CClubHistory *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, &este->total, sizeof este->total);
    if (!este->total) return;
    este->clubes = novos_clubes(este->total);
    arquivo->vt->Read(arquivo, este->clubes, este->total * (int32_t)sizeof *este->clubes);
}

/* _ZN12CClubHistory4SaveEP8CXGSFile @0033f870
*/
bool uvria_CClubHistory_Save(uvria_CClubHistory *este, uvria_CXGSFile *arquivo)
{
    bool certo = arquivo->vt->Write(arquivo, &este->total, sizeof este->total) == sizeof este->total;
    if (este->total) {
        int32_t bytes = este->total * (int32_t)sizeof *este->clubes;
        certo &= arquivo->vt->Write(arquivo, este->clubes, bytes) == bytes;
    }
    return certo;
}

/* _ZN12CClubHistory11GetClubInfoEi @0033f904
*/
uvria_ClubeDoHistorico_11 *uvria_CClubHistory_GetClubInfo(const uvria_CClubHistory *este, int32_t time)
{
    for (int32_t i = 0; i < este->total; i++) if (este->clubes[i].time == time) return este->clubes + i;
    return NULL;
}

/* _ZN12CClubHistory11SetClubInfoEiP18TSeasonStadiumInfo @0033f9ac
*/
void uvria_CClubHistory_SetClubInfo(uvria_CClubHistory *este, int32_t time, const uvria_Estadio_11 *estadio)
{
    uvria_ClubeDoHistorico_11 *clube = uvria_CClubHistory_GetClubInfo(este, time);
    if (clube) {
        if (estadio) clube->estadio = *estadio;
        return;
    }
    uint32_t bytes = (este->total + 1) * sizeof *clube;
    uvria_ClubeDoHistorico_11 *lista = uvria_novo_vetor(bytes, 0, 0);
    memset(lista, 0, bytes);
    memcpy(lista, este->clubes, este->total * sizeof *lista);
    lista[este->total].time = (uint16_t)time;
    if (estadio) lista[este->total].estadio = *estadio;
    if (este->clubes) uvria_apaga_vetor(este->clubes);
    este->clubes = lista;
    este->total++;
}

/* _ZN12CClubHistory14AssignNewArrayEP22TSeasonClubHistoryInfo @0033fbe8 : guarda: se o clube não estiver na lista, a original copia um a mais
 * Refaz a lista sem este clube; o total já chega descontado.
*/
void uvria_CClubHistory_AssignNewArray(uvria_CClubHistory *este, const uvria_ClubeDoHistorico_11 *fora)
{
    uvria_ClubeDoHistorico_11 *lista = NULL;
    if (este->total) {
        lista = novos_clubes(este->total);
        for (int32_t i = 0, n = 0; i <= este->total && n < este->total; i++)
            if (este->clubes[i].time != fora->time) lista[n++] = este->clubes[i];
    }
    if (este->clubes) uvria_apaga_vetor(este->clubes);
    este->clubes = lista;
}

/* _ZN12CClubHistory8ValidateEb @0033fb14 : guarda: a lista pode ficar vazia no meio
 * Defeito original: ao tirar um clube, pula a conferência do que veio para o lugar dele.
*/
void uvria_CClubHistory_Validate(uvria_CClubHistory *este, bool grava)
{
    for (int32_t i = 0; i < este->total; i++) {
        uvria_ClubeDoHistorico_11 *clube = este->clubes + i;
        if (!uvria_CDataBase_IsTeamIDValid(clube->time)) {
            este->total--;
            uvria_CClubHistory_AssignNewArray(este, clube);
            if (grava) uvria_CSeason_Save(false, NULL);
        } else if (clube->desconhecido_100c < 0) clube->desconhecido_100c = 0;
    }
}
