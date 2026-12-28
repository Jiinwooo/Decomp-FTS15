/* Comparador de classificação da liga. */
#include "uvria_fts15_tipos.h"

typedef struct {
    uint16_t time;
    uint8_t jogos,vitorias,derrotas,desconhecido_5;
    uint16_t gols_pro,gols_contra;
    uint8_t desconhecido_a[6];
} uvria_LinhaClassificacao_QSort_2;
UVRIA_LAYOUT_FIXO(uvria_LinhaClassificacao_QSort_2,gols_pro,6);
UVRIA_TAMANHO_FIXO(uvria_LinhaClassificacao_QSort_2,16);
UVRIA_JOGO(_ZN17TLeagueTableEntry12GetNumPointsEv) extern int uvria_TLeagueTableEntry_GetNumPoints(const uvria_LinhaClassificacao_QSort_2 *linha);
UVRIA_JOGO(_ZN17TLeagueTableEntry17GetGoalDifferenceEv) extern int uvria_TLeagueTableEntry_GetGoalDifference(const uvria_LinhaClassificacao_QSort_2 *linha);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time,int tamanho,bool atual,int idioma);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_Z31XGSFont_RemoveSpecialCharactersPwb) extern void uvria_XGSFont_RemoveSpecialCharacters(uvria_letra *texto,bool ativo);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a,const uvria_letra *b);

/* _Z16QSortLeagueTablePKvS0_ @0035a5c0
 * Defeito original: se empata em pontos e saldo, compara gols contra e a favor da própria linha a, não da linha b.
*/
int uvria_QSortLeagueTable(const uvria_LinhaClassificacao_QSort_2 *a,const uvria_LinhaClassificacao_QSort_2 *b)
{
    if (!a->jogos && !b->jogos) {
        uvria_letra nome_a[256],nome_b[256];
        uvria_xstrcpy(nome_a,uvria_CDataBase_GetTeamName(a->time,2,true,-1));
        uvria_XGSFont_RemoveSpecialCharacters(nome_a,true);
        uvria_xstrcpy(nome_b,uvria_CDataBase_GetTeamName(b->time,2,true,-1));
        uvria_XGSFont_RemoveSpecialCharacters(nome_b,true);
        return uvria_xstrcmp(nome_a,nome_b);
    }
    int x=uvria_TLeagueTableEntry_GetNumPoints(a);
    int y=uvria_TLeagueTableEntry_GetNumPoints(b);
    if (x==y) {
        x=uvria_TLeagueTableEntry_GetGoalDifference(a);
        y=uvria_TLeagueTableEntry_GetGoalDifference(b);
        if (x==y) return a->gols_contra==a->gols_pro?1:(int)a->gols_contra-(int)a->gols_pro;
    }
    return (int32_t)((uint32_t)y-x);
}
