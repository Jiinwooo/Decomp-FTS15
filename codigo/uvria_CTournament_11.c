/* Torneio da carreira: consultas (times, rodada, classificação, confronto e nome da fase). */
#include "uvria_CTournament_11.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CLeagueTable35IsTeamGuaranteedAtLeastThisPositionEiii) extern bool uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, int32_t lugar);
UVRIA_JOGO(_ZN12CLeagueTable29IsTeamUnableReachThisPositionEiii) extern bool uvria_CLeagueTable_IsTeamUnableReachThisPosition(const uvria_Classificacao_11 *este, int32_t time, int32_t jogos, int32_t lugar);
UVRIA_JOGO(_ZN20TTournamentRoundInfoC2Ehhb) extern uvria_Rodada_11 *uvria_TTournamentRoundInfo_cria(uvria_Rodada_11 *este, uint8_t times, uint8_t grupos, bool aloca);
UVRIA_JOGO(_ZN20TTournamentRoundInfoD1Ev) extern uvria_Rodada_11 *uvria_TTournamentRoundInfo_destroi(uvria_Rodada_11 *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason20GetSeasonSummaryInfoEv) extern const struct uvria_ResumoDaLiga_11 *uvria_CSeason_GetSeasonSummaryInfo(void);
UVRIA_JOGO(_ZN7CSeason21GetCurClubSeasonCountEv) extern int32_t uvria_CSeason_GetCurClubSeasonCount(void);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_11 uvria_MC_tTournamentHardCodedInfo[UVRIA_TORNEIOS_11];
UVRIA_JOGO(sTournamentRoundString) extern uvria_letra uvria_sTournamentRoundString[256];

struct uvria_ResumoDaLiga_11 { uint8_t lugar_esperado, desconhecido_1[0x19]; bool time_novo; };     /* TSeasonSummaryInfo */
UVRIA_LAYOUT_FIXO(struct uvria_ResumoDaLiga_11, time_novo, 0x1a);

static bool entre(int32_t id, int32_t primeiro, int32_t ultimo) { return id >= primeiro && id <= ultimo; }
static bool na_lista(const uint16_t *times, int32_t total, int32_t time)
{
    for (int32_t i = 0; i < total; i++) if (times[i] == time) return true;
    return false;
}
static int32_t jogos_na_liga(const uvria_Torneio_11 *este) { return este->id == 0x18 ? 34 : este->rodadas; }

/* _ZN11CTournament16GetPrevRoundInfoEv @003503cc */
uvria_Rodada_11 *uvria_CTournament_GetPrevRoundInfo(const uvria_Torneio_11 *este) { return este->anterior; }
/* _ZN11CTournament20GetPrevPrevRoundInfoEv @003504b8 */
uvria_RodadaBasica_11 *uvria_CTournament_GetPrevPrevRoundInfo(const uvria_Torneio_11 *este) { return este->penultima; }
/* _ZN11CTournament14GetLeagueTableEv @0035137c */
uvria_Classificacao_11 *uvria_CTournament_GetLeagueTable(const uvria_Torneio_11 *este) { return este->tabela; }
/* _ZN11CTournament8GetRulesEv @00351384 */
uvria_RegrasDoTorneio_11 *uvria_CTournament_GetRules(const uvria_Torneio_11 *este) { return este->regras; }
/* _ZN11CTournament5GetIDEv @00351410 */
int32_t uvria_CTournament_GetID(const uvria_Torneio_11 *este) { return este->id; }
/* _ZN11CTournament11GetCurRoundEv @00352360 */
int32_t uvria_CTournament_GetCurRound(const uvria_Torneio_11 *este) { return este->rodada; }
/* _ZN11CTournament12GetNumRoundsEv @003529fc */
int32_t uvria_CTournament_GetNumRounds(const uvria_Torneio_11 *este) { return este->rodadas; }
/* _ZN11CTournament10GetNumLegsEv @00352a04 */
int32_t uvria_CTournament_GetNumLegs(const uvria_Torneio_11 *este) { return este->turnos; }
/* _ZN11CTournament8GetStatsEv @00352ad4 */
uvria_NumerosDoTime_11 *uvria_CTournament_GetStats(const uvria_Torneio_11 *este) { return este->numeros; }
/* _ZN11CTournament6IsOverEv @00352b28 */
bool uvria_CTournament_IsOver(const uvria_Torneio_11 *este) { return este->rodada >= este->rodadas; }
/* _ZN11CTournament10HasStartedEv @00352dd4 */
bool uvria_CTournament_HasStarted(const uvria_Torneio_11 *este) { return este->rodada != 0; }
/* _ZN11CTournament16GetStartingTeamsERi @0035325c */
uint16_t *uvria_CTournament_GetStartingTeams(const uvria_Torneio_11 *este, int32_t *total) { *total = este->total; return este->times; }
/* _ZN11CTournament19GetNumStartingTeamsEv @0035326c */
int32_t uvria_CTournament_GetNumStartingTeams(const uvria_Torneio_11 *este) { return este->total; }
/* _ZN11CTournament20GetNumStartingGroupsEv @00353274 */
int32_t uvria_CTournament_GetNumStartingGroups(const uvria_Torneio_11 *este) { return este->grupos; }
/* _ZN11CTournament12DidUserEnterEv @0035344c */
bool uvria_CTournament_DidUserEnter(const uvria_Torneio_11 *este) { return este->usuario_entrou; }
/* _ZN11CTournament14GetUpdateStatsEv @00354594 */
bool uvria_CTournament_GetUpdateStats(const uvria_Torneio_11 *este) { return este->conta_numeros; }
/* _ZN11CTournament8IsLeagueEv @00354af4 */
bool uvria_CTournament_IsLeague(const uvria_Torneio_11 *este) { return este->liga; }

/* _ZN11CTournament19GetCurRoundNumTeamsEv @0035016c */
int32_t uvria_CTournament_GetCurRoundNumTeams(const uvria_Torneio_11 *este) { return este->liga ? este->total : este->atual->total; }

/* _ZN11CTournament35IsTeamGuaranteedAtLeastThisPositionEii @00352dfc
*/
bool uvria_CTournament_IsTeamGuaranteedAtLeastThisPosition(const uvria_Torneio_11 *este, int32_t time, int32_t lugar)
{
    return este->rodada && uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(este->tabela, time, jogos_na_liga(este), lugar);
}

/* _ZN11CTournament31IsTeamUnableToReachThisPositionEii @00352e3c
*/
bool uvria_CTournament_IsTeamUnableToReachThisPosition(const uvria_Torneio_11 *este, int32_t time, int32_t lugar)
{
    return este->rodada && uvria_CLeagueTable_IsTeamUnableReachThisPosition(este->tabela, time, jogos_na_liga(este), lugar);
}

/* _ZN11CTournament14HasRoundStringE13ETournamentID @00352408 : jogos únicos e torneios de fora da carreira não têm nome de fase
*/
bool uvria_CTournament_HasRoundString(int32_t torneio)
{
    return !(entre(torneio, 7, 9) || torneio == 0x1a || entre(torneio, 0x32, 0x36) || entre(torneio, 0x3b, 0x3e));
}

/* _ZN11CTournament12GetTeamStatsEi @00352318
*/
uvria_NumerosDoTime_11 *uvria_CTournament_GetTeamStats(const uvria_Torneio_11 *este, int32_t time)
{
    for (int32_t i = 0; i < este->total; i++) if (este->numeros[i].time == time) return este->numeros + i;
    return NULL;
}

/* _ZN11CTournament18IsTeamInTournamentEi @00352adc
*/
bool uvria_CTournament_IsTeamInTournament(const uvria_Torneio_11 *este, int32_t time)
{
    return na_lista(este->atual->times, este->atual->total, time);
}

/* _ZN11CTournament12DidTeamEnterEi @00353454
*/
bool uvria_CTournament_DidTeamEnter(const uvria_Torneio_11 *este, int32_t time) { return na_lista(este->times, este->total, time); }

/* _ZN11CTournament19GetStartingTeamsSetEv @00354aa4
*/
bool uvria_CTournament_GetStartingTeamsSet(const uvria_Torneio_11 *este)
{
    for (int32_t i = 0; i < este->total; i++) if (este->times[i] != UVRIA_SEM_TIME_11) return true;
    return false;
}

/* _ZN11CTournament12GetCupFinishEi @003533f4 : ECupFinish de quem saiu nessa rodada (1 = final… 5; 7 = antes disso)
*/
int32_t uvria_CTournament_GetCupFinish(const uvria_Torneio_11 *este, int32_t rodada)
{
    int32_t faltam = este->rodadas - rodada;
    return faltam >= 1 && faltam <= 5 ? faltam : 7;
}

/* _ZN11CTournament17HasTeamAlreadyWonEi @00351f60
*/
bool uvria_CTournament_HasTeamAlreadyWon(const uvria_Torneio_11 *este, int32_t time)
{
    if (este->liga) return uvria_CLeagueTable_IsTeamGuaranteedAtLeastThisPosition(este->tabela, time, jogos_na_liga(este), 0);
    return (este->atual->total == 1 ? este->atual->times[0] : UVRIA_SEM_TIME_11) == time;
}

/* _ZN11CTournament9GetWinnerEv @00352c9c : 0xffff = a copa não acabou; 0xfffe = a liga não acabou ou tem mais de um grupo
*/
int32_t uvria_CTournament_GetWinner(const uvria_Torneio_11 *este)
{
    if (!este->liga) return este->atual->total == 1 ? este->atual->times[0] : UVRIA_SEM_TIME_11;
    if (este->rodada < este->rodadas - 1 || este->atual->grupos != 1) return 0xfffe;
    return este->tabela->linhas[0].time;
}

/* _ZN11CTournament11GetRunnerUpEv @00352e7c : na liga que não acabou volta -2, e não 0xfffe como em GetWinner
*/
int32_t uvria_CTournament_GetRunnerUp(const uvria_Torneio_11 *este)
{
    if (!este->liga) return este->atual->total == 1 ? este->atual->times[1] : UVRIA_SEM_TIME_11;
    if (este->rodada < este->rodadas - 1 || este->atual->grupos != 1) return -2;
    return este->tabela->linhas[1].time;
}

/* _ZN11CTournament12GetTeamGroupEi @003532e4
*/
int32_t uvria_CTournament_GetTeamGroup(const uvria_Torneio_11 *este, int32_t time)
{
    const uvria_RodadaBasica_11 *atual = este->atual;
    for (int32_t g = 0, inicio = 0; g < atual->grupos; inicio += atual->times_por_grupo[g++])
        if (na_lista(atual->times + inicio, atual->times_por_grupo[g], time)) return g;
    return -1;
}

/* _ZN11CTournament16GetTeamLeaguePosEi @0035138c : o lugar dentro do grupo dele
*/
int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_Torneio_11 *este, int32_t time)
{
    if (!este->liga) return -1;
    const uvria_Classificacao_11 *tabela = este->tabela;
    for (int32_t g = 0, inicio = 0; g < tabela->grupos; inicio += tabela->times_por_grupo[g++])
        for (int32_t i = 0; i < tabela->times_por_grupo[g]; i++)
            if (tabela->linhas[inicio + i].time == time) return i;
    return -1;
}

/* _ZN11CTournament23GetTeamLeagueTableEntryEi @00353358
*/
uvria_Colocado_11 *uvria_CTournament_GetTeamLeagueTableEntry(const uvria_Torneio_11 *este, int32_t time)
{
    if (!na_lista(este->atual->times, este->atual->total, time) || !este->liga) return NULL;
    for (int32_t i = 0; i < este->tabela->times; i++) if (este->tabela->linhas[i].time == time) return este->tabela->linhas + i;
    return NULL;
}

/* _ZN11CTournament10DidTeamWinEi @00351418 : na liga com grupos, vale ser o primeiro de qualquer um
*/
bool uvria_CTournament_DidTeamWin(const uvria_Torneio_11 *este, int32_t time)
{
    if (!este->liga) return este->atual->total == 1 && este->atual->times[0] == time;
    if (este->rodada < este->rodadas - 1) return false;
    const uvria_Classificacao_11 *tabela = este->tabela;
    for (int32_t g = 0, inicio = 0; g < tabela->grupos; inicio += tabela->times_por_grupo[g++])
        if (tabela->linhas[inicio].time == time) return true;
    return false;
}

/* _ZN11CTournament22IsTeamAlreadyRelegatedEi @00352d00 : o tamanho que vale é o do grupo do usuário, e não o do time perguntado
 * guarda: o usuário fora da tabela lia antes da lista; aqui vale o primeiro grupo
*/
bool uvria_CTournament_IsTeamAlreadyRelegated(const uvria_Torneio_11 *este, int32_t time)
{
    if (!este->rodada || !este->regras->rebaixam) return false;
    const uvria_Classificacao_11 *tabela = este->tabela;
    int32_t usuario = uvria_CSeason_GetUserTeamID(), grupo = 0;
    for (int32_t g = 0, inicio = 0; g < tabela->grupos; inicio += tabela->times_por_grupo[g++])
        for (int32_t i = 0; i < tabela->times_por_grupo[g]; i++)
            if (tabela->linhas[inicio + i].time == usuario) { grupo = g; g = tabela->grupos - 1; break; }
    return uvria_CLeagueTable_IsTeamUnableReachThisPosition(tabela, time, jogos_na_liga(este), tabela->times_por_grupo[grupo] - este->regras->rebaixam);
}

/* _ZN11CTournament14GetRoundStringE13ETournamentIDibii @0035244c : "Quartas de final", "Fase de grupos", "Rodada 3"… O último parâmetro não é usado.
*/
const uvria_letra *uvria_CTournament_GetRoundString(int32_t torneio, int32_t total, bool curto, int32_t rodada, int32_t jogo)
{
    (void)jogo;
    uvria_letra *sai = uvria_sTournamentRoundString;
    if (!uvria_CTournament_HasRoundString(torneio)) { uvria_xsprintf(sai, uvria_FESU_GetTournamentName_id(torneio, false)); return sai; }
    if (uvria_MC_tTournamentHardCodedInfo[torneio].liga) { uvria_xsprintf(sai, uvria_FTSstring(0xa62), rodada + 1); return sai; }
    switch (torneio) {
    case 2: case 6: case 0x25: case 0x28: case 0x2a: case 0x2c: case 0x2e: case 0x2f:
        uvria_xsprintf(sai, uvria_FTSstring(0xc1));
        return sai;
    }
    if (total == 8) uvria_xsprintf(sai, uvria_FTSstring(curto ? 0xd5 : 0xf9));
    else if (total == 4) uvria_xsprintf(sai, uvria_FTSstring(curto ? 0xd6 : 0xfa));
    else if (total == 1 || total == 2) uvria_xsprintf(sai, uvria_FTSstring(curto ? 0xd4 : 0xd9));
    else {      /* estes começam depois da fase de grupos, que foi a rodada 1 */
        bool depois_dos_grupos = torneio == 3 || torneio == 0x26 || entre(torneio, 0x30, 0x31) || entre(torneio, 0x37, 0x3a);
        uvria_xsprintf(sai, uvria_FTSstring(curto ? 0x843 : 0x72e), rodada + (depois_dos_grupos ? 2 : 1));
    }
    return sai;
}

/* _ZN11CTournament17GetCurRoundStringEb @00352368
*/
const uvria_letra *uvria_CTournament_GetCurRoundString(const uvria_Torneio_11 *este, bool curto)
{
    if (uvria_CTournament_HasRoundString(este->id)) uvria_CTournament_GetRoundString(este->id, este->atual->total, curto, este->rodada, 0);
    else uvria_xsprintf(uvria_sTournamentRoundString, u"");
    return uvria_sTournamentRoundString;
}

/* _ZN11CTournament23GetRoundStringFromRoundEib @003527d4
*/
const uvria_letra *uvria_CTournament_GetRoundStringFromRound(const uvria_Torneio_11 *este, int32_t rodada, bool curto)
{
    int32_t times = este->total;
    for (int32_t i = 0; i < rodada; i++) times /= 2;
    if (uvria_CTournament_HasRoundString(este->id)) uvria_CTournament_GetRoundString(este->id, times, curto, rodada, 0);
    else uvria_xsprintf(uvria_sTournamentRoundString, u"");
    return uvria_sTournamentRoundString;
}

/* _ZN11CTournament27GetRoundStringFromCupFinishE10ECupFinishb @0035288c : fora da faixa, fica o texto que já estava lá
*/
const uvria_letra *uvria_CTournament_GetRoundStringFromCupFinish(const uvria_Torneio_11 *este, int32_t fase, bool curto)
{
    (void)curto;
    static const int16_t nomes[] = { 0xd9, 0x82d, 0xfa, 0xf9, 0x824, 0x827 };   /* campeão, vice, semifinal, quartas… */
    if (!uvria_CTournament_HasRoundString(este->id)) uvria_xsprintf(uvria_sTournamentRoundString, u"");
    else if (entre(fase, 0, 5)) uvria_xsprintf(uvria_sTournamentRoundString, uvria_FTSstring(nomes[fase]));
    return uvria_sTournamentRoundString;
}

/* _ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic @00350078 : na liga, os times saem na ordem dos jogos (0xffff = folga)
*/
void uvria_CTournament_GetCurRoundInfo(const uvria_Torneio_11 *este, uvria_RodadaBasica_11 *sai)
{
    const uvria_RodadaBasica_11 *atual = este->atual;
    sai->total = atual->total;
    sai->grupos = atual->grupos;
    for (int32_t i = 0; i < sai->total; i++) {
        uint8_t lugar = este->liga ? este->jogos[este->rodada].lugares[i] : (uint8_t)i;
        sai->times[i] = este->liga && lugar == 0xff ? UVRIA_SEM_TIME_11 : atual->times[lugar];
    }
    for (int32_t g = 0; g < atual->grupos; g++) sai->times_por_grupo[g] = atual->times_por_grupo[g];
}

/* _ZN11CTournament12GetRoundInfoEiR20TTournamentRoundInfo @00350190 : a rodada pedida, com placar se for copa (só guarda as três últimas)
 * Defeito original: a rodada anterior sai copiada por cima, com as mesmas listas do torneio; quem destruir `sai` depois apaga as dele.
*/
void uvria_CTournament_GetRoundInfo(const uvria_Torneio_11 *este, int32_t rodada, uvria_Rodada_11 *sai)
{
    const uvria_RodadaBasica_11 *atual = este->atual, *copia = NULL;
    sai->total = atual->total;
    sai->grupos = atual->grupos;
    if (este->liga) {
        for (int32_t i = 0; i < sai->total; i++) {
            uint8_t lugar = este->jogos[rodada].lugares[i];
            sai->times[i] = lugar == 0xff ? 0xfffe : atual->times[lugar];
        }
    } else if (rodada == este->rodada) copia = atual;
    else if (rodada == este->rodada - 1) *sai = *este->anterior;
    else if (rodada == este->rodada - 2) copia = este->penultima;
    if (copia) {
        sai->total = copia->total;
        sai->grupos = copia->grupos;
        for (int32_t i = 0; i < sai->total; i++) { sai->times[i] = copia->times[i]; sai->gols[i] = copia->gols[i]; }
        for (int32_t g = 0; g < sai->grupos; g++) sai->times_por_grupo[g] = copia->times_por_grupo[g];
    }
    for (int32_t g = 0; g < atual->grupos; g++) sai->times_por_grupo[g] = atual->times_por_grupo[g];
}

/* _ZN11CTournament14GetTeamFixtureEiibRiS0_ @003534a0 : com quem o time joga na rodada; -2 e falso = folga (total ímpar, último da lista)
*/
bool uvria_CTournament_GetTeamFixture(const uvria_Torneio_11 *este, int32_t rodada, int32_t time, bool volta, int32_t *casa, int32_t *fora)
{
    uvria_Rodada_11 jogos;
    bool joga = false;
    uvria_TTournamentRoundInfo_cria(&jogos, este->total, (uint8_t)uvria_MC_tTournamentHardCodedInfo[este->id].grupos, true);
    uvria_CTournament_GetRoundInfo(este, rodada, &jogos);
    for (int32_t i = 0; i < jogos.total; i++) {
        if (jogos.times[i] != time) continue;
        if ((jogos.total & 1) && i == jogos.total - 1) { *casa = time; *fora = -2; break; }
        int32_t outro = jogos.times[i ^ 1];
        bool em_casa = !(i & 1) != volta;
        *casa = em_casa ? time : outro;
        *fora = em_casa ? outro : time;
        joga = true;
        break;
    }
    uvria_TTournamentRoundInfo_destroi(&jogos);
    return joga;
}

/* _ZN11CTournament15GetNumGamesLeftEiRiS0_ @00354180
*/
void uvria_CTournament_GetNumGamesLeft(const uvria_Torneio_11 *este, int32_t time, int32_t *em_casa, int32_t *como_visitante)
{
    *como_visitante = 0;
    *em_casa = 0;
    for (int32_t r = este->rodada; r < este->rodadas; r++) {
        int32_t casa = -2, fora = -2;
        if (!uvria_CTournament_GetTeamFixture(este, r, time, false, &casa, &fora)) continue;
        if (casa == time) ++*em_casa; else ++*como_visitante;
    }
}

static void cria_rodada(const uvria_Torneio_11 *este, uvria_RodadaBasica_11 *rodada)
{
    rodada->cabem_times = rodada->total = este->total;
    rodada->cabem_grupos = rodada->grupos = este->grupos;
    rodada->times = uvria_novo_vetor(este->total * sizeof *rodada->times, 0, 0);
    rodada->gols = uvria_novo_vetor(este->total, 0, 0);
    rodada->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    uvria_CTournament_GetCurRoundInfo(este, rodada);
}
static void destroi_rodada(uvria_RodadaBasica_11 *rodada)
{
    if (rodada->times) uvria_apaga_vetor(rodada->times);
    if (rodada->gols) uvria_apaga_vetor(rodada->gols);
    if (rodada->times_por_grupo) uvria_apaga_vetor(rodada->times_por_grupo);
}

/* _ZN11CTournament17GetCurTeamFixtureEiRiS0_ @00352b40
 * guarda: na folga, o adversário podia ser lido depois do fim da lista
*/
bool uvria_CTournament_GetCurTeamFixture(const uvria_Torneio_11 *este, int32_t time, int32_t *casa, int32_t *fora)
{
    uvria_RodadaBasica_11 rodada;
    bool joga = false;
    cria_rodada(este, &rodada);
    for (int32_t i = 0; i < rodada.total; i++) {
        if (rodada.times[i] != time) continue;
        if (i & 1) { *casa = rodada.times[i - 1]; *fora = time; }
        else { *casa = time; *fora = i + 1 < este->total ? rodada.times[i + 1] : UVRIA_SEM_TIME_11; }
        joga = !(rodada.total & 1) || i != rodada.total - 1;
        break;
    }
    destroi_rodada(&rodada);
    return joga;
}

/* _ZN11CTournament22GetCurRoundTeamFixtureEiR21TSeasonMatchScoreInfo @0035422c
*/
bool uvria_CTournament_GetCurRoundTeamFixture(const uvria_Torneio_11 *este, int32_t time, uvria_Confronto_11 *jogo)
{
    if (!na_lista(este->atual->times, este->atual->total, time)) return false;
    uvria_RodadaBasica_11 rodada;
    bool joga = false;
    cria_rodada(este, &rodada);
    jogo->casa = jogo->fora = -2;
    for (int32_t i = 0; i < rodada.total; i++) {
        if (rodada.times[i] != time) continue;
        if (!(i & 1) && i >= este->atual->total - 1) break;
        jogo->casa = (int16_t)rodada.times[i & ~1];
        jogo->fora = (int16_t)rodada.times[i | 1];
        joga = true;
        break;
    }
    destroi_rodada(&rodada);
    return joga;
}

static bool liga_nacional(int32_t id)
{
    return id == 0 || id == 4 || id == 0x1c || entre(id, 0x1e, 0x23) || (entre(id, 10, 0x18) && !(id & 1));
}

/* _ZN11CTournament26GetTeamExpectedFinishIndexEi @0035459c : o lugar do time se todos jogarem o que a nota diz (-1 = não está)
 * guarda: time fora da rodada lia antes das listas de grupos; e a procura passava do fim do grupo na pilha
*/
int32_t uvria_CTournament_GetTeamExpectedFinishIndex(const uvria_Torneio_11 *este, int32_t time)
{
    int32_t lista[UVRIA_TIMES_NO_TORNEIO_11], quantos = 0;
    const struct uvria_ResumoDaLiga_11 *resumo = uvria_CSeason_GetSeasonSummaryInfo();
    if (liga_nacional(este->id)) {
        if (uvria_CSeason_GetCurClubSeasonCount() > 0 && !resumo->time_novo) return resumo->lugar_esperado;
        int32_t grupo = uvria_CTournament_GetTeamGroup(este, time), inicio = 0;
        if (grupo < 0) return -1;
        for (int32_t g = 0; g < grupo; g++) inicio += este->tabela->times_por_grupo[g];
        for (; quantos < este->tabela->times_por_grupo[grupo] && quantos < UVRIA_TIMES_NO_TORNEIO_11; quantos++) lista[quantos] = este->tabela->linhas[inicio + quantos].time;
    } else for (; quantos < este->total && quantos < UVRIA_TIMES_NO_TORNEIO_11; quantos++) lista[quantos] = este->times[quantos];
    uvria_MCU_InsertionSortTeamRating(lista, quantos, uvria_CDataBase_GetTeamRating);
    for (int32_t i = 0; i < este->total && i < quantos; i++) if (lista[i] == time) return i;
    return -1;
}

/* _ZN11CTournament25SetupRemainingSPLFixturesEv @0035327c : a segunda fase da liga escocesa: a classificação vira a ordem dos jogos, em dois grupos
*/
void uvria_CTournament_SetupRemainingSPLFixtures(uvria_Torneio_11 *este)
{
    for (int32_t i = 0; i < este->atual->total; i++) este->atual->times[i] = este->tabela->linhas[i].time;
    este->tabela->grupos_no_inicio = 2;
}
