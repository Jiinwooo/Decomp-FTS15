/* Classificação do torneio: monta, atualiza a cada rodada e faz as contas de "já é campeão". */
#include "uvria_Torneio_11.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z16QSortLeagueTablePKvS0_) extern int uvria_QSortLeagueTable(const uvria_Colocado_11 *a, const uvria_Colocado_11 *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_Colocado_11 *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_Colocado_11 *, const uvria_Colocado_11 *));

/* _ZN12CLeagueTable11GetNumTeamsEv @0034d55c */
uint8_t uvria_CLeagueTable_GetNumTeams(const uvria_Classificacao_11 *este) { return este->times; }

/* _ZN12CLeagueTable12GetNumGroupsEv @0034d564 */
uint8_t uvria_CLeagueTable_GetNumGroups(const uvria_Classificacao_11 *este) { return este->grupos; }

/* _ZN12CLeagueTable19GetNumTeamsPerGroupEi @0034d324
*/
uint8_t uvria_CLeagueTable_GetNumTeamsPerGroup(const uvria_Classificacao_11 *este, int32_t grupo) { return este->times_por_grupo[grupo]; }

/* _ZN12CLeagueTableC2Ev @0034c924 */
uvria_Classificacao_11 *uvria_CLeagueTable_cria(uvria_Classificacao_11 *este)
{
    este->linhas = NULL;
    este->times_por_grupo = NULL;
    return este;
}

/* _ZN12CLeagueTableD2Ev @0034c930 */
uvria_Classificacao_11 *uvria_CLeagueTable_destroi(uvria_Classificacao_11 *este)
{
    if (este->linhas) { uvria_apaga_vetor(este->linhas); este->linhas = NULL; }
    if (este->times_por_grupo) { uvria_apaga_vetor(este->times_por_grupo); este->times_por_grupo = NULL; }
    return este;
}

static void ordena_grupos(const uvria_Classificacao_11 *este, uvria_Colocado_11 *linhas)
{
    for (int32_t g = 0, inicio = 0; g < este->grupos; inicio += este->times_por_grupo[g++])
        uvria_qsort(linhas + inicio, este->times_por_grupo[g], sizeof *linhas, uvria_QSortLeagueTable);
}

/* _ZN12CLeagueTable4InitEhhPtPh @0034cad8
*/
void uvria_CLeagueTable_Init(uvria_Classificacao_11 *este, uint8_t times, uint8_t grupos, const uint16_t *ids, const uint8_t *times_por_grupo)
{
    este->times = times;
    este->grupos_no_inicio = este->grupos = grupos;
    if (!este->linhas) este->linhas = uvria_novo_vetor(times * sizeof *este->linhas, 0, 0);
    for (int32_t i = 0; i < este->times; i++) este->linhas[i] = (uvria_Colocado_11){ .time = ids[i] };
    if (!este->times_por_grupo) este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    for (int32_t g = 0; g < este->grupos; g++) este->times_por_grupo[g] = times_por_grupo[g];
    ordena_grupos(este, este->linhas);
}

/* Simula o resto do campeonato e diz em que lugar do grupo o time acaba (-1 = não está na tabela). Melhor caso: ele ganha
 * tudo e os outros perdem tudo; pior caso: o contrário. O saldo falso garante que empate em pontos conte contra a hipótese. */
static int32_t lugar_no_fim(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, bool melhor_caso)
{
    int32_t lugar = -1;
    uvria_Colocado_11 *fim = uvria_novo_vetor(este->times * sizeof *fim, 0, 0);
    memcpy(fim, este->linhas, este->times * sizeof *fim);
    for (int32_t i = 0; i < este->times; i++) {
        uint8_t faltam = (uint8_t)(jogos - fim[i].jogos);
        bool ganha = (fim[i].time == time) == melhor_caso;
        fim[i].jogos = (uint8_t)jogos;
        if (ganha) fim[i].vitorias += faltam; else fim[i].derrotas += faltam;
        fim[i].gols_pro = ganha;
        fim[i].gols_contra = !ganha;
    }
    ordena_grupos(este, fim);
    for (int32_t g = 0, inicio = 0; g < este->grupos && lugar < 0; inicio += este->times_por_grupo[g++])
        for (int32_t i = 0; i < este->times_por_grupo[g]; i++)
            if (fim[inicio + i].time == time) { lugar = i; break; }
    if (fim) uvria_apaga_vetor(fim);
    return lugar;
}

/* _ZN12CLeagueTable35IsTeamGuaranteedAtLeastThisPositionEiii @0034cf78
*/
bool uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, int32_t lugar)
{
    int32_t fim = lugar_no_fim(este, time, jogos, false);
    return fim >= 0 && fim <= lugar;
}

/* _ZN12CLeagueTable29IsTeamUnableReachThisPositionEiii @0034d114
*/
bool uvria_CLeagueTable_IsTeamUnableReachThisPosition(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, int32_t lugar)
{
    return lugar_no_fim(este, time, jogos, true) > lugar;
}

/* _ZN12CLeagueTable17HasTeamAlreadyWonEii @0034d488 */
bool uvria_CLeagueTable_HasTeamAlreadyWon(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos)
{
    return uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(este, time, jogos, 0);
}

static void soma_jogo(uvria_Classificacao_11 *este, uint16_t time, uint8_t pro, uint8_t contra, int32_t total)
{
    uvria_Colocado_11 *linha = NULL;
    for (int32_t i = 0; i < total && i < este->times; i++) if (este->linhas[i].time == time) linha = este->linhas + i;
    if (!linha) return;
    linha->jogos++;
    if (pro > contra) linha->vitorias++;
    else if (pro < contra) linha->derrotas++;
    linha->gols_pro += pro;
    linha->gols_contra += contra;
}

/* _ZN12CLeagueTable6UpdateEP20TTournamentRoundInfo @0034cc18 : guarda: a rodada não passa do tamanho da tabela
 * Defeito original: o movimento é calculado sempre nas primeiras linhas da tabela, como se só existisse o primeiro grupo.
*/
void uvria_CLeagueTable_Update(uvria_Classificacao_11 *este, uvria_Rodada_11 *rodada)
{
    uvria_Colocado_11 *antes = uvria_novo_vetor(este->times * sizeof *antes, 0, 0);
    for (int32_t i = 0; i < este->times; i++) antes[i] = este->linhas[i];

    for (int32_t i = 0; i < rodada->total; i++) {
        int32_t rival = i ^ 1;
        if (rodada->times[i] != UVRIA_SEM_TIME_11 && rival < rodada->total)
            soma_jogo(este, rodada->times[i], rodada->gols[i], rodada->gols[rival], rodada->total);
    }
    rodada->grupos = este->grupos_no_inicio;
    for (int32_t g = 0, inicio = 0; g < rodada->grupos; inicio += rodada->times_por_grupo[g++])
        uvria_qsort(este->linhas + inicio, este->times_por_grupo[g], sizeof *este->linhas, uvria_QSortLeagueTable);

    for (int32_t g = 0; g < este->grupos; g++) {
        int32_t total = este->times_por_grupo[g];
        for (int32_t i = 0; i < total; i++) {
            int32_t era = 0;
            while (era < total && antes[era].time != este->linhas[i].time) era++;
            este->linhas[i].movimento = era == total || era == i ? 0 : era > i ? 1 : 2;
        }
    }
    if (antes) uvria_apaga_vetor(antes);
}
