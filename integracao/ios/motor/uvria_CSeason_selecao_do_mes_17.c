/* Temporada: a seleção do mês. */
#include "uvria_CSeason_16.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN11CTournament14GetLeagueTableEv) extern uvria_CLeagueTable *uvria_CTournament_GetLeagueTable(uvria_CTournament *este);
UVRIA_JOGO(_ZN12CLeagueTable26GetLeagueTableEntryByIndexEi) extern const uvria_LinhaDaTabela_16 *uvria_CLeagueTable_GetLeagueTableEntryByIndex(uvria_CLeagueTable *este, int32_t lugar);
UVRIA_JOGO(_Z38MCU_InsertionSortTTournamentPlayerStatP21TTournamentPlayerStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentPlayerStat(uvria_EstatDoJogador_16 *jogadores, int32_t total, int32_t (*nota)(uvria_EstatDoJogador_16 *));
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN12CLeagueTable11GetNumTeamsEv) extern uint8_t uvria_CLeagueTable_GetNumTeams(uvria_CLeagueTable *tabela);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament8GetStatsEv) extern uvria_EstatDoTime_16 *uvria_CTournament_GetStats(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetTeamStatsEi) extern uvria_EstatDoTime_16 *uvria_CTournament_GetTeamStats(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_Z36MCU_InsertionSortTTournamentTeamStatP19TTournamentTeamStatiPFiS0_E) extern void uvria_MCU_InsertionSortTTournamentTeamStat(uvria_EstatDoTime_16 *times, int32_t total, int32_t (*nota)(uvria_EstatDoTime_16 *));
UVRIA_JOGO(_Z24MCU_GetMonthlyTeamRatingP19TTournamentTeamStat) extern int32_t uvria_MCU_GetMonthlyTeamRating(uvria_EstatDoTime_16 *time);
UVRIA_JOGO(_Z26MCU_GetMonthlyPlayerRatingP21TTournamentPlayerStat) extern int32_t uvria_MCU_GetMonthlyPlayerRating(uvria_EstatDoJogador_16 *jogador);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_Z23PU_IsPositionEquivalent15EPlayerPositionS_) extern bool uvria_PU_IsPositionEquivalent(int32_t a, int32_t b);
UVRIA_JOGO(FS_iFormationPlayerPos) extern const int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_Z29MCU_GetEndOfTheYearEmailMonth9ESeasonID) extern int32_t uvria_MCU_GetEndOfTheYearEmailMonth(int32_t temporada);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, ...);

#define T uvria_temporada
enum { UVRIA_TITULARES = 11, UVRIA_ELENCO = 32, UVRIA_TIMES_DA_LIGA = 48, UVRIA_NINGUEM = 0xffff };
typedef struct { int32_t mes, formacao, jogadores[UVRIA_TITULARES], times[UVRIA_TITULARES]; } uvria_SelecaoDoMes_17;
UVRIA_TAMANHO_FIXO(uvria_SelecaoDoMes_17, 0x60);
/* os times da liga em ordem de campanha: o terço de cima cede mais jogadores */
typedef struct {
    int32_t terco, resto, meio, limite;
    int32_t cotas[UVRIA_TIMES_DA_LIGA], cedidos[UVRIA_TIMES_DA_LIGA];
    bool tentados[UVRIA_TIMES_DA_LIGA];
} uvria_Sorteio_17;

static bool uvria_todos_cheios(const uvria_Sorteio_17 *s, int32_t de, int32_t ate)
{
    for (int i = de; i < ate; i++) if (!s->tentados[i] && s->cotas[i] > s->cedidos[i]) return false;
    return true;
}
static void uvria_melhores_do_time(uvria_CTournament *liga, int32_t time, uvria_EstatDoJogador_16 *jogadores)
{
    memcpy(jogadores, uvria_CTournament_GetTeamStats(liga, time)->jogadores, UVRIA_ELENCO * sizeof *jogadores);
    uvria_MCU_InsertionSortTTournamentPlayerStat(jogadores, UVRIA_ELENCO, uvria_MCU_GetMonthlyPlayerRating);
}
/* o time do usuário entra primeiro, com a cota do lugar dele */
static void uvria_poe_os_do_usuario(uvria_CTournament *liga, const uvria_Sorteio_17 *s, int32_t lugar, uvria_SelecaoDoMes_17 *selecao, bool *ocupada)
{
    uvria_EstatDoJogador_16 jogadores[UVRIA_ELENCO];
    const int32_t time = T->time_do_usuario;
    int32_t cota = lugar == 0 ? uvria_XSYS_Random(2) + 3 : lugar < s->terco ? 3 : lugar < s->meio ? 2 : uvria_XSYS_Random(2);
    uvria_melhores_do_time(liga, time, jogadores);
    for (int i = 0; i < cota; i++) {
        uvria_Ficha_16 ficha;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, jogadores[i].id, -2, true, NULL, -1) != 1) continue;
        for (int j = 0; j < UVRIA_TITULARES; j++) {
            if (ocupada[j] || uvria_PU_IsPositionEquivalent(ficha.posicao_no_time, uvria_FS_iFormationPlayerPos[selecao->formacao][j]) != 1) continue;
            selecao->jogadores[j] = jogadores[i].id;
            selecao->times[j] = time;
            ocupada[j] = true;
            break;
        }
    }
}
/* o melhor do time que joga na posição e ainda não entrou */
static bool uvria_poe_do_time(uvria_CTournament *liga, int32_t time, int vaga, uvria_SelecaoDoMes_17 *selecao)
{
    uvria_EstatDoJogador_16 jogadores[UVRIA_ELENCO];
    uvria_melhores_do_time(liga, time, jogadores);
    for (int i = 0; i < UVRIA_ELENCO; i++) {
        uvria_Ficha_16 ficha;
        bool repetido = false;
        if (jogadores[i].id == UVRIA_NINGUEM) continue;
        for (int j = 0; j < vaga && !repetido; j++) repetido = selecao->jogadores[j] == jogadores[i].id;
        if (repetido || uvria_CDataBase_GetPlayerInfo(&ficha, jogadores[i].id, -2, true, NULL, -1) != 1
            || !uvria_PU_IsPositionEquivalent(ficha.posicao_no_time, uvria_FS_iFormationPlayerPos[selecao->formacao][vaga])) continue;
        selecao->jogadores[vaga] = jogadores[i].id;
        selecao->times[vaga] = time;
        return true;
    }
    return false;
}
/* sorteia times até um deles ter quem ponha na vaga; false = não sobrou time */
static bool uvria_preenche_vaga(uvria_CTournament *liga, const uvria_EstatDoTime_16 *times, uvria_Sorteio_17 *s, int32_t usuario, int vaga, uvria_SelecaoDoMes_17 *selecao)
{
    bool de_cima = true;
    int32_t qual;
    memset(s->tentados, 0, sizeof s->tentados);
    if (usuario >= 0) s->tentados[usuario] = true;
    for (;;) {
        do {
            if (de_cima && !uvria_todos_cheios(s, 0, s->terco)) qual = uvria_XSYS_Random(s->terco);
            else {
                if (!de_cima && uvria_todos_cheios(s, s->terco, s->limite)) return false;
                qual = uvria_XSYS_Random(s->resto) + s->terco;
                de_cima = false;
            }
        } while (qual == usuario || s->tentados[qual] || s->cotas[qual] <= s->cedidos[qual]);
        s->tentados[qual] = true;
        if (!uvria_poe_do_time(liga, times[qual].time, vaga, selecao)) continue;
        s->cedidos[qual]++;
        return true;
    }
}
static bool uvria_monta_selecao(uvria_CTournament *liga, const uvria_EstatDoTime_16 *times, int32_t total, uvria_SelecaoDoMes_17 *selecao)
{
    static const int32_t formacoes[3] = {0, 1, 7};
    bool ocupada[UVRIA_TITULARES] = {0};
    uvria_Sorteio_17 s;
    int32_t usuario = -1;
    s.terco = uvria_CTournament_GetNumStartingTeams(liga) / 3;
    s.limite = uvria_CTournament_GetNumStartingTeams(liga);
    s.resto = s.limite - s.terco;
    s.meio = s.terco + s.resto / 2;
    memset(s.cedidos, 0, sizeof s.cedidos);
    selecao->formacao = formacoes[uvria_XSYS_Random(3)];
    s.cotas[0] = uvria_XSYS_Random(2) + 3;
    for (int i = 1; i < UVRIA_TIMES_DA_LIGA; i++) s.cotas[i] = i < s.terco ? 3 : i < s.meio ? 2 : 1;
    for (int i = 0; i < total && usuario < 0; i++) if (times[i].time == T->time_do_usuario) usuario = i;
    if (usuario >= 0) uvria_poe_os_do_usuario(liga, &s, usuario, selecao, ocupada);
    for (int i = 0; i < UVRIA_TITULARES; i++) if (!ocupada[i] && !uvria_preenche_vaga(liga, times, &s, usuario, i, selecao)) return false;
    return true;
}

/* _ZN7CSeason23CalculateTeamOfTheMonthEv @0033276c : a seleção do mês sai dos melhores de cada time e vai por mensagem. Corrigido: a original só zera quantos jogadores o terço de cima já cedeu; os outros times começam com o que havia na pilha */
void uvria_CSeason_CalculateTeamOfTheMonth(void)
{
    uvria_EstatDoTime_16 times[UVRIA_TIMES_DA_LIGA];
    uvria_SelecaoDoMes_17 selecao;
    uvria_CTournament *liga = T->torneios[0];
    memset(&selecao, 0xff, sizeof selecao);
    uvria_CLeagueTable *tabela = uvria_CTournament_GetLeagueTable(liga);
    int32_t total = uvria_CLeagueTable_GetNumTeams(tabela);
    memcpy(times, uvria_CTournament_GetStats(liga), (uint32_t)total * sizeof *times);
    uvria_MCU_InsertionSortTTournamentTeamStat(times, total, uvria_MCU_GetMonthlyTeamRating);
    if (!uvria_CLeagueTable_GetLeagueTableEntryByIndex(tabela, 0)->jogos) return;
    while (!uvria_monta_selecao(liga, times, total, &selecao)) {}
    selecao.mes = uvria_CSeasonSchedule_GetCurrentDate(&T->calendario).mes;
    bool fim_do_ano = selecao.mes == uvria_MCU_GetEndOfTheYearEmailMonth(T->temporada);
    uvria_CSeason_NewEmail(6, 1, 0, uvria_FTSstring(fim_do_ano ? 0x834 : 0x828), &selecao);
}
