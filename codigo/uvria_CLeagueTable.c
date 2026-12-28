/* Tabela de classificação. */
#include "uvria_fts15_tipos.h"

const uint32_t uvria_ofs_CLeagueTable_linhas = offsetof(uvria_CLeagueTable, linhas);   /* usado pelo teste */

/* _ZN17TLeagueTableEntry11GetNumDrawsEv @0034bde4 */
int uvria_TLeagueTableEntry_GetNumDraws(const uvria_TLeagueTableEntry *linha)
{
    return linha->jogos - linha->vitorias - linha->derrotas;
}

/* _ZN17TLeagueTableEntry12GetNumPointsEv @0034bdfc */
int uvria_TLeagueTableEntry_GetNumPoints(const uvria_TLeagueTableEntry *linha)
{
    return linha->vitorias * 3 + uvria_TLeagueTableEntry_GetNumDraws(linha);
}

/* _ZN17TLeagueTableEntry17GetGoalDifferenceEv @0034be1c */
int uvria_TLeagueTableEntry_GetGoalDifference(const uvria_TLeagueTableEntry *linha)
{
    return linha->gols_pro - linha->gols_contra;
}

/* _ZN12CLeagueTable26GetLeagueTableEntryByIndexEi @0034d548 */
uvria_TLeagueTableEntry *uvria_CLeagueTable_GetLeagueTableEntryByIndex(const uvria_CLeagueTable *tabela, int posicao)
{
    return tabela->linhas + posicao;
}
