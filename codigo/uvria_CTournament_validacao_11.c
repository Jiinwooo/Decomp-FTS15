/* Torneio da carreira: conserta o save estragado (times que faltam ou repetem, tabela de jogos e classificação). */
#include "uvria_CTournament_11.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CLeagueTable4InitEhhPtPh) extern void uvria_CLeagueTable_Init(uvria_Classificacao_11 *este, uint8_t times, uint8_t grupos, const uint16_t *ids, const uint8_t *times_por_grupo);
UVRIA_JOGO(_ZN11CTournament29GenerateRoundRobinFixtureListEv) extern void uvria_CTournament_GenerateRoundRobinFixtureList(uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN11CTournament13ValidateStatsEb) extern void uvria_CTournament_ValidateStats(uvria_Torneio_11 *este, bool forca);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason14GetGameVersionEv) extern uint32_t uvria_CSeason_GetGameVersion(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_Torneio_11 *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_11 uvria_MC_tTournamentHardCodedInfo[UVRIA_TORNEIOS_11];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_11 uvria_MC_tTournamentGeneratedInfo[UVRIA_TORNEIOS_11];
enum { UVRIA_TIMES_MLS_2014_11 = 20, UVRIA_RODADAS_MLS_2014_11 = 37 };
UVRIA_JOGO(MC_iFixtureListMLS_2014) extern const uint8_t uvria_MC_iFixtureListMLS_2014[UVRIA_RODADAS_MLS_2014_11][UVRIA_TIMES_MLS_2014_11];

enum { UVRIA_AVISO_TIMES_11 = 0x68, UVRIA_AVISO_TABELA_11 = 0x6f, UVRIA_AVISO_TABELA_NOVA_11, UVRIA_AVISO_JOGOS_11 };

static bool na_lista(const uint16_t *times, int32_t total, int32_t time)
{
    for (int32_t i = 0; i < total; i++) if (times[i] == time) return true;
    return false;
}

static void avisa(int32_t evento, int32_t torneio)
{
    uvria_letra texto[256];
    uvria_xsprintf_c(texto, "Tournament ID = %i", torneio);
    uvria_FootballAnalytics_LogEvent_valor(evento, false, texto, uvria_aEvents[evento]);
}

static bool pode_entrar(const uvria_RodadaBasica_11 *atual, uint16_t time) { return !na_lista(atual->times, atual->total, time) && time != UVRIA_SEM_TIME_11; }

static void entra(uvria_Torneio_11 *este, int32_t lugar, int32_t time)
{
    uvria_letra texto[256];
    este->atual->times[lugar] = (uint16_t)time;
    uvria_xsprintf(texto, u"Tournament ID = %i", este->id);
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_AVISO_TIMES_11, false, texto, uvria_aEvents[UVRIA_AVISO_TIMES_11]);
}

/* o melhor da liga nacional que ainda não está aqui */
static void entra_da_liga(uvria_Torneio_11 *este, int32_t lugar)
{
    const uvria_Torneio_11 *liga = uvria_CSeason_GetSpecificTournament(0);
    int32_t times[UVRIA_TIMES_NO_TORNEIO_11], total = liga->total;
    for (int32_t i = 0; i < total; i++) times[i] = liga->times[i];
    uvria_MCU_InsertionSortTeamRating(times, total, uvria_CDataBase_GetTeamRating);
    for (int32_t i = 0; i < total; i++)
        if (pode_entrar(este->atual, (uint16_t)times[i]) && times[i] != uvria_CSeason_GetUserTeamID()) { entra(este, lugar, times[i]); return; }
}

/* na decisão entre dois países, um reserva de liga diferente da do outro finalista */
static void entra_de_outra_liga(uvria_Torneio_11 *este, int32_t lugar)
{
    const uint16_t *reservas = uvria_MC_tTournamentGeneratedInfo[este->id].reservas;

    for (int32_t i = 0; i < UVRIA_RESERVAS_11; i++) {
        int8_t liga = -1;
        bool livre = pode_entrar(este->atual, reservas[i]);
        if (uvria_CDataBase_IsTeamIDValid(1 - lugar) && lugar <= 1) liga = uvria_CDataBase_GetTeamByID(este->atual->times[1 - lugar])->liga;
        const uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(reservas[i]);
        if (livre && liga != time->liga && reservas[i] != uvria_CSeason_GetUserTeamID()) { entra(este, lugar, reservas[i]); break; }
    }
}

/* _ZN11CTournament13ValidateTeamsEb @0034e878
 * Defeitos originais: na decisão (8) confere se o lugar, e não o time, é um id válido; e depois do reserva de outra liga entra ainda um reserva qualquer por cima dele.
 * guarda: a decisão com mais de dois times lia antes da lista
*/
void uvria_CTournament_ValidateTeams(uvria_Torneio_11 *este, bool forca)
{
    const uvria_RodadaBasica_11 *atual = este->atual;
    int32_t faltam = 0;
    bool mudou = false;
    (void)forca;
    for (int32_t i = 0; i < atual->total; i++) faltam += atual->times[i] == UVRIA_SEM_TIME_11;
    if (faltam == atual->total) return;
    for (int32_t i = 0; i < atual->total; i++) {
        int32_t vezes = 0;
        for (int32_t j = 0; j < atual->total; j++) vezes += atual->times[j] == atual->times[i];
        if (atual->times[i] != UVRIA_SEM_TIME_11 && vezes < 2) continue;
        mudou = true;
        if (este->id == 7) { entra_da_liga(este, i); continue; }
        if (este->id == 8) entra_de_outra_liga(este, i);
        const uint16_t *reservas = uvria_MC_tTournamentGeneratedInfo[este->id].reservas;
        for (int32_t r = 0; r < UVRIA_RESERVAS_11; r++)
            if (pode_entrar(atual, reservas[r]) && reservas[r] != uvria_CSeason_GetUserTeamID()) { entra(este, i, reservas[r]); break; }
    }
    if (mudou && !este->rodada) memcpy(este->times, atual->times, atual->total * sizeof *atual->times);
}

static bool tabela_absurda(const uvria_Classificacao_11 *tabela)
{
    if (tabela->times > UVRIA_TIMES_NO_TORNEIO_11 || tabela->grupos > UVRIA_GRUPOS_NO_TORNEIO_11 || tabela->grupos_no_inicio > UVRIA_GRUPOS_NO_TORNEIO_11) return true;
    for (int32_t g = 0; g < tabela->grupos; g++) if (tabela->times_por_grupo[g] > UVRIA_TIMES_NO_TORNEIO_11) return true;
    return false;
}

/* _ZN11CTournament19ValidateLeagueTableEv @00354e48
 * Defeitos originais: compara a tabela com ela mesma, e não com os times do torneio; o time que falta entra no próprio lugar, e não na linha vaga.
*/
void uvria_CTournament_ValidateLeagueTable(uvria_Torneio_11 *este)
{
    uvria_Classificacao_11 *tabela = este->tabela;
    if (tabela_absurda(tabela)) {
        const uvria_RodadaBasica_11 *atual = este->atual;
        if (tabela->linhas) { uvria_apaga_vetor(tabela->linhas); tabela->linhas = NULL; }
        if (tabela->times_por_grupo) uvria_apaga_vetor(tabela->times_por_grupo);
        uvria_apaga(tabela);
        tabela = uvria_novo(sizeof *tabela, 0, 0);
        tabela->linhas = NULL;
        tabela->times_por_grupo = NULL;
        este->tabela = tabela;
        uvria_CLeagueTable_Init(tabela, atual->total, atual->grupos, atual->times, atual->times_por_grupo);
        avisa(UVRIA_AVISO_TABELA_NOVA_11, este->id);
        return;
    }
    uvria_Colocado_11 *linhas = tabela->linhas;
    bool mudou = false;
    for (int32_t i = 0; i < este->total; i++) {
        bool achou = false;
        for (int32_t j = 0; j < tabela->times && !achou; j++) achou = linhas[j].time == linhas[i].time;
        if (!achou) { linhas[i].time = UVRIA_SEM_TIME_11; mudou = true; }
    }
    for (int32_t i = 0; i < este->total; i++) {
        uint16_t time = linhas[i].time;
        for (int32_t j = 0, vezes = 0; j < este->total; j++)
            if (linhas[j].time != UVRIA_SEM_TIME_11 && linhas[j].time == time && vezes++ > 0) { linhas[j].time = UVRIA_SEM_TIME_11; mudou = true; }
    }
    for (int32_t i = 0; i < este->total; i++) {
        bool achou = false, vaga = false;
        for (int32_t j = 0; j < este->total; j++) { achou |= linhas[j].time == este->times[i]; vaga |= linhas[j].time == UVRIA_SEM_TIME_11; }
        if (achou || !vaga) continue;
        memset(linhas + i, 0, sizeof *linhas);
        linhas[i].time = este->times[i];
        mudou = true;
    }
    if (mudou) avisa(UVRIA_AVISO_TABELA_11, este->id);
}

static bool jogos_certos(const uvria_Torneio_11 *este)
{
    for (int32_t r = 0; r <= este->rodadas; r++)
        for (int32_t i = 0; i < este->total; i++) if (este->jogos[r].lugares[i] >= este->total) return false;
    return true;
}

/* _ZN11CTournament19ValidateFixtureListEv @00354afc : a MLS de saves até a versão 2020 usa a tabela de 2014
*/
void uvria_CTournament_ValidateFixtureList(uvria_Torneio_11 *este)
{
    if (!este->liga || jogos_certos(este)) return;
    for (int32_t r = 0; r <= este->rodadas; r++)
        if (este->jogos[r].lugares) { uvria_apaga_vetor(este->jogos[r].lugares); este->jogos[r].lugares = NULL; }
    if (este->jogos) uvria_apaga_vetor(este->jogos);
    este->jogos = NULL;
    int32_t pares = este->atual->total + (este->atual->total & 1);
    este->jogos = uvria_novo_vetor((este->rodadas + 1u) * sizeof *este->jogos, 0, 0);
    bool pronta = este->id == 0x14 || este->id == 0x18 || este->id == 0x27;
    for (int32_t r = 0; r <= este->rodadas; r++) {
        int32_t linha = r == este->rodadas ? 0 : r;
        este->jogos[r].lugares = uvria_novo_vetor(pares, 0, 0);
        if (!pronta) continue;
        if (este->id == 0x18 && uvria_CSeason_GetGameVersion() <= 2020) memcpy(este->jogos[r].lugares, uvria_MC_iFixtureListMLS_2014[linha], pares);
        else memcpy(este->jogos[r].lugares, uvria_MC_tTournamentHardCodedInfo[este->id].jogos + linha * pares, pares);
    }
    if (!pronta) uvria_CTournament_GenerateRoundRobinFixtureList(este);
    avisa(UVRIA_AVISO_JOGOS_11, este->id);
}

/* _ZN11CTournament8ValidateEb @00355198 */
void uvria_CTournament_Validate(uvria_Torneio_11 *este, bool forca)
{
    uvria_CTournament_ValidateTeams(este, false);
    if (este->liga) {
        uvria_CTournament_ValidateLeagueTable(este);
        uvria_CTournament_ValidateFixtureList(este);
    }
    if (este->conta_numeros) uvria_CTournament_ValidateStats(este, forca);
}
