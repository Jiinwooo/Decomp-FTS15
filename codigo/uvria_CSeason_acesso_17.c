/* Temporada: quem sobe e quem desce de divisão. */
#include "uvria_CSeason_16.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament8GetRulesEv) extern const uvria_RegrasDaLiga_16 *uvria_CTournament_GetRules(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_LinhaDaTabela_16 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_CLeagueTable *este, int32_t lugar);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_16 uvria_MC_tTournamentHardCodedInfo[];
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(uvria_CTournament *este);
UVRIA_JOGO(_ZN7CSeason18ValidateLeagueTreeE9ESeasonID) extern void uvria_CSeason_ValidateLeagueTree(uvria_Temporada_16 *este, int32_t temporada);

#define T uvria_temporada
enum { UVRIA_TIMES_NA_DIVISAO = 48, UVRIA_LUGAR_DA_REPESCAGEM = 8, UVRIA_VAGA_LIVRE = 0xffff };

static int32_t uvria_divisao_na_arvore(const uvria_ArvoreLigas *a, int32_t time)
{
    for (int i = 0; i < a->quantas; i++)
        for (int j = 0; j < a->contagens[i]; j++)
            if (a->times[i][j] == time) return i;
    return -1;
}
/* na divisão do usuário vale a tabela; nas outras, a força dos times. A lista fica também na árvore */
static void uvria_classifica_divisao(uvria_ArvoreLigas *a, int divisao, bool do_usuario, uvria_CLeagueTable *tabela, int32_t *ordem)
{
    if (do_usuario) {
        for (int i = 0; i < a->contagens[divisao]; i++) ordem[i] = uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, i)->time;
        return;
    }
    uint16_t *times = a->times[divisao];
    const int total = a->contagens[divisao];
    bool tem_usuario = false;
    for (int i = 0; i < total; i++) {
        ordem[i] = times[i];
        tem_usuario |= times[i] == T->time_do_usuario;
    }
    if (!tem_usuario) uvria_MCU_InsertionSortTeamRating(ordem, total, uvria_CDataBase_GetTeamRating);
    for (int i = 0; i < total; i++) ordem[i] = times[i] = (uint16_t)ordem[i];
}
static bool uvria_divisao_incompleta(const uvria_ArvoreLigas *a, int divisao)
{
    for (int i = 0; i < a->contagens[divisao]; i++)
        if (a->times[divisao][i] == UVRIA_VAGA_LIVRE) return true;
    return false;
}
static int32_t uvria_lugar_na_divisao(const uvria_ArvoreLigas *a, int divisao, int32_t time)
{
    int32_t lugar = -1;
    for (int i = 0; i < a->contagens[divisao]; i++)
        if (a->times[divisao][i] == time) lugar = i;
    return lugar;
}

/* _ZN7CSeason21DoPromotionRelegationE9ESeasonID @0032d6cc : em cada par de divisões, os últimos de cima trocam de lugar com os primeiros de baixo; a última vaga é da repescagem. Guarda: time que não está na divisão não troca; a original escreve antes da lista
*/
void uvria_CSeason_DoPromotionRelegation(uvria_Temporada_16 *este, int32_t temporada)
{
    uvria_ArvoreLigas *a = &este->arvores[temporada];
    const int32_t minha = T && T->modo_tecnico ? uvria_divisao_na_arvore(&T->arvores[temporada], T->time_do_usuario) : (uint16_t)T->arvore_avulsa;
    if (!a->quantas) return;
    uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(este->torneios[0]);
    uvria_CTournament_GetRules(este->torneios[0]);
    for (int d = 0; d < a->quantas - 1; d++) {
        const uvria_RegrasDaLiga_16 *cima = &uvria_MC_tTournamentHardCodedInfo[a->ligas[d]].regras, *baixo = &uvria_MC_tTournamentHardCodedInfo[a->ligas[d + 1]].regras;
        const int32_t liga = a->ligas[d], rebaixam = cima->rebaixam;
        const bool repescagem = baixo->repescagem && d + 1 == minha;
        int32_t descem[UVRIA_TIMES_NA_DIVISAO], sobem[UVRIA_TIMES_NA_DIVISAO], ultimo = a->contagens[d] - 1;
        uvria_classifica_divisao(a, d, d == minha, tabela, descem);
        if (d + 1 != minha && uvria_divisao_incompleta(a, d + 1)) for (int i = 0; i < a->contagens[d + 1]; i++) sobem[i] = a->times[d + 1][i];
        else uvria_classifica_divisao(a, d + 1, d + 1 == minha, tabela, sobem);
        if (minha != -1 && este->arvores[T->temporada].ligas[minha] == liga) ultimo = uvria_CTournament_GetNumStartingTeams(T->torneios[0]) - 1;
        for (int i = 0; i < rebaixam; i++, ultimo--) {
            int32_t desce = descem[ultimo], sobe = sobem[i];
            if (repescagem && i == rebaixam - 1 && este->torneios[UVRIA_LUGAR_DA_REPESCAGEM]
                && uvria_CTournament_DidTeamWin(este->torneios[UVRIA_LUGAR_DA_REPESCAGEM], este->time_do_usuario) == 1) sobe = este->time_do_usuario;
            int32_t de = uvria_lugar_na_divisao(a, d, desce), para = uvria_lugar_na_divisao(a, d + 1, sobe);
            if (de < 0 || para < 0) continue;
            uint16_t troca = a->times[d][de];
            a->times[d][de] = a->times[d + 1][para];
            a->times[d + 1][para] = troca;
        }
    }
    uvria_CSeason_ValidateLeagueTree(este, temporada);
}
