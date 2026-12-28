/* Torneio da carreira: números dos times e dos jogadores (gols, passes, cartões, nota média) e a conferência deles. */
#include "uvria_CTournament_11.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern const uvria_Elenco_16 *uvria_CDataBase_GetTeamLink(int32_t time, uvria_Elenco_16 *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *rom, int32_t indice);
UVRIA_JOGO(_ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib) extern bool uvria_CDataBase_GetPlayerInfoSimple(uvria_Ficha_16 *sai, int32_t id, bool editado);
UVRIA_JOGO(_ZN9CDataBase13UpdatePendingEv) extern bool uvria_CDataBase_UpdatePending(void);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(uvria_Ficha_16 *ficha);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];

enum { SETORES = 4 };

/* _ZN11CTournament33RecalculateAveragePositionRatingsEP19TTournamentTeamStat @0034bcc0 : nota média de cada setor; conserta o setor inválido pela ficha
*/
void uvria_CTournament_RecalculateAveragePositionRatings(uvria_Torneio_11 *este, uvria_NumerosDoTime_11 *numeros)
{
    int32_t quantos[SETORES] = { 0 }, soma[SETORES] = { 0 };
    (void)este;
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++) {
        uvria_NumerosDoJogador_11 *jogador = numeros->jogadores + i;
        if (jogador->id == 0xffff) continue;
        if (jogador->posicao >= SETORES) {
            uvria_Ficha_16 ficha;
            if (uvria_CDataBase_GetPlayerInfo(&ficha, jogador->id, -2, true, NULL, -1)) jogador->posicao = (uint8_t)ficha.setor;
            if (jogador->posicao >= SETORES) continue;
        }
        quantos[jogador->posicao]++;
        soma[jogador->posicao] += jogador->nota;
    }
    for (int32_t s = 0; s < SETORES; s++) numeros->media[s] = quantos[s] ? (uint8_t)(soma[s] / quantos[s]) : 0;
}

static void tira_jogador(uvria_NumerosDoTime_11 *numeros, int32_t jogador)
{
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++)
        if (numeros->jogadores[i].id != 0xffff && numeros->jogadores[i].id == jogador) {
            numeros->jogadores[i] = (uvria_NumerosDoJogador_11){ .id = 0xffff };
            return;
        }
}

/* _ZN11CTournament23UpdateStatsRemovePlayerEiibb @0034bae8
*/
void uvria_CTournament_UpdateStatsRemovePlayer(uvria_Torneio_11 *este, int32_t time, int32_t jogador, bool transferencia, bool atualiza)
{
    (void)transferencia;
    if (!este->conta_numeros) return;
    for (int32_t i = 0; i < este->total; i++) {
        if (este->numeros[i].time != time) continue;
        tira_jogador(este->numeros + i, jogador);
        if (atualiza) uvria_CTournament_RecalculateAveragePositionRatings(este, este->numeros + i);
    }
}

/* _ZN11CTournament20UpdateStatsAddPlayerEiibb @0034bba0
 * Defeitos originais: se a ficha não existe, o id ocupa todas as vagas; e o que cresce é a nota média do setor, não uma contagem (só acerta quando recalcula).
*/
void uvria_CTournament_UpdateStatsAddPlayer(uvria_Torneio_11 *este, int32_t time, int32_t id, bool transferencia, bool atualiza)
{
    (void)transferencia;
    if (!este->conta_numeros) return;
    for (int32_t i = 0; i < este->total; i++) {
        uvria_NumerosDoTime_11 *numeros = este->numeros + i;
        if (numeros->time != time) continue;
        for (int32_t j = 0; j < UVRIA_JOGADORES_NO_TIME_11; j++) {
            uvria_NumerosDoJogador_11 *jogador = numeros->jogadores + j;
            uvria_Ficha_16 ficha;
            if (jogador->id != 0xffff) continue;
            *jogador = (uvria_NumerosDoJogador_11){ .id = (uint16_t)id };
            if (!uvria_CDataBase_GetPlayerInfoSimple(&ficha, (uint16_t)id, false)) continue;
            jogador->posicao = (uint8_t)ficha.setor;
            jogador->nota = (uint8_t)uvria_PU_GetPlayerRating_ficha(&ficha);
            if (jogador->posicao < SETORES) numeros->media[jogador->posicao]++;
            break;
        }
        if (atualiza) uvria_CTournament_RecalculateAveragePositionRatings(este, numeros);
    }
}

/* _ZN11CTournament17ResetMonthlyStatsEv @00352a0c
*/
void uvria_CTournament_ResetMonthlyStats(uvria_Torneio_11 *este)
{
    if (!este->conta_numeros) return;
    for (int32_t i = 0; i < este->total; i++) {
        este->numeros[i].forma = 0;
        for (int32_t j = 0; j < UVRIA_JOGADORES_NO_TIME_11; j++) este->numeros[i].jogadores[j].forma = 0;
    }
}

/* _ZN11CTournament9InitStatsEv @0034ee20 : zera tudo e copia os elencos de agora
*/
void uvria_CTournament_InitStats(uvria_Torneio_11 *este)
{
    if (!este->conta_numeros) return;
    if (!este->numeros) este->numeros = uvria_novo_vetor(este->total * sizeof *este->numeros, 0, 0);
    for (int32_t i = 0; i < este->total; i++) {
        memset(este->numeros + i, 0, sizeof *este->numeros);
        este->numeros[i].time = UVRIA_SEM_TIME_11;
    }
    for (int32_t i = 0; i < este->total; i++) {
        uvria_NumerosDoTime_11 *numeros = este->numeros + i;
        uint16_t time = este->atual->times[i];
        if (time == UVRIA_SEM_TIME_11) continue;
        numeros->time = time;
        numeros->forma = 0;
        const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
        for (int32_t j = 0; j < UVRIA_JOGADORES_NO_TIME_11; j++) {
            uvria_NumerosDoJogador_11 *jogador = numeros->jogadores + j;
            uvria_Ficha_16 ficha;
            if (j >= elenco->total || elenco->ids[j] == -1) { jogador->id = 0xffff; continue; }
            jogador->id = (uint16_t)elenco->ids[j];
            if (!uvria_CDataBase_GetPlayerInfoSimple(&ficha, (uint16_t)elenco->ids[j], false)) continue;
            jogador->posicao = (uint8_t)ficha.setor;
            jogador->nota = (uint8_t)uvria_PU_GetPlayerRating_ficha(&ficha);
        }
        uvria_CTournament_RecalculateAveragePositionRatings(este, numeros);
    }
}

/* _ZN11CTournament12ValidateStatEP19TTournamentTeamStatb @0034b92c : tira quem saiu do elenco e põe quem chegou
*/
void uvria_CTournament_ValidateStat(uvria_Torneio_11 *este, uvria_NumerosDoTime_11 *numeros, bool forca)
{
    if ((uvria_CDataBase_UpdatePending() && !forca) || numeros->time == UVRIA_SEM_TIME_11) return;
    const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(numeros->time, NULL, 0);
    for (int32_t j = 0; j < UVRIA_JOGADORES_NO_TIME_11; j++) {
        int32_t id = numeros->jogadores[j].id, i = 0;
        if (id == 0xffff) continue;
        while (i < elenco->total && elenco->ids[i] != id) i++;
        if (i < elenco->total || !este->conta_numeros) continue;
        for (int32_t t = 0; t < este->total; t++) if (este->numeros[t].time == numeros->time) tira_jogador(este->numeros + t, id);
    }
    for (int32_t i = 0; i < elenco->total; i++) {
        int32_t j = 0;
        while (j < UVRIA_JOGADORES_NO_TIME_11 && numeros->jogadores[j].id != elenco->ids[i]) j++;
        if (j == UVRIA_JOGADORES_NO_TIME_11) uvria_CTournament_UpdateStatsAddPlayer(este, numeros->time, elenco->ids[i], false, false);
    }
    uvria_CTournament_RecalculateAveragePositionRatings(este, numeros);
}

static bool na_lista(const uint16_t *times, int32_t total, uint16_t time)
{
    for (int32_t i = 0; i < total; i++) if (times[i] == time) return true;
    return false;
}
static uvria_NumerosDoTime_11 *acha(const uvria_Torneio_11 *este, uint16_t time)
{
    for (int32_t i = 0; i < este->total; i++) if (este->numeros[i].time == time) return este->numeros + i;
    return NULL;
}

/* _ZN11CTournament13ValidateStatsEb @00352ee0 : cada time do torneio tem de ter um registro, e só um
*/
void uvria_CTournament_ValidateStats(uvria_Torneio_11 *este, bool forca)
{
    bool mudou = false;
    for (int32_t i = 0; i < este->total; i++)
        if (!na_lista(este->times, este->total, este->numeros[i].time)) { este->numeros[i].time = UVRIA_SEM_TIME_11; mudou = true; }
    for (int32_t i = 0; i < este->total; i++) {
        uint16_t time = este->numeros[i].time;
        for (int32_t j = 0, vezes = 0; j < este->total; j++)
            if (este->numeros[j].time != UVRIA_SEM_TIME_11 && este->numeros[j].time == time && vezes++ > 0) {
                este->numeros[i].time = UVRIA_SEM_TIME_11;
                mudou = true;
            }
    }
    for (int32_t i = 0; i < este->total; i++) {
        if (acha(este, este->times[i])) continue;
        uvria_NumerosDoTime_11 *vago = acha(este, UVRIA_SEM_TIME_11);
        if (vago) vago->time = este->times[i];
    }
    for (int32_t i = 0; i < este->atual->total; i++) {
        const uvria_RodadaBasica_11 *atual = este->atual;
        if (acha(este, atual->times[i])) continue;
        for (int32_t j = 0; j < este->total; j++) {
            uint16_t time = este->numeros[j].time;
            if (time != UVRIA_SEM_TIME_11 && na_lista(atual->times, atual->total, time)) continue;
            este->numeros[j].time = atual->times[i];
            break;
        }
    }
    for (int32_t i = 0; i < este->total; i++) uvria_CTournament_ValidateStat(este, este->numeros + i, forca);
    if (mudou) {
        uvria_letra texto[256];
        uvria_xsprintf_c(texto, "Tournament ID = %i", este->id);
        uvria_FootballAnalytics_LogEvent_valor(0x69, false, texto, uvria_aEvents[0x69]);
    }
}

static void entra_na_lista(uvria_Destaque_11 *lista, int32_t total, int32_t jogador, uint16_t time, int32_t valor)
{
    for (int32_t i = 0; i < total; i++) {
        if (lista[i].valor >= valor) continue;
        for (int32_t k = total - 1; k > i; k--) lista[k] = lista[k - 1];
        lista[i].jogador = jogador;
        lista[i].time = time;
        lista[i].valor = valor;
        return;
    }
}

/* _ZN11CTournament16GetHighStatsInfoEiP13THighStatInfoS1_S1_S1_ @00351fb8 : os primeiros em gols, passes, amarelos e vermelhos
*/
void uvria_CTournament_GetHighStatsInfo(const uvria_Torneio_11 *este, int32_t total, uvria_Destaque_11 *gols, uvria_Destaque_11 *assistencias, uvria_Destaque_11 *amarelos, uvria_Destaque_11 *vermelhos)
{
    if (!este->conta_numeros) return;
    memset(gols, 0, total * sizeof *gols);
    memset(assistencias, 0, total * sizeof *gols);
    memset(amarelos, 0, total * sizeof *gols);
    memset(vermelhos, 0, total * sizeof *gols);
    for (int32_t i = 0; i < este->total; i++)
        for (int32_t j = 0; j < UVRIA_JOGADORES_NO_TIME_11; j++) {
            const uvria_NumerosDoJogador_11 *jogador = este->numeros[i].jogadores + j;
            entra_na_lista(gols, total, jogador->id, este->numeros[i].time, jogador->gols);
            entra_na_lista(assistencias, total, jogador->id, este->numeros[i].time, jogador->assistencias);
            entra_na_lista(amarelos, total, jogador->id, este->numeros[i].time, jogador->amarelos);
            entra_na_lista(vermelhos, total, jogador->id, este->numeros[i].time, jogador->vermelhos);
        }
}
