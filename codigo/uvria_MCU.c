/* Regras da carreira (MCU_*): que torneio é o quê, notas dos jogadores, ordenação e o e-mail da semana. */
#include "uvria_CTournament_11.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_Contratados_11.h"

typedef struct {                        /* TSeasonMatchScoreInfo */
    bool jogada;
    int16_t casa, fora;                 /* 2 */
    uint8_t gols[2], resultado[2];      /* 6, 8 */
    uvria_Gol_11 autores[2][UVRIA_GOLS_POR_TIME_11];        /* 0x0a */
} uvria_PlacarDaPartida;
UVRIA_TAMANHO_FIXO(uvria_PlacarDaPartida, 0xfa);
typedef struct { int32_t time, pais; } uvria_Selecao;

UVRIA_JOGO(MC_tInternationalTeamInfo) extern const uvria_Selecao uvria_MC_tInternationalTeamInfo[96];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(g_iTrainingOptions) extern int32_t uvria_g_iTrainingOptions[6];
UVRIA_JOGO(_ZN10CMyProfile12GetFavTeamIDEv) extern int32_t uvria_CMyProfile_GetFavTeamID(uvria_CMyProfile *este);
typedef struct { uint8_t desconhecido_0[5]; int8_t liga; } uvria_LigaDoTime;     /* começo do CTeam */
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern const uvria_LigaDoTime *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool atual, int32_t idioma);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentTurnEv) extern int32_t uvria_CSeason_GetCurrentTurn(void);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_ZN7CSeason15GetMessageShownEi) extern bool uvria_CSeason_GetMessageShown(int32_t mensagem);
UVRIA_JOGO(_ZN7CSeason10IncMessageEv) extern void uvria_CSeason_IncMessage(void);
UVRIA_JOGO(_ZN7CSeason13GetCurMessageEv) extern int32_t uvria_CSeason_GetCurMessage(void);
UVRIA_JOGO(_ZN7CSeason24StadiumUnderConstructionEv) extern bool uvria_CSeason_StadiumUnderConstruction(void);
UVRIA_JOGO(_ZN7CSeason18GetStadiumCapacityEb) extern int32_t uvria_CSeason_GetStadiumCapacity(bool futuro);
UVRIA_JOGO(_ZN7CSeason25GetSeasonProjectedBalanceEv) extern int32_t uvria_CSeason_GetSeasonProjectedBalance(void);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern uvria_CCompCoaches *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_ZN7CSeason9GetAgentsEv) extern void *uvria_CSeason_GetAgents(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(const uvria_CCompCoaches *este);
UVRIA_JOGO(_ZN12CCompCoaches35GetAvailableCoachInfoFromExactIndexEi) extern uvria_Treinador_11 *uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(uvria_CCompCoaches *este, int32_t indice);
UVRIA_JOGO(_ZN10TCoachInfo12GetBestStatsERiS0_S0_) extern void uvria_TCoachInfo_GetBestStats(const uvria_Treinador_11 *este, int32_t *primeira, int32_t *segunda, int32_t *terceira);
UVRIA_JOGO(_ZN11CCompAgents21GetNumAvailableAgentsEv) extern int32_t uvria_CCompAgents_GetNumAvailableAgents(const void *este);
UVRIA_JOGO(_ZN11CCompAgents21GetAvailableAgentInfoEi) extern uvria_Agente_11 *uvria_CCompAgents_GetAvailableAgentInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN10TAgentInfo9IsNeutralEv) extern bool uvria_TAgentInfo_IsNeutral(const uvria_Agente_11 *este);
UVRIA_JOGO(_Z18FESU_GetSeasonName9ESeasonID) extern const uvria_letra *uvria_FESU_GetSeasonName(int32_t temporada);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);

/* _Z24MCU_GetPlayerAppearancesP21TTournamentPlayerStat @0035a560 */
int32_t uvria_MCU_GetPlayerAppearances(const uvria_NumerosDoJogador_11 *jogador) { return jogador->jogos; }
/* _Z18MCU_GetPlayerGoalsP21TTournamentPlayerStat @0035a568 */
int32_t uvria_MCU_GetPlayerGoals(const uvria_NumerosDoJogador_11 *jogador) { return jogador->gols; }
/* _Z20MCU_GetPlayerAssistsP21TTournamentPlayerStat @0035a570 */
int32_t uvria_MCU_GetPlayerAssists(const uvria_NumerosDoJogador_11 *jogador) { return jogador->assistencias; }
/* _Z24MCU_GetPlayerYellowCardsP21TTournamentPlayerStat @0035a578 */
int32_t uvria_MCU_GetPlayerYellowCards(const uvria_NumerosDoJogador_11 *jogador) { return jogador->amarelos; }
/* _Z21MCU_GetPlayerRedCardsP21TTournamentPlayerStat @0035a580 */
int32_t uvria_MCU_GetPlayerRedCards(const uvria_NumerosDoJogador_11 *jogador) { return jogador->vermelhos; }
/* _Z26MCU_GetMonthlyPlayerRatingP21TTournamentPlayerStat @0035a588 */
int32_t uvria_MCU_GetMonthlyPlayerRating(const uvria_NumerosDoJogador_11 *jogador) { return jogador->forma; }
/* _Z25MCU_GetSeasonPlayerRatingP21TTournamentPlayerStat @0035a590 : o craque da temporada: 5 por gol, 3 por passe, 1 por jogo */
int32_t uvria_MCU_GetSeasonPlayerRating(const uvria_NumerosDoJogador_11 *jogador) { return jogador->gols * 5 + jogador->assistencias * 3 + jogador->jogos; }
/* _Z24MCU_GetMonthlyTeamRatingP19TTournamentTeamStat @0035a5b0 */
int32_t uvria_MCU_GetMonthlyTeamRating(const uvria_NumerosDoTime_11 *time) { return time->forma; }

/* _Z25MCU_UpdateTournamentStats13ETournamentID @0034b850 */
bool uvria_MCU_UpdateTournamentStats(int32_t torneio) { (void)torneio; return true; }
/* _Z21MCU_MatchTypeHasGames18EScheduleMatchType @0035aaa8 */
bool uvria_MCU_MatchTypeHasGames(uint32_t jogos) { return jogos != 0; }
/* _Z26MCU_StorePrevPrevRoundInfo13ETournamentID @0034b858 */
bool uvria_MCU_StorePrevPrevRoundInfo(int32_t torneio) { return torneio == 3 || torneio == 0x31; }

/* EScheduleMatchType é um bit por lugar da agenda (ETournamentIndex) */
static const int32_t jogo_do_indice[14] = { 1, 4, 8, 2, 0x10, 0x20, 0x100, 0x200, 0x40, 0x80, 0x1000, 0x400, 0x800, 0x2000 };
/* _Z16MCU_GetMatchType16ETournamentIndex @0035a7f4
*/
int32_t uvria_MCU_GetMatchType(int32_t indice) { return (uint32_t)indice < 14 ? jogo_do_indice[indice] : 0; }
/* _Z22MCU_GetTournamentIndex18EScheduleMatchType @0035a6bc : -1 = não é um bit só
*/
int32_t uvria_MCU_GetTournamentIndex(int32_t tipo)
{
    for (int32_t i = 0; i < 14; i++) if (jogo_do_indice[i] == tipo) return i;
    return -1;
}
/* _Z17MCU_GetIsCupMatch18EScheduleMatchType @0035889c : as ligas são 1, 4, 8 e 0x2000; o resto é copa
*/
bool uvria_MCU_GetIsCupMatch(int32_t tipo) { return tipo != 1 && tipo != 4 && tipo != 8 && tipo != 0x2000; }

/* _Z15MCU_GetSeasonIDi @0035a820 : o ESeasonID da liga (-1 = não tem carreira)
*/
int32_t uvria_MCU_GetSeasonID(int32_t liga)
{
    static const int8_t temporadas[0x2e] = { 0, -1, -1, -1, 0, -1, -1, -1, -1, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1, 8, -1, -1, -1,
        1, 2, 3, 4, 5, 6, 7, 0, 9, -1, -1, 10, -1, 11, -1, 12, -1, 13 };
    return (uint32_t)liga < 0x2e ? temporadas[liga] : -1;
}
/* _Z18MCU_GetEmailSender16ETournamentIndex @0035a8ec
*/
int32_t uvria_MCU_GetEmailSender(int32_t torneio)
{
    static const uint8_t remetentes[14] = { 1, 5, 2, 4, 5, 6, 1, 1, 1, 5, 11, 1, 1, 14 };
    return (uint32_t)torneio < 14 ? remetentes[torneio] : 1;
}
/* _Z19MCU_IsInternational9ESeasonID @0035a918 : as temporadas 9 a 18 são de seleções
*/
bool uvria_MCU_IsInternational(int32_t temporada) { return temporada >= 9 && temporada <= 18; }
/* _Z21MCU_GetCustomLeagueID13ETournamentID @0035aab4 : a liga na tela de personalizar (-1 = não aparece)
*/
int32_t uvria_MCU_GetCustomLeagueID(int32_t torneio)
{
    static const int8_t ligas[0x40] = { 0, 27, 36, 36, 1, -1, 37, -1, -1, -1, 2, 28, 3, 29, 5, 30, 4, 31, 24, 32, 7, 33, 6, 34, 8, 35, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, 9, 38, 38, 10, 39, 11, 40, 12, 41, 13, 42, 43, -1, -1, -1, -1, -1, -1, -1, 39, 40, 41, 42, -1, -1, -1, -1, 17 };
    return (uint32_t)torneio < 0x40 ? ligas[torneio] : -1;
}
/* _Z29MCU_GetEndOfTheYearEmailMonth9ESeasonID @0035aae0 : a temporada acaba em maio; nas 7 e 8 (EUA e Brasil), em outubro
*/
int32_t uvria_MCU_GetEndOfTheYearEmailMonth(int32_t temporada) { return temporada == 7 || temporada == 8 ? 9 : 4; }

static bool copa_nacional(int32_t torneio) { return torneio == 1 || (torneio >= 0xb && torneio <= 0x19 && (torneio & 1)); }
static bool liga_nacional(int32_t torneio) { return torneio == 0 || torneio == 4 || (torneio >= 0xa && torneio <= 0x18 && !(torneio & 1)); }
/* _Z17MCU_IsDomesticCup13ETournamentID @0035a9bc
*/
bool uvria_MCU_IsDomesticCup(int32_t torneio) { return copa_nacional(torneio); }
/* _Z22MCU_IsTournamentDomCup13ETournamentID @0034b800
*/
bool uvria_MCU_IsTournamentDomCup(int32_t torneio) { return copa_nacional(torneio); }
/* _Z25MCU_IsTournamentDomLeague13ETournamentID @0034b748
*/
bool uvria_MCU_IsTournamentDomLeague(int32_t torneio) { return liga_nacional(torneio) || torneio == 0x1c || (torneio >= 0x1e && torneio <= 0x23); }
static bool liga_qualquer(int32_t torneio)
{
    return liga_nacional(torneio) || (torneio >= 0x1c && torneio <= 0x24) || (torneio >= 0x27 && torneio <= 0x2d && (torneio & 1));
}
/* _Z20MCU_IsDomesticLeague13ETournamentID @003578f4 : também as segundas divisões e as eliminatórias de seleções
*/
bool uvria_MCU_IsDomesticLeague(int32_t torneio) { return liga_qualquer(torneio); }
/* _Z32MCU_IsTournamentInternationalCup13ETournamentID @0034b828
*/
bool uvria_MCU_IsTournamentInternationalCup(int32_t torneio)
{
    return torneio == 0x25 || (torneio >= 0x26 && torneio <= 0x2e && !(torneio & 1)) || torneio == 0x2f || torneio == 0x30 || (torneio >= 0x37 && torneio <= 0x3a);
}
/* _Z26MCU_IsTournamentGroupStage13ETournamentID @0034b700
*/
bool uvria_MCU_IsTournamentGroupStage(int32_t torneio)
{
    return torneio == 2 || torneio == 6 || torneio == 0x25 || (torneio >= 0x28 && torneio <= 0x2e && !(torneio & 1)) || torneio == 0x2f;
}
/* _Z37MCU_IsTournamentWinnableInManagerMode13ETournamentID @00355234
*/
bool uvria_MCU_IsTournamentWinnableInManagerMode(int32_t torneio)
{
    return (torneio >= 0 && torneio <= 0x19 && torneio != 2 && torneio != 5 && torneio != 6 && torneio != 0x18) || torneio == 0x1b || torneio == 0x31;
}
/* _Z23MCU_IsDomLeaguePlayable13ETournamentID @0035a968 : as que se pode escolher para jogar a carreira
*/
bool uvria_MCU_IsDomLeaguePlayable(int32_t torneio) { return liga_nacional(torneio) || torneio == 0x24 || (torneio >= 0x27 && torneio <= 0x2d && (torneio & 1)); }

static int32_t temporada_do_pais(int32_t pais)
{
    static const struct { uint8_t pais, temporada; } lista[] = { {0, 3}, {1, 2}, {2, 4}, {3, 5}, {10, 1}, {14, 6}, {24, 8}, {29, 7} };
    for (uint32_t i = 0; i < sizeof lista / sizeof *lista; i++) if (lista[i].pais == pais) return lista[i].temporada;
    return 0;
}
/* _Z26MCU_GetSeasonIDFromCountry8ECountry @0035a9e4
*/
int32_t uvria_MCU_GetSeasonIDFromCountry(int32_t pais) { return temporada_do_pais(pais); }
/* _Z24MCU_GetCountryFromTeamIDi @003571c4 : só de seleção; -1 = é clube
*/
int32_t uvria_MCU_GetCountryFromTeamID(int32_t time)
{
    for (int32_t i = 0; i < 96; i++) if (uvria_MC_tInternationalTeamInfo[i].time == time) return uvria_MC_tInternationalTeamInfo[i].pais;
    return -1;
}
/* _Z23MCU_GetFavTeamAndLeagueRiS_ @0035a080
*/
void uvria_MCU_GetFavTeamAndLeague(int32_t *time, int32_t *liga)
{
    int32_t favorito = uvria_CMyProfile_GetFavTeamID(&uvria_MP_cMyProfile);
    if (favorito == -2) favorito = 0;
    *time = favorito;
    *liga = uvria_CDataBase_GetTeamByID(favorito)->liga;
}

enum { UVRIA_GANHOU, UVRIA_PERDEU, UVRIA_EMPATOU };
/* _Z18MCU_GetMatchResultP21TSeasonMatchScoreInfoRiS1_ @0035a84c : do lado do time do usuário; -1 = ele não jogou esta
*/
int32_t uvria_MCU_GetMatchResult(const uvria_PlacarDaPartida *placar, int32_t *pro, int32_t *contra)
{
    int32_t time = uvria_CSeason_GetUserTeamID(), meu;
    if (time == (uint16_t)placar->casa) meu = 0;
    else if (time == (uint16_t)placar->fora) meu = 1;
    else return -1;
    *pro = placar->gols[meu];
    *contra = placar->gols[1 - meu];
    if (*pro != *contra) return *pro > *contra ? UVRIA_GANHOU : UVRIA_PERDEU;
    if (placar->resultado[meu] == placar->resultado[1 - meu]) return UVRIA_EMPATOU;
    return placar->resultado[meu] > placar->resultado[1 - meu] ? UVRIA_GANHOU : UVRIA_PERDEU;      /* pênaltis */
}

/* todas ordenam da maior nota para a menor, por inserção; empate não troca de lugar */
static void ordena_ids(int32_t *lista, int32_t quantos, int32_t (*nota)(int32_t))
{
    for (int32_t i = 1; i < quantos; i++) {
        int32_t vez = lista[i], j = i;
        for (; j > 0; j--) {
            int32_t antes = nota(lista[j - 1]);
            if (antes >= nota(vez)) break;
            lista[j] = lista[j - 1];
        }
        lista[j] = vez;
    }
}
static void ordena_jogadores(uvria_NumerosDoJogador_11 *lista, int32_t quantos, int32_t (*nota)(uvria_NumerosDoJogador_11 *))
{
    for (int32_t i = 1; i < quantos; i++) {
        uvria_NumerosDoJogador_11 vez = lista[i];
        int32_t j = i;
        for (; j > 0; j--) {
            int32_t antes = nota(lista + j - 1);
            if (antes >= nota(&vez)) break;
            lista[j] = lista[j - 1];
        }
        lista[j] = vez;
    }
}
/* _Z27MCU_InsertionSortTeamRatingPiiPFiiE @0035a370
*/
void uvria_MCU_InsertionSortTeamRating(int32_t *times, int32_t quantos, int32_t (*nota)(int32_t)) { ordena_ids(times, quantos, nota); }
/* _Z29MCU_InsertionSortPlayerRatingPiiPFiiE @0035a404
*/
void uvria_MCU_InsertionSortPlayerRating(int32_t *jogadores, int32_t quantos, int32_t (*nota)(int32_t)) { ordena_ids(jogadores, quantos, nota); }
/* _Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E @0035a0c4
*/
void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_NumerosDoJogador_11 *jogadores, int32_t quantos, int32_t (*nota)(uvria_NumerosDoJogador_11 *))
{
    ordena_jogadores(jogadores, quantos, nota);
}
/* _Z29MCU_InsertionSortSeasonRatingP21TTournamentPlayerStatiPFiS0_E @0035a1a8
*/
void uvria_MCU_InsertionSortSeasonRating(uvria_NumerosDoJogador_11 *jogadores, int32_t quantos, int32_t (*nota)(uvria_NumerosDoJogador_11 *))
{
    ordena_jogadores(jogadores, quantos, nota);
}
/* _Z36MCU_InsertionSortTTournamentTeamStatP19TTournamentTeamStatiPFiS0_E @0035a28c
*/
void uvria_MCU_InsertionSortTTournamentTeamStat(uvria_NumerosDoTime_11 *times, int32_t quantos, int32_t (*nota)(uvria_NumerosDoTime_11 *))
{
    for (int32_t i = 1; i < quantos; i++) {
        uvria_NumerosDoTime_11 vez = times[i];
        int32_t j = i;
        for (; j > 0; j--) {
            int32_t antes = nota(times + j - 1);
            if (antes >= nota(&vez)) break;
            times[j] = times[j - 1];
        }
        times[j] = vez;
    }
}

/* _Z14MCU_GetWeatherv @00358968 : sorteia o tempo pelo mês: 0 sol, 1 chuva, 2 neve. A semente é a data, para dar sempre o mesmo. As três chances somam 100 em todo mês; as outras 7 da original nunca saem
*/
int32_t uvria_MCU_GetWeather(void)
{
    static const struct { uint8_t sol, chuva; } meses[12] = { {40, 40}, {40, 40}, {55, 40}, {65, 35}, {65, 35}, {65, 35}, {70, 30}, {70, 30}, {70, 30}, {60, 40}, {50, 45}, {40, 40} };
    int32_t temporadas = uvria_CSeason_GetSeasonCount();
    uvria_XSYS_RandomSetSeed(uvria_CSeason_GetCurrentTurn() + temporadas);
    int32_t mes = uvria_CSeason_GetCurrentDate().mes, n = uvria_XSYS_Random(100);
    if ((uint32_t)mes > 11) mes = 0;        /* guarda: a original usava chances sem valor */
    return n <= meses[mes].sol ? 0 : n <= meses[mes].sol + meses[mes].chuva ? 1 : 2;
}

typedef struct {                        /* vai junto com o e-mail da semana */
    uvria_letra texto[256], remetente[256];
    int32_t numero;                     /* 0x400: lugar do treinador ou do agente, ou o saldo previsto */
    uint8_t mensagem;
} uvria_MensagemDaSemana;
UVRIA_LAYOUT_FIXO(uvria_MensagemDaSemana, numero, 0x400);
enum { UVRIA_MENSAGEM_ESTADIO, UVRIA_MENSAGEM_TREINADOR, UVRIA_MENSAGEM_FINANCAS, UVRIA_MENSAGEM_AGENTE };

static void assina_o_time(uvria_MensagemDaSemana *m)
{
    const uvria_letra *formato = uvria_FTSstring(0x7b6);
    uvria_xsprintf(m->remetente, formato, uvria_CDataBase_GetTeamName(uvria_CSeason_GetUserTeamID(), 2, true, -1));
}
static void mensagem_do_estadio(uvria_MensagemDaSemana *m, uvria_letra *titulo)
{
    if (uvria_CSeason_StadiumUnderConstruction()) {
        int32_t agora = uvria_CSeason_GetStadiumCapacity(false), depois = uvria_CSeason_GetStadiumCapacity(true);
        uvria_xsprintf(m->texto, uvria_FTSstring(0xaad), depois - agora);
    } else uvria_xsprintf(m->texto, uvria_FTSstring(0x9d6));
    uvria_xstrcpy(titulo, uvria_FTSstring(0x1c3));
    assina_o_time(m);
}
/* fala dos atributos em que o treinador é bom; os que valem 0 ficam de fora */
static bool mensagem_do_treinador(uvria_MensagemDaSemana *m, uvria_letra *titulo)
{
    uvria_CCompCoaches *treinadores = uvria_CSeason_GetCoaches();
    const uvria_Treinador_11 *treinador;
    int32_t a, b, c;
    if (!uvria_CCompCoaches_GetNumAvailableCoaches(treinadores)) return false;
    do {
        m->numero = uvria_XSYS_Random(UVRIA_TREINADORES);
        treinador = uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(treinadores, m->numero);
    } while (!treinador);
    uvria_TCoachInfo_GetBestStats(treinador, &a, &b, &c);
    uvria_xstrcpy(m->remetente, treinador->nome);
    const uvria_letra *formato, *primeiro, *segundo;
    if (treinador->atributos[c]) {
        formato = uvria_FTSstring(0x9fe);
        primeiro = uvria_FTSstring(uvria_g_iTrainingOptions[a]);
        segundo = uvria_FTSstring(uvria_g_iTrainingOptions[b]);
        uvria_xsprintf(m->texto, formato, primeiro, segundo, uvria_FTSstring(uvria_g_iTrainingOptions[c]));
    } else if (treinador->atributos[b]) {
        formato = uvria_FTSstring(0x9ff);
        primeiro = uvria_FTSstring(uvria_g_iTrainingOptions[a]);
        uvria_xsprintf(m->texto, formato, primeiro, uvria_FTSstring(uvria_g_iTrainingOptions[b]));
    } else {
        formato = uvria_FTSstring(0xa00);
        uvria_xsprintf(m->texto, formato, uvria_FTSstring(uvria_g_iTrainingOptions[a]));
    }
    uvria_xstrcpy(titulo, uvria_FTSstring(0x87c));
    return true;
}
static void mensagem_das_financas(uvria_MensagemDaSemana *m, uvria_letra *titulo)
{
    m->numero = uvria_CSeason_GetSeasonProjectedBalance();
    uvria_xsprintf(m->texto, uvria_FTSstring(0x9d5));
    uvria_xstrcpy(titulo, uvria_FTSstring(0x89b));
    assina_o_time(m);
}
static bool mensagem_do_agente(uvria_MensagemDaSemana *m, uvria_letra *titulo)
{
    void *agentes = uvria_CSeason_GetAgents();
    uvria_letra nome[256];
    if (!uvria_CCompAgents_GetNumAvailableAgents(agentes)) return false;
    m->numero = uvria_XSYS_Random(uvria_CCompAgents_GetNumAvailableAgents(agentes));
    const uvria_Agente_11 *agente = uvria_CCompAgents_GetAvailableAgentInfo(agentes, m->numero);
    uvria_xstrcpy(nome, agente->nome);
    if (uvria_TAgentInfo_IsNeutral(agente)) uvria_xsprintf(m->texto, uvria_FTSstring(0x9fd));
    else {
        const uvria_letra *formato = uvria_FTSstring(0x9fc);
        uvria_xsprintf(m->texto, formato, uvria_FESU_GetSeasonName(temporada_do_pais(agente->pais)));
    }
    uvria_xstrcpy(m->remetente, nome);
    uvria_xstrcpy(titulo, uvria_FTSstring(0x8a8));
    return true;
}

/* _Z17MCU_GenerateEmailv @00359830 : a cada 8 turnos chega um e-mail do clube: estádio, treinador, finanças ou agente, em rodízio. Com obra no estádio, só fala dela

 *   ret(uvria_CCompCoaches_GetNumAvailableCoaches)=0..5 ret(uvria_XSYS_Random)=0..arg ret(uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex)=! ret(uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex.atributos)=0,0,1,2
 *   uvria_TCoachInfo_GetBestStats.primeira=0..5 uvria_TCoachInfo_GetBestStats.segunda=0..5 uvria_TCoachInfo_GetBestStats.terceira=0..5
 *   ret(uvria_CCompAgents_GetNumAvailableAgents)=0..5 ret(uvria_CCompAgents_GetAvailableAgentInfo)=! ret(uvria_CCompAgents_GetAvailableAgentInfo.pais)=0..30 */
void uvria_MCU_GenerateEmail(void)
{
    uvria_MensagemDaSemana m;
    uvria_letra titulo[256];
    int32_t turno = uvria_CSeason_GetCurrentTurn();
    if (uvria_CSeason_GetMessageShown(turno / 8) || turno == 0 || turno % 8) return;
    uvria_CSeason_GetCurMessage();          /* sobra da original */
    int32_t mensagem = UVRIA_MENSAGEM_ESTADIO;
    if (!uvria_CSeason_StadiumUnderConstruction()) {
        uvria_CSeason_IncMessage();
        mensagem = uvria_CSeason_GetCurMessage();
    }
    switch (mensagem) {
    case UVRIA_MENSAGEM_ESTADIO: mensagem_do_estadio(&m, titulo); break;
    case UVRIA_MENSAGEM_TREINADOR: if (!mensagem_do_treinador(&m, titulo)) return; break;
    case UVRIA_MENSAGEM_FINANCAS: mensagem_das_financas(&m, titulo); break;
    case UVRIA_MENSAGEM_AGENTE: if (!mensagem_do_agente(&m, titulo)) return; break;
    default: return;                        /* guarda: a original mandava um e-mail com lixo */
    }
    m.mensagem = (uint8_t)mensagem;
    uvria_CSeason_NewEmail(0xd, 0, 0, titulo, &m);
    uvria_CSeason_Save(false, NULL);
}
