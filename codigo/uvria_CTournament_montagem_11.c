/* Torneio da carreira: criação, times que entram, sorteio, tabela de jogos, gravação e destruição. */
#include "uvria_disco.h"
#include "uvria_CTournament_11.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN12CLeagueTable4InitEhhPtPh) extern void uvria_CLeagueTable_Init(uvria_Classificacao_11 *este, uint8_t times, uint8_t grupos, const uint16_t *ids, const uint8_t *times_por_grupo);
UVRIA_JOGO(_ZN20TTournamentRoundInfoC2Ehhb) extern uvria_Rodada_11 *uvria_TTournamentRoundInfo_cria(uvria_Rodada_11 *este, uint8_t times, uint8_t grupos, bool aloca);
UVRIA_JOGO(_ZN20TTournamentRoundInfoD1Ev) extern uvria_Rodada_11 *uvria_TTournamentRoundInfo_destroi(uvria_Rodada_11 *este);
UVRIA_JOGO(_ZN20TTournamentRoundInfo4SaveEP8CXGSFile) extern bool uvria_TTournamentRoundInfo_Save(uvria_Rodada_11 *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN20TTournamentRoundInfo4LoadEP8CXGSFile) extern bool uvria_TTournamentRoundInfo_Load(uvria_Rodada_11 *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CTournament13ValidateTeamsEb) extern void uvria_CTournament_ValidateTeams(uvria_Torneio_11 *este, bool forca);
UVRIA_JOGO(_ZN11CTournament9InitStatsEv) extern void uvria_CTournament_InitStats(uvria_Torneio_11 *este);
UVRIA_JOGO(_ZN7CSeason7GetSeedEv) extern int32_t uvria_CSeason_GetSeed(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase23AreLeaguesInSameCountryE7ELeagueS0_) extern bool uvria_CDataBase_AreLeaguesInSameCountry(int32_t a, int32_t b);
UVRIA_JOGO(_Z27MCU_InsertionSortTeamRatingPiiPFiiE) extern void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_11 uvria_MC_tTournamentHardCodedInfo[UVRIA_TORNEIOS_11];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_11 uvria_MC_tTournamentGeneratedInfo[UVRIA_TORNEIOS_11];

void uvria_CTournament_GenerateRoundRobinFixtureList(uvria_Torneio_11 *este);

static bool na_lista(const uint16_t *times, int32_t total, int32_t time)
{
    for (int32_t i = 0; i < total; i++) if (times[i] == time) return true;
    return false;
}
static void troca(uint16_t *a, uint16_t *b) { uint16_t antes = *a; *a = *b; *b = antes; }

/* _ZN11CTournamentC1Ev @0034d56c */
uvria_Torneio_11 *uvria_CTournament_cria_vazio(uvria_Torneio_11 *este)
{
    memset(este, 0, sizeof *este);
    return este;
}

/* _ZN11CTournament14ForceTeamEnterEib @0034da0c : põe o time no lugar do mais fraco, ou tira e chama um reserva
 * guarda: lista vazia, ou todos com nota 100 ou mais, escrevia antes da lista
*/
void uvria_CTournament_ForceTeamEnter(uvria_Torneio_11 *este, int32_t time, bool entra)
{
    uvria_RodadaBasica_11 *atual = este->atual;
    int32_t lugar = -1;
    for (int32_t i = 0; i < atual->total; i++) if (atual->times[i] == time) lugar = i;
    if (entra && lugar < 0) {
        for (int32_t i = 0, menor = 100; i < atual->total; i++) {
            int32_t nota = uvria_CDataBase_GetTeamRating(atual->times[i]);
            if (nota < menor) { menor = nota; lugar = i; }
        }
        if (lugar >= 0) atual->times[lugar] = (uint16_t)time;
    } else if (!entra && lugar >= 0) {
        const uvria_TorneioGerado_11 *gerado = uvria_MC_tTournamentGeneratedInfo + este->id;
        for (int32_t i = 0; i < UVRIA_RESERVAS_11; i++) {
            uint16_t reserva = gerado->reservas[i];
            if (na_lista(atual->times, atual->total, reserva) || reserva == UVRIA_SEM_TIME_11 || reserva == uvria_CSeason_GetUserTeamID()) continue;
            atual->times[lugar] = reserva;
            break;
        }
    }
    memcpy(este->times, atual->times, este->total * sizeof *este->times);
}

/* _ZN11CTournament22RandomiseStartingTeamsEv @0034dc48 : sorteio. Com grupos, primeiro espalha os mais fortes e depois troca lugares iguais entre eles
*/
void uvria_CTournament_RandomiseStartingTeams(uvria_Torneio_11 *este)
{
    uvria_RodadaBasica_11 *atual = este->atual;
    uvria_XSYS_RandomSetSeed(uvria_CSeason_GetSeed());
    if (!uvria_MC_tTournamentHardCodedInfo[este->id].sorteia || na_lista(atual->times, este->total, UVRIA_SEM_TIME_11)) return;
    if (este->grupos < 2) {
        for (int32_t i = 0; i < atual->total; i++) troca(atual->times + i, atual->times + uvria_XSYS_Random(atual->total));
        return;
    }
    int32_t *lista = uvria_novo_vetor(este->total * sizeof *lista, 0, 0);
    for (int32_t i = 0; i < este->total; i++) lista[i] = atual->times[i];
    uvria_MCU_InsertionSortTeamRating(lista, atual->total, uvria_CDataBase_GetTeamRating);
    for (int32_t g = 0, inicio = 0; g < atual->grupos; inicio += atual->times_por_grupo[g++])
        for (int32_t i = 0; i < atual->times_por_grupo[g]; i++) atual->times[inicio + i] = (uint16_t)lista[atual->grupos * i + g];
    if (lista) uvria_apaga_vetor(lista);
    for (int32_t i = 0; i < atual->total; i++) {
        int32_t lugares[UVRIA_GRUPOS_NO_TORNEIO_11], lugar = i < atual->times_por_grupo[0] ? i : i % atual->times_por_grupo[0];
        for (int32_t g = 0; g < atual->grupos && g < UVRIA_GRUPOS_NO_TORNEIO_11; lugar += atual->times_por_grupo[g++]) lugares[g] = lugar;
        troca(atual->times + i, atual->times + lugares[uvria_XSYS_Random(atual->grupos)]);
    }
}

static int8_t liga_do_lugar(const uvria_Torneio_11 *este, int32_t lugar) { return uvria_CDataBase_GetTeamByID(este->atual->times[lugar])->liga; }

/* times "lugar" (da liga "liga", no grupo g) e o de mesmo lugar em outro grupo trocam, se nenhum dos dois grupos ficar com ligas repetidas */
static bool separa(uvria_Torneio_11 *este, int32_t g, int32_t j, int32_t n, int8_t repetida, int8_t liga)
{
    for (int32_t outro = este->atual->grupos - 1; outro >= 0; outro--) {
        if (outro == g) continue;
        int8_t la = liga_do_lugar(este, outro * n + j);
        bool serve = !uvria_CDataBase_AreLeaguesInSameCountry(liga, la) && liga != la;
        for (int32_t k = g * n; k < g * n + n; k++) serve &= liga_do_lugar(este, k) != la;
        for (int32_t k = outro * n; k < outro * n + n; k++) serve &= liga_do_lugar(este, k) != repetida;
        if (!serve) continue;
        uvria_CDataBase_GetTeamByID(este->atual->times[outro * n + j]);     /* sobra da original: o resultado não é usado */
        troca(este->atual->times + outro * n + j, este->atual->times + g * n + j);
        return true;
    }
    return false;
}

/* _ZN11CTournament22ApplyStartingTeamRulesEv @0034df70 : nos torneios 2 e 6, times do mesmo país não caem no mesmo grupo (até 6 passadas)
*/
void uvria_CTournament_ApplyStartingTeamRules(uvria_Torneio_11 *este)
{
    if (na_lista(este->atual->times, este->total, UVRIA_SEM_TIME_11) || (este->id != 2 && este->id != 6)) return;
    int32_t n = este->atual->times_por_grupo[0];
    bool mudou = true;
    for (int32_t passada = 0; passada < 6 && mudou; passada++) {
        mudou = false;
        for (int32_t g = 0; g < este->grupos; g++)
            for (int32_t i = 0; i < n; i++) {
                int8_t liga = liga_do_lugar(este, g * n + i);
                for (int32_t j = i + 1; j < n; j++) {
                    int8_t outra = liga_do_lugar(este, g * n + j);
                    bool repete = uvria_CDataBase_AreLeaguesInSameCountry(outra, liga) || outra == liga;
                    if (repete && separa(este, g, j, n, liga, outra)) mudou = true;
                }
            }
    }
}

static void comeca_tabela(uvria_Torneio_11 *este)
{
    const uvria_RodadaBasica_11 *atual = este->atual;
    uvria_CLeagueTable_Init(este->tabela, atual->total, atual->grupos, atual->times, atual->times_por_grupo);
}

/* _ZN11CTournament5ResetEv @00354974 : começa de novo com os mesmos times
*/
void uvria_CTournament_Reset(uvria_Torneio_11 *este)
{
    este->rodada = 0;
    este->atual->grupos = este->grupos;
    este->atual->total = este->total;
    if (este->times) memcpy(este->atual->times, este->times, este->total * sizeof *este->times);
    if (este->times_por_grupo) memcpy(este->atual->times_por_grupo, este->times_por_grupo, este->grupos);
    uvria_CTournament_RandomiseStartingTeams(este);
    uvria_CTournament_ApplyStartingTeamRules(este);
    uvria_CTournament_ValidateTeams(este, false);
    if (este->liga) comeca_tabela(este);
    uvria_CTournament_InitStats(este);
    este->avisou_titulo = false;
}

/* _ZN11CTournament16SetStartingTeamsEPthibP19TTournamentTeamStathb @0034ff0c : entram estes times, com os números que trazem
*/
void uvria_CTournament_SetStartingTeams(uvria_Torneio_11 *este, const uint16_t *times, uint8_t total, int32_t usuario, bool entrou, const uvria_NumerosDoTime_11 *numeros, uint8_t total_numeros, bool sorteado)
{
    (void)total;
    memcpy(este->times, times, este->atual->total * sizeof *times);
    memcpy(este->atual->times, times, este->atual->total * sizeof *times);
    este->rodada = 0;
    este->usuario_entrou = entrou;
    uvria_CTournament_ForceTeamEnter(este, usuario, entrou);
    if (!sorteado) uvria_CTournament_RandomiseStartingTeams(este);
    uvria_CTournament_ApplyStartingTeamRules(este);
    if (este->liga) comeca_tabela(este);
    uvria_CTournament_ValidateTeams(este, false);
    uvria_CTournament_InitStats(este);
    if (!este->conta_numeros || !numeros) return;
    for (int32_t i = 0; i < total_numeros; i++)
        for (int32_t j = 0; j < este->total; j++)
            if (numeros[i].time != UVRIA_SEM_TIME_11 && este->numeros[j].time == numeros[i].time) este->numeros[j] = numeros[i];
}

static uvria_RodadaBasica_11 *cria_basica(uint8_t times, uint8_t grupos)
{
    uvria_RodadaBasica_11 *nova = uvria_novo(sizeof *nova, 0, 0);
    nova->cabem_times = nova->total = times;
    nova->cabem_grupos = nova->grupos = grupos;
    nova->times = uvria_novo_vetor(nova->total * sizeof *nova->times, 0, 0);
    nova->gols = uvria_novo_vetor(nova->total, 0, 0);
    nova->times_por_grupo = uvria_novo_vetor(nova->grupos, 0, 0);
    return nova;
}

/* estes três têm a tabela de jogos pronta; os outros montam a deles */
static bool jogos_prontos(int32_t id) { return id == 0x14 || id == 0x18 || id == 0x27; }

static uvria_Classificacao_11 *cria_classificacao(void)
{
    uvria_Classificacao_11 *nova = uvria_novo(sizeof *nova, 0, 0);
    nova->linhas = NULL;
    nova->times_por_grupo = NULL;
    return nova;
}

static void cria_rodadas_anteriores(uvria_Torneio_11 *este)
{
    este->anterior = uvria_TTournamentRoundInfo_cria(uvria_novo(sizeof *este->anterior, 0, 0), este->total, este->grupos, true);
    este->penultima = este->id == 3 || este->id == 0x31 ? cria_basica(este->total, este->grupos) : NULL;
}

static void cria_jogos(uvria_Torneio_11 *este, const uvria_TorneioFixo_11 *fixo)
{
    int32_t pares = este->atual->total + (este->atual->total & 1);
    este->jogos = uvria_novo_vetor((este->rodadas + 1u) * sizeof *este->jogos, 0, 0);
    for (int32_t r = 0; r <= este->rodadas; r++) {
        este->jogos[r].lugares = uvria_novo_vetor(pares, 0, 0);
        if (jogos_prontos(este->id)) memcpy(este->jogos[r].lugares, fixo->jogos + (r == este->rodadas ? 0 : r * pares), pares);
    }
    if (!jogos_prontos(este->id)) uvria_CTournament_GenerateRoundRobinFixtureList(este);
    este->regras = uvria_novo(sizeof *este->regras, 0, 0);
    *este->regras = fixo->regras;
}

/* _ZN11CTournamentC1Eb13ETournamentIDibbb @0034d5a0
*/
uvria_Torneio_11 *uvria_CTournament_cria(uvria_Torneio_11 *este, bool liga, int32_t id, int32_t usuario, bool entrou, bool conta_numeros, bool sorteia)
{
    memset(este, 0, sizeof *este);
    if (id == -1) return este;
    const uvria_TorneioFixo_11 *fixo = uvria_MC_tTournamentHardCodedInfo + id;
    const uvria_TorneioGerado_11 *gerado = uvria_MC_tTournamentGeneratedInfo + id;
    este->liga = liga;
    este->id = id;
    este->conta_numeros = conta_numeros;
    este->usuario_entrou = entrou;
    este->rodada = 0;
    este->rodadas = (uint8_t)gerado->rodadas;
    este->turnos = (uint8_t)fixo->turnos;
    este->total = (uint8_t)gerado->total;
    este->grupos = (uint8_t)fixo->grupos;
    este->times = uvria_novo_vetor(este->total * sizeof *este->times, 0, 0);
    memcpy(este->times, gerado->times, este->total * sizeof *este->times);
    este->atual = cria_basica(este->total, este->grupos);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    for (int32_t g = 0; g < este->atual->grupos; g++) este->atual->times_por_grupo[g] = este->times_por_grupo[g] = (uint8_t)gerado->times_por_grupo[g];
    memcpy(este->atual->times, gerado->times, este->atual->total * sizeof *este->times);
    uvria_CTournament_ForceTeamEnter(este, usuario, entrou);
    if (sorteia) {
        uvria_CTournament_RandomiseStartingTeams(este);
        uvria_CTournament_ApplyStartingTeamRules(este);
    }
    if (este->liga) {
        este->tabela = cria_classificacao();
        comeca_tabela(este);
    }
    cria_rodadas_anteriores(este);
    if (este->liga) cria_jogos(este, fixo);
    uvria_CTournament_ValidateTeams(este, false);
    uvria_CTournament_InitStats(este);
    return este;
}

/* _ZN11CTournament15ChangeDomLeagueEb13ETournamentIDibbi @0034ef9c : vira outra liga nacional; os times entram depois, por SetStartingTeams
 * Defeito original: não libera o que o torneio tinha.
*/
void uvria_CTournament_ChangeDomLeague(uvria_Torneio_11 *este, bool liga, int32_t id, int32_t usuario, bool entrou, bool conta_numeros, int32_t total)
{
    (void)usuario;
    memset(este, 0, sizeof *este);
    if (id == -1) return;
    const uvria_TorneioFixo_11 *fixo = uvria_MC_tTournamentHardCodedInfo + id;
    este->liga = liga;
    este->id = id;
    este->conta_numeros = conta_numeros;
    este->usuario_entrou = entrou;
    este->rodada = 0;
    este->rodadas = (uint8_t)(fixo->turnos * (total - 1));
    este->turnos = (uint8_t)fixo->turnos;
    este->total = (uint8_t)total;
    este->grupos = (uint8_t)fixo->grupos;
    este->times = uvria_novo_vetor(este->total * sizeof *este->times, 0, 0);
    este->atual = cria_basica(este->total, este->grupos);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    for (int32_t g = 0; g < este->atual->grupos; g++) este->atual->times_por_grupo[g] = este->times_por_grupo[g] = (uint8_t)total;
    if (este->liga) este->tabela = cria_classificacao();
    cria_rodadas_anteriores(este);
    if (este->liga) cria_jogos(este, fixo);
}

static void inverte_mandos(uint8_t *lugares, const uvria_RodadaBasica_11 *atual)
{
    for (int32_t g = 0, inicio = 0; g < atual->grupos; inicio += atual->times_por_grupo[g++])
        for (int32_t i = inicio; i < inicio + atual->times_por_grupo[g]; i += 2) { uint8_t casa = lugares[i]; lugares[i] = lugares[i + 1]; lugares[i + 1] = casa; }
}

/* _ZN11CTournament29GenerateRoundRobinFixtureListEv @0034e344 : todos contra todos em cada grupo. Um time fica parado e os outros giram; o returno inverte os mandos
 * guarda: grupo de dois com mais de uma rodada por turno lia depois da lista; grupo vazio escrevia antes dela
*/
void uvria_CTournament_GenerateRoundRobinFixtureList(uvria_Torneio_11 *este)
{
    const uvria_RodadaBasica_11 *atual = este->atual;
    int32_t vagas = 0, times = 0, por_turno = este->rodadas / este->turnos;
    for (int32_t g = 0; g < atual->grupos; g++) vagas += atual->times_por_grupo[g] + (atual->times_por_grupo[g] & 1);
    for (int32_t i = 0; i < vagas; i++) este->jogos[0].lugares[i] = (uint8_t)i;
    for (int32_t r = 1; r < por_turno; r++) {
        const uint8_t *antes = este->jogos[r - 1].lugares;
        uint8_t *agora = este->jogos[r].lugares;
        for (int32_t g = 0, n; g < atual->grupos; g++, antes += n, agora += n) {
            n = atual->times_por_grupo[g] + (atual->times_por_grupo[g] & 1);
            if (n < 4) { memcpy(agora, antes, n); continue; }
            for (int32_t i = 2; i < n - 2; i++) agora[i] = i & 1 ? antes[i - 2] : antes[i + 2];
            agora[n - 1] = antes[n - 3];
            agora[0] = antes[0];
            agora[1] = antes[2];
            agora[n - 2] = antes[n - 1];
        }
    }
    for (int32_t r = 1; r < por_turno; r += 2) inverte_mandos(este->jogos[r].lugares, atual);
    for (int32_t r = por_turno; r < este->rodadas; r++) {
        memcpy(este->jogos[r].lugares, este->jogos[r - por_turno].lugares, vagas);
        inverte_mandos(este->jogos[r].lugares, atual);
    }
    for (int32_t g = 0; g < atual->grupos; g++) times += atual->times_por_grupo[g];
    for (int32_t i = 0; i < times; i++) este->jogos[este->rodadas].lugares[i] = este->jogos[0].lugares[i];
}

static void destroi_basica(uvria_RodadaBasica_11 *rodada)
{
    if (rodada->times) { uvria_apaga_vetor(rodada->times); rodada->times = NULL; }
    if (rodada->gols) { uvria_apaga_vetor(rodada->gols); rodada->gols = NULL; }
    if (rodada->times_por_grupo) uvria_apaga_vetor(rodada->times_por_grupo);
    uvria_apaga(rodada);
}

/* _ZN11CTournamentD2Ev @0034f348
*/
uvria_Torneio_11 *uvria_CTournament_destroi(uvria_Torneio_11 *este)
{
    if (este->jogos) {
        for (int32_t r = 0; r <= este->rodadas; r++)
            if (este->jogos[r].lugares) { uvria_apaga_vetor(este->jogos[r].lugares); este->jogos[r].lugares = NULL; }
        uvria_apaga_vetor(este->jogos);
        este->jogos = NULL;
    }
    if (este->tabela) {
        if (este->tabela->linhas) { uvria_apaga_vetor(este->tabela->linhas); este->tabela->linhas = NULL; }
        if (este->tabela->times_por_grupo) uvria_apaga_vetor(este->tabela->times_por_grupo);
        uvria_apaga(este->tabela);
        este->tabela = NULL;
    }
    if (este->regras) { uvria_apaga(este->regras); este->regras = NULL; }
    if (este->times) { uvria_apaga_vetor(este->times); este->times = NULL; }
    if (este->times_por_grupo) { uvria_apaga_vetor(este->times_por_grupo); este->times_por_grupo = NULL; }
    if (este->atual) { destroi_basica(este->atual); este->atual = NULL; }
    if (este->anterior) { uvria_apaga(uvria_TTournamentRoundInfo_destroi(este->anterior)); este->anterior = NULL; }
    if (este->penultima) { destroi_basica(este->penultima); este->penultima = NULL; }
    if (este->numeros) { uvria_apaga_vetor(este->numeros); este->numeros = NULL; }
    return este;
}

UVRIA_CONFERE_DISCO(uvria_Torneio_11, 0x60, 9);
UVRIA_CONFERE_DISCO(uvria_RodadaBasica_11, 0x10, 3);
UVRIA_CONFERE_DISCO(uvria_Rodada_11, 0x18, 5);
UVRIA_CONFERE_DISCO(uvria_Classificacao_11, 0x10, 2);
static const uvria_PonteirosNoBloco uvria_ponteiros_torneio[] = {
    UVRIA_PONTEIRO(uvria_Torneio_11, times), UVRIA_PONTEIRO(uvria_Torneio_11, times_por_grupo), UVRIA_PONTEIRO(uvria_Torneio_11, jogos),
    UVRIA_PONTEIRO(uvria_Torneio_11, tabela), UVRIA_PONTEIRO(uvria_Torneio_11, regras), UVRIA_PONTEIRO(uvria_Torneio_11, atual),
    UVRIA_PONTEIRO(uvria_Torneio_11, anterior), UVRIA_PONTEIRO(uvria_Torneio_11, penultima), UVRIA_PONTEIRO(uvria_Torneio_11, numeros),
};
static const uvria_PonteirosNoBloco uvria_ponteiros_basica[] = {UVRIA_LISTA_PONTEIROS(uvria_RodadaBasica_11, times, 3, sizeof(void *))};
static const uvria_PonteirosNoBloco uvria_ponteiros_rodada[] = {UVRIA_LISTA_PONTEIROS(uvria_Rodada_11, times, 5, sizeof(void *))};
static const uvria_PonteirosNoBloco uvria_ponteiros_tabela[] = {UVRIA_LISTA_PONTEIROS(uvria_Classificacao_11, linhas, 2, sizeof(void *))};

static bool grava(uvria_CXGSFile *arquivo, const void *dados, int64_t bytes) { return arquivo->vt->Write(arquivo, dados, bytes) == bytes; }

static bool grava_basica(uvria_CXGSFile *arquivo, const uvria_RodadaBasica_11 *rodada)
{
    bool certo = uvria_grava_bloco(arquivo, rodada, uvria_ponteiros_basica) == sizeof *rodada;
    certo &= grava(arquivo, rodada->times, rodada->cabem_times * sizeof *rodada->times);
    certo &= grava(arquivo, rodada->gols, rodada->cabem_times);
    certo &= grava(arquivo, rodada->times_por_grupo, rodada->cabem_grupos);
    return certo;
}

/* _ZN11CTournament4SaveEP8CXGSFile @0034fa54 : os blocos vão como estão na memória, com ponteiros; no arquivo, sempre na forma de 32 bits (uvria_disco.h)
*/
bool uvria_CTournament_Save(uvria_Torneio_11 *este, uvria_CXGSFile *arquivo)
{
    bool certo = uvria_grava_bloco(arquivo, este, uvria_ponteiros_torneio) == sizeof *este;
    certo &= grava(arquivo, este->times, este->total * sizeof *este->times);
    certo &= grava(arquivo, este->times_por_grupo, este->grupos);
    certo &= grava_basica(arquivo, este->atual);
    certo &= uvria_grava_bloco(arquivo, este->anterior, uvria_ponteiros_rodada) == sizeof *este->anterior;
    certo &= uvria_TTournamentRoundInfo_Save(este->anterior, arquivo);
    if (este->id == 3 || este->id == 0x31) certo &= grava_basica(arquivo, este->penultima);
    if (este->liga) {
        const uvria_Classificacao_11 *tabela = este->tabela;
        certo &= uvria_grava_bloco(arquivo, tabela, uvria_ponteiros_tabela) == sizeof *tabela;
        certo &= grava(arquivo, tabela->linhas, tabela->times * sizeof *tabela->linhas);
        certo &= grava(arquivo, tabela->times_por_grupo, tabela->grupos);
        for (int32_t r = 0; r <= este->rodadas; r++) certo &= grava(arquivo, este->jogos[r].lugares, este->atual->total);
        certo &= grava(arquivo, este->regras, sizeof *este->regras);
    }
    if (este->conta_numeros) certo &= grava(arquivo, este->numeros, este->total * sizeof *este->numeros);
    return certo;
}

static uvria_RodadaBasica_11 *le_basica(uvria_Torneio_11 *este, uvria_CXGSFile *arquivo)
{
    uvria_RodadaBasica_11 *nova = uvria_novo(sizeof *nova, 0, 0);
    nova->cabem_times = nova->total = este->total;
    nova->cabem_grupos = nova->grupos = (uint8_t)uvria_MC_tTournamentHardCodedInfo[este->id].grupos;
    nova->times = NULL;
    nova->gols = nova->times_por_grupo = NULL;
    uvria_le_bloco(arquivo, nova, uvria_ponteiros_basica);
    nova->times = uvria_novo_vetor(nova->cabem_times * sizeof *nova->times, 0, 0);
    nova->gols = uvria_novo_vetor(nova->cabem_times, 0, 0);
    nova->times_por_grupo = uvria_novo_vetor(nova->cabem_grupos, 0, 0);
    arquivo->vt->Read(arquivo, nova->times, nova->cabem_times * sizeof *nova->times);
    arquivo->vt->Read(arquivo, nova->gols, nova->cabem_times);
    arquivo->vt->Read(arquivo, nova->times_por_grupo, nova->cabem_grupos);
    return nova;
}

/* _ZN11CTournament4LoadEP8CXGSFile @0034f52c : as regras lidas do arquivo são trocadas pelas da tabela do jogo
*/
bool uvria_CTournament_Load(uvria_Torneio_11 *este, uvria_CXGSFile *arquivo)
{
    uvria_le_bloco(arquivo, este, uvria_ponteiros_torneio);
    este->times = uvria_novo_vetor(este->total * sizeof *este->times, 0, 0);
    arquivo->vt->Read(arquivo, este->times, este->total * sizeof *este->times);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    arquivo->vt->Read(arquivo, este->times_por_grupo, este->grupos);
    este->atual = le_basica(este, arquivo);
    uvria_Rodada_11 *anterior = uvria_novo(sizeof *anterior, 0, 0);
    anterior->cabem_times = anterior->total = este->total;
    anterior->cabem_grupos = anterior->grupos = (uint8_t)uvria_MC_tTournamentHardCodedInfo[este->id].grupos;
    anterior->times = NULL;
    anterior->gols = anterior->times_por_grupo = NULL;
    anterior->autores = NULL;
    este->anterior = anterior;
    uvria_le_bloco(arquivo, anterior, uvria_ponteiros_rodada);
    uvria_TTournamentRoundInfo_Load(este->anterior, arquivo);
    este->penultima = este->id == 3 || este->id == 0x31 ? le_basica(este, arquivo) : NULL;
    if (este->liga) {
        uvria_Classificacao_11 *tabela = este->tabela = cria_classificacao();
        uvria_le_bloco(arquivo, tabela, uvria_ponteiros_tabela);
        tabela->linhas = uvria_novo_vetor(tabela->times * sizeof *tabela->linhas, 0, 0);
        arquivo->vt->Read(arquivo, tabela->linhas, tabela->times * sizeof *tabela->linhas);
        tabela->times_por_grupo = uvria_novo_vetor(tabela->grupos, 0, 0);
        arquivo->vt->Read(arquivo, tabela->times_por_grupo, tabela->grupos);
        este->jogos = uvria_novo_vetor((este->rodadas + 1u) * sizeof *este->jogos, 0, 0);
        for (int32_t r = 0; r <= este->rodadas; r++) {
            este->jogos[r].lugares = uvria_novo_vetor(este->atual->total, 0, 0);
            arquivo->vt->Read(arquivo, este->jogos[r].lugares, este->atual->total);
        }
        este->regras = uvria_novo(sizeof *este->regras, 0, 0);
        arquivo->vt->Read(arquivo, este->regras, sizeof *este->regras);
        *este->regras = uvria_MC_tTournamentHardCodedInfo[este->id].regras;
    } else {
        este->jogos = NULL;
        este->tabela = NULL;
        este->regras = NULL;
    }
    este->numeros = NULL;
    if (este->conta_numeros) {
        este->numeros = uvria_novo_vetor(este->total * sizeof *este->numeros, 0, 0);
        arquivo->vt->Read(arquivo, este->numeros, este->total * sizeof *este->numeros);
    }
    return true;
}

/* _ZN11CTournament18ClearStartingTeamsEv @00354a3c
*/
void uvria_CTournament_ClearStartingTeams(uvria_Torneio_11 *este)
{
    uint16_t times[256];        /* guarda: na original cabiam 48, e o torneio não passa disso */
    for (int32_t i = 0; i < este->total; i++) times[i] = UVRIA_SEM_TIME_11;
    uvria_CTournament_SetStartingTeams(este, times, 0, uvria_CSeason_GetUserTeamID(), false, NULL, este->total, false);
}
