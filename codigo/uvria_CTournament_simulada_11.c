/* Torneio da carreira: sorteia os números dos jogadores nas partidas que ninguém jogou. */
#include "uvria_CTournament_11.h"
#include "uvria_CTeamManagement.h"
#include "uvria_Partida_12.h"
#include "uvria_CSeason.h"
#include "uvria_CSeasonInfo.h"

UVRIA_JOGO(MC_tCurrentRoundUserScores) extern uvria_Rodada_11 uvria_MC_tCurrentRoundUserScores;
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_12 *sai, int32_t jogador, int32_t time, bool completo, void *rom, int32_t indice);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int32_t uvria_XMATH_InterpolateClamp(int32_t valor, int32_t a, int32_t b, int32_t inicio, int32_t fim);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern const uvria_SuspensoesTemporada *uvria_CSeason_GetSuspensionInfo(void);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern uvria_CSeasonMonthlyInfo *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN7CSeason13SuspendPlayerEP11TPlayerInfoP18TSeasonPlayerStatebi) extern void uvria_CSeason_SuspendPlayer(const uvria_Ficha_12 *jogador, uvria_TSeasonPlayerState *estado, bool vermelho, int32_t adversario);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv) extern int32_t uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(const uvria_SuspensoesTemporada *este);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo14IncYellowCardsEv) extern void uvria_CSeasonMonthlyInfo_IncYellowCards(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo11IncRedCardsEv) extern void uvria_CSeasonMonthlyInfo_IncRedCards(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement16CanSuspendPlayerEv) extern bool uvria_CTeamManagement_CanSuspendPlayer(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(const uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN11CMatchSetup17GetOpponentTeamIDEi) extern int32_t uvria_CMatchSetup_GetOpponentTeamID(int32_t jogador);

enum { UVRIA_TITULARES_11 = 11, UVRIA_NINGUEM_11 = -1, UVRIA_INDICE_AMISTOSO_11 = 10 };
enum { UVRIA_SETOR_GOL_11, UVRIA_SETOR_DEFESA_11, UVRIA_SETOR_MEIO_11, UVRIA_SETOR_ATAQUE_11 };
typedef struct { int32_t indices[UVRIA_JOGADORES_NO_TIME_11], total; } uvria_Candidatos_11;

static bool do_usuario(const uvria_NumerosDoTime_11 *numeros) { return numeros->time == uvria_CSeason_GetUserTeamID(); }
static int32_t procura(const uvria_NumerosDoTime_11 *numeros, int32_t id)
{
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++) if (numeros->jogadores[i].id == id) return i;
    return UVRIA_NINGUEM_11;
}

static void conta_jogo(uvria_NumerosDoJogador_11 *n) { n->jogos++; n->forma++; }
static void conta_titulares(uvria_NumerosDoTime_11 *numeros)
{
    if (do_usuario(numeros)) {
        const uvria_CTeamLineup *escala = uvria_CTeamManagement_GetLineup(uvria_CSeason_GetTeamManagement());
        if (!escala) return;
        for (int32_t i = 0; i < UVRIA_TITULARES_11; i++) {
            int32_t k = procura(numeros, uvria_CTeamLineup_GetID(escala, i));
            if (k != UVRIA_NINGUEM_11) conta_jogo(numeros->jogadores + k);
        }
        return;
    }
    for (int32_t i = 0, total = 0; i < UVRIA_JOGADORES_NO_TIME_11 && total < UVRIA_TITULARES_11; i++)
        if (numeros->jogadores[i].id != UVRIA_SEM_TIME_11) { conta_jogo(numeros->jogadores + i); total++; }
}
static bool sem_setores(const uvria_NumerosDoTime_11 *numeros)
{
    for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++) if (numeros->jogadores[i].posicao) return false;
    return true;
}
static int32_t sorteia_setor(void)
{
    int32_t n = uvria_XSYS_Random(20);
    return n < 12 ? UVRIA_SETOR_MEIO_11 : n < 18 ? UVRIA_SETOR_ATAQUE_11 : UVRIA_SETOR_DEFESA_11;
}

/* sorteia o setor até achar alguém dele que não seja "menos"; no time do usuário só valem os titulares */
static void junta_candidatos(const uvria_NumerosDoTime_11 *numeros, bool sem_setor, int32_t menos, uvria_Candidatos_11 *sai)
{
    do {
        int32_t setor = sem_setor ? UVRIA_SETOR_GOL_11 : sorteia_setor();
        sai->total = 0;
        if (do_usuario(numeros)) {
            const uvria_CTeamLineup *escala = uvria_CTeamManagement_GetLineup(uvria_CSeason_GetTeamManagement());
            for (int32_t i = 0; i < UVRIA_TITULARES_11; i++) {
                uvria_Ficha_12 ficha;
                if (uvria_CDataBase_GetPlayerInfo(&ficha, uvria_CTeamLineup_GetID(escala, i), -2, true, NULL, -1) != 1) continue;
                if (ficha.id != menos && ficha.setor == setor) sai->indices[sai->total++] = procura(numeros, ficha.id);
            }
        } else {
            for (int32_t i = 0; i < UVRIA_JOGADORES_NO_TIME_11; i++)
                if (numeros->jogadores[i].id != menos && numeros->jogadores[i].posicao == setor) sai->indices[sai->total++] = i;
        }
    } while (!sai->total);
}

/* quem está acima da média do setor sai em 2 de cada 3 sorteios; os outros, em 1 de cada 3 */
static bool passe_vale(const uvria_NumerosDoTime_11 *numeros, const uvria_NumerosDoJogador_11 *n, int32_t autor)
{
    if (n->id == autor) return false;
    if (do_usuario(numeros)) return true;
    bool acima = n->nota > numeros->media[n->posicao];
    return (uvria_XSYS_Random(3) != 0) == acima;
}
static void sorteia_passe(uvria_NumerosDoTime_11 *numeros, bool sem_setor, int32_t autor, int32_t por_passe)
{
    uvria_Candidatos_11 lista;
    junta_candidatos(numeros, sem_setor, autor, &lista);
    for (;;) {
        int32_t k = lista.indices[uvria_XSYS_Random(lista.total)];
        if (k == UVRIA_NINGUEM_11) return;          /* guarda: a original olhava a memória antes da lista */
        uvria_NumerosDoJogador_11 *n = numeros->jogadores + k;
        if (!passe_vale(numeros, n, autor)) continue;
        n->assistencias++;
        n->forma = (uint8_t)(n->forma + por_passe);
        return;
    }
}
static uvria_NumerosDoJogador_11 *sorteia_punido(uvria_NumerosDoTime_11 *numeros, bool sem_setor)
{
    uvria_Candidatos_11 lista;
    junta_candidatos(numeros, sem_setor, UVRIA_NINGUEM_11, &lista);
    int32_t k = lista.indices[uvria_XSYS_Random(lista.total)];
    return k == UVRIA_NINGUEM_11 ? NULL : numeros->jogadores + k;
}

static void amarelo_do_usuario(int32_t id)
{
    uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), id);
    int32_t torneio = uvria_CSeason_GetActiveTournamentIndex();
    if (!estado) return;                            /* guarda: a original usava ponteiro nulo */
    if (torneio != UVRIA_INDICE_AMISTOSO_11) estado->amarelos[torneio]++;
    int32_t amarelos = estado->amarelos[torneio];
    if (uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(uvria_CSeason_GetSuspensionInfo()) <= amarelos) {
        uvria_Ficha_12 ficha;
        if (uvria_CTeamManagement_CanSuspendPlayer(uvria_CSeason_GetTeamManagement()) == 1 && uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1) == 1)
            uvria_CSeason_SuspendPlayer(&ficha, estado, false, uvria_CMatchSetup_GetOpponentTeamID(0));
    }
    uvria_CSeasonMonthlyInfo_IncYellowCards(uvria_CSeason_GetMonthlyInfo());
}
static void vermelho_do_usuario(int32_t id)
{
    uvria_Ficha_12 ficha;
    if (uvria_CTeamManagement_CanSuspendPlayer(uvria_CSeason_GetTeamManagement()) != 1) return;
    if (uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1) != 1) return;
    uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), id);
    uvria_CSeason_SuspendPlayer(&ficha, estado, true, uvria_CMatchSetup_GetOpponentTeamID(0));
    uvria_CSeasonMonthlyInfo_IncRedCards(uvria_CSeason_GetMonthlyInfo());
}

/* _ZN11CTournament31UpdateSimulatedGamesPlayerStatsEP19TTournamentTeamStatiiiiiib @00353800 : os gols já têm autor; passes e cartões saem no sorteio

 * numeros.media=0..99 numeros.jogadores.nota=0..99 ret(uvria_CTeamLineup_GetID)=1..32 uvria_CDataBase_GetPlayerInfo.sai.id=1..32 uvria_CDataBase_GetPlayerInfo.sai.setor=0..3 ret(uvria_CDataBase_GetPlayerInfo)=1,1,1,0 ret(uvria_XSYS_Random)=0..arg
 * uvria_MC_tCurrentRoundUserScores.autores=[4] uvria_MC_tCurrentRoundUserScores.autores.gols=[4] uvria_MC_tCurrentRoundUserScores.autores.gols.jogador=1..33 ret(uvria_CSeason_GetActiveTournamentIndex)=0..10 ret(uvria_CTeamManagement_CanSuspendPlayer)=0,1,1
 * ret(uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension)=0..5 ret(uvria_CTeamManagement_GetSeasonPlayerStateByID)=! ret(uvria_CTeamManagement_GetSeasonPlayerStateByID.amarelos)=0..5 */
void uvria_CTournament_UpdateSimulatedGamesPlayerStats(uvria_Torneio_11 *este, uvria_NumerosDoTime_11 *numeros, int32_t lugar, int32_t sobra, int32_t gols, int32_t amarelos, int32_t vermelhos, int32_t adversario, bool sobra_2)
{
    (void)sobra; (void)sobra_2;
    if (!este->conta_numeros) return;
    int32_t folga = uvria_CDataBase_GetTeamRating(numeros->time);
    folga -= uvria_CDataBase_GetTeamRating(adversario);
    int32_t por_gol = uvria_XMATH_InterpolateClamp(folga, 0, 15, 2, 5), por_passe = uvria_XMATH_InterpolateClamp(folga, 0, 15, 1, 3);
    uvria_XMATH_InterpolateClamp(folga, 0, 15, 2, 4);       /* sobra da original */
    conta_titulares(numeros);
    bool sem_setor = sem_setores(numeros);
    for (int32_t i = 0; i < gols; i++) {
        int32_t k = procura(numeros, uvria_MC_tCurrentRoundUserScores.autores[lugar].gols[i].jogador);
        if (k == UVRIA_NINGUEM_11) continue;
        numeros->jogadores[k].gols++;
        numeros->jogadores[k].forma = (uint8_t)(numeros->jogadores[k].forma + por_gol);
    }
    for (int32_t i = 0; i < gols; i++) sorteia_passe(numeros, sem_setor, uvria_MC_tCurrentRoundUserScores.autores[lugar].gols[i].jogador, por_passe);
    for (int32_t i = 0; i < amarelos; i++) {
        uvria_NumerosDoJogador_11 *n = sorteia_punido(numeros, sem_setor);
        if (!n) continue;
        n->amarelos++;
        n->forma--;
        if (do_usuario(numeros)) amarelo_do_usuario(n->id);
    }
    for (int32_t i = 0; i < vermelhos; i++) {
        uvria_NumerosDoJogador_11 *n = sorteia_punido(numeros, sem_setor);
        if (!n) continue;
        n->vermelhos++;
        n->forma -= 3;
        if (do_usuario(numeros)) vermelho_do_usuario(n->id);
    }
}
