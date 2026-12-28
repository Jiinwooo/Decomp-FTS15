/* Temporada: os placares da rodada que o jogo simula, com quem fez cada gol. */
#include "uvria_CSeason_16.h"
#include "uvria_Torneio_11.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(MC_tCurrentRoundUserScores) extern uvria_Rodada_11 uvria_MC_tCurrentRoundUserScores;
typedef struct {
    uint8_t cabem_times, cabem_grupos, total, grupos;
    uint16_t *times;
    uint8_t *gols, *times_por_grupo;
} uvria_RodadaBasica_17;                /* TTournamentRoundInfoBasic */
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ev) extern uvria_RodadaBasica_17 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_17 *este);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_17 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_17 *este);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(uvria_CTournament *este, uvria_RodadaBasica_17 *sai);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament14GetUpdateStatsEv) extern bool uvria_CTournament_GetUpdateStats(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern uvria_EstatDoTime_16 *uvria_CTournament_GetTeamStats(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_partida(int32_t jogos);
UVRIA_JOGO(_ZN7CSeason13GenerateScoreEiiiRhS0_) extern void uvria_CSeason_GenerateScore(int32_t rodada, int32_t casa, int32_t fora, uint8_t *gols_casa, uint8_t *gols_fora);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN15CSeasonSchedule18GetCurrentTurnInfoEv) extern const uvria_TTurnInfo *uvria_CSeasonSchedule_GetCurrentTurnInfo(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);

#define T uvria_temporada
#define R uvria_MC_tCurrentRoundUserScores
enum { UVRIA_TITULARES = 11, UVRIA_ELENCO = 32 };

static uvria_CTournament *uvria_torneio_do_turno(void)
{
    return uvria_CSeason_GetSpecificTournament_partida(uvria_CSeasonSchedule_GetCurrentTurnInfo(&T->calendario)->jogos);
}
static int32_t uvria_sorteia_setor(bool sem_setores)
{
    if (sem_setores) return 0;
    int32_t sorteio = uvria_XSYS_Random(20);
    return sorteio < 12 ? 3 : sorteio < 18 ? 2 : 1;
}
/* quem do setor pode ter feito o gol: do usuário, só os titulares; -1 = titular sem números no torneio */
static int32_t uvria_candidatos(const uvria_EstatDoTime_16 *numeros, bool do_usuario, int32_t setor, int32_t *lista)
{
    int32_t total = 0;
    if (!do_usuario) {
        for (int i = 0; i < UVRIA_ELENCO; i++) if (numeros->jogadores[i].setor == setor) lista[total++] = i;
        return total;
    }
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(&T->gestao);
    for (int i = 0; i < UVRIA_TITULARES; i++) {
        uvria_Ficha_16 ficha;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, uvria_CTeamLineup_GetID(escalacao, i), -2, true, NULL, -1) != 1 || ficha.setor != setor) continue;
        int32_t qual = -1;
        for (int j = 0; j < UVRIA_ELENCO && qual < 0; j++) if (numeros->jogadores[j].id == ficha.id) qual = j;
        lista[total++] = qual;
    }
    return total;
}
/* fora do time do usuário, quem já passou da média do setor tem duas chances em três; os outros, uma */
static uint16_t uvria_sorteia_autor(const uvria_EstatDoTime_16 *numeros, int32_t time)
{
    const bool do_usuario = time == T->time_do_usuario;
    bool sem_setores = true;
    int32_t lista[UVRIA_ELENCO], total;
    for (int i = 0; i < UVRIA_ELENCO && sem_setores; i++) sem_setores = !numeros->jogadores[i].setor;
    do total = uvria_candidatos(numeros, do_usuario, uvria_sorteia_setor(sem_setores), lista); while (!total);
    int32_t qual = lista[uvria_XSYS_Random(total)];
    while (!do_usuario) {
        const uvria_EstatDoJogador_16 *jogador = &numeros->jogadores[qual];
        bool acima = jogador->gols > numeros->por_setor[jogador->setor];
        if (acima == (uvria_XSYS_Random(3) != 0)) break;
        qual = lista[uvria_XSYS_Random(total)];
    }
    return qual < 0 ? UVRIA_SEM_TIME_11 : numeros->jogadores[qual].id;
}
static void uvria_sorteia_gols(int lado)
{
    const int gols = R.gols[lado];
    for (int i = 0; i < gols; i++) {
        uvria_Gol_11 *gol = &R.autores[lado].gols[i];
        gol->desconhecido_2 = (uint8_t)(uvria_XSYS_Random(90) + 1);      /* o minuto */
        if (uvria_CTournament_GetUpdateStats(uvria_torneio_do_turno()) != 1) continue;
        const uvria_EstatDoTime_16 *numeros = uvria_CTournament_GetTeamStats(uvria_torneio_do_turno(), R.times[lado]);
        if (numeros) gol->jogador = uvria_sorteia_autor(numeros, R.times[lado]);
    }
}

/* _ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo @00334df4 : o jogo do usuário traz o placar pronto; os outros são sorteados. Guarda: titular sem números no torneio fica sem nome; a original lê antes da lista. Defeito original: se nenhum jogador serve, não termina
*/
void uvria_CSeason_GenerateCurrentTurnScores(const uvria_PlacarDoUsuario_16 *do_usuario)
{
    uvria_RodadaBasica_17 rodada;
    uvria_TTournamentRoundInfoBasic_cria_vazia(&rodada);
    uvria_CTournament_GetCurRoundInfo(uvria_torneio_do_turno(), &rodada);
    R.total = rodada.total;
    R.grupos = rodada.grupos;
    for (int i = 0; i < rodada.total; i++) {
        R.times[i] = rodada.times[i];
        R.gols[i] = rodada.gols[i];
        R.resultado[i] = 0;
    }
    for (int i = 0; i < rodada.grupos; i++) R.times_por_grupo[i] = rodada.times_por_grupo[i];
    for (int i = 0; i < R.total; i += 2) {
        const int j = i + 1;
        if (j >= R.total) {
            R.gols[i] = 0;
            continue;
        }
        const uint16_t casa = R.times[i], fora = R.times[j];
        if ((casa & fora) == UVRIA_SEM_TIME_11) {
            R.gols[i] = R.gols[j] = 0;
            continue;
        }
        uvria_CDataBase_IsTeamIDValid(casa);
        uvria_CDataBase_IsTeamIDValid(fora);
        if (do_usuario && (int16_t)R.times[i] == do_usuario->casa && (int16_t)R.times[j] == do_usuario->fora) {
            R.gols[i] = do_usuario->gols[0];
            R.gols[j] = do_usuario->gols[1];
        } else {
            uint8_t gols_casa, gols_fora;
            uvria_CSeason_GenerateScore(uvria_CTournament_GetCurRound(uvria_torneio_do_turno()), R.times[i], R.times[j], &gols_casa, &gols_fora);
            R.gols[i] = gols_casa;
            R.gols[j] = gols_fora;
        }
        uvria_sorteia_gols(i);
        uvria_sorteia_gols(j);
    }
    uvria_TTournamentRoundInfoBasic_destroi(&rodada);
}
