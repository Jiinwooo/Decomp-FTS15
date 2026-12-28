/* Temporada: proposta de emprego e troca de clube. */
#include "uvria_CSeason_16.h"
#include "uvria_CClubHistory_11.h"
#include "uvria_Contratados_11.h"
#include "uvria_CTransferHistory.h"

typedef struct { int32_t id, total, desconhecido_8[2]; uint16_t times[96]; uint8_t desconhecido_d0[0x130 - 0xd0]; } uvria_TorneioGerado_16;     /* TTournamentGeneratedInfo */
UVRIA_TAMANHO_FIXO(uvria_TorneioGerado_16, 0x130);

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(const uvria_CTournament *este, int32_t time);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoTemporada_16 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGerado_16 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeasonSchedule_GetCurrentDate(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_ZN12CCompCoachesC2EPS_) extern uvria_CCompCoaches *uvria_CCompCoaches_cria_copia(uvria_CCompCoaches *este, const uvria_CCompCoaches *outro);
UVRIA_JOGO(_ZN11CCompAgentsC2EPS_) extern uvria_CCompAgents *uvria_CCompAgents_cria_copia(uvria_CCompAgents *este, const uvria_CCompAgents *outro);
UVRIA_JOGO(_ZN12CClubHistoryC1EPS_) extern uvria_CClubHistory *uvria_CClubHistory_copia(uvria_CClubHistory *este, const uvria_CClubHistory *outro);
UVRIA_JOGO(_ZN16CTransferHistoryC2EPS_) extern uvria_CTransferHistory *uvria_CTransferHistory_copia(uvria_CTransferHistory *este, const uvria_CTransferHistory *outro);
UVRIA_JOGO(_ZN7CSeason12FreePointersEv) extern void uvria_CSeason_FreePointers(void);
UVRIA_JOGO(_ZN7CSeason9NewSeasonEib9ESeasonIDiiibb) extern void uvria_CSeason_NewSeason(int32_t semente, bool tecnico, int32_t temporada, int32_t ano, int32_t time, int32_t jogos, bool a, bool premios);
UVRIA_JOGO(_ZN7CSeason9SimSeasonE12EMatchResult9CDateInfo) extern void uvria_CSeason_SimSeason(int32_t escolha, uvria_CDateInfo limite);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament10HasStartedEv) extern bool uvria_CTournament_HasStarted(const uvria_CTournament *este);
UVRIA_JOGO(_ZN12CCompFinance10GetBalanceEv) extern int32_t uvria_CCompFinance_GetBalance(const uvria_CCompFinance *financas);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t moeda, int32_t precisao, bool sinal);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo) extern void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t time, int32_t tipo, uvria_Temporada_16 *temporada, void *personalizado, uvria_Ficha_16 *jogadores);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetBestPlayerER11TPlayerInfo10EPlayerPos) extern bool uvria_CTeamLineup_GetBestPlayer_setor(uvria_CTeamLineup *este, uvria_Ficha_16 *sai, int32_t setor);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int32_t vaga, bool recarrega);
UVRIA_JOGO(_ZN12CCompCoachesD1Ev) extern uvria_CCompCoaches *uvria_CCompCoaches_destroi(uvria_CCompCoaches *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN11CCompAgentsD2Ev) extern uvria_CCompAgents *uvria_CCompAgents_destroi(uvria_CCompAgents *este);
UVRIA_JOGO(_ZN12CClubHistoryD2Ev) extern uvria_CClubHistory *uvria_CClubHistory_destroi(uvria_CClubHistory *este);
UVRIA_JOGO(_ZN16CTransferHistoryD1Ev) extern uvria_CTransferHistory *uvria_CTransferHistory_destroi(uvria_CTransferHistory *este);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(MC_bChangeJobs) extern bool uvria_MC_bChangeJobs;
UVRIA_JOGO(_ZN7CSeason22ResetMonthlyObjectivesEv) extern void uvria_CSeason_ResetMonthlyObjectives(void);
UVRIA_JOGO(_ZN7CSeason20SetMonthlyObjectivesEbbb) extern void uvria_CSeason_SetMonthlyObjectives(bool avancar, bool avisar, bool inicial);
UVRIA_JOGO(_ZN12CCompFinanceC2EPS_) extern uvria_CCompFinance *uvria_CCompFinance_cria_copia(uvria_CCompFinance *este, const uvria_CCompFinance *outro);
UVRIA_JOGO(_ZN7CSeason19SetSeasonObjectivesEv) extern void uvria_CSeason_SetSeasonObjectives(void);
UVRIA_JOGO(_ZN12CCompFinanceD2Ev) extern uvria_CCompFinance *uvria_CCompFinance_destroi(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN11CCompEmails11ClearEmailsEv) extern void uvria_CCompEmails_ClearEmails(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN7CSeason16ResetStadiumInfoEv) extern void uvria_CSeason_ResetStadiumInfo(void);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_JOGO_LIGA = 1, UVRIA_JOGO_COPA = 2, UVRIA_JOGO_CONTINENTAL = 4, UVRIA_JOGO_CONTINENTAL_B = 8, UVRIA_JOGO_SUPERCOPA = 0x40, UVRIA_JOGO_SUPERCOPA_CONTINENTAL = 0x80,
       UVRIA_JOGO_AMISTOSO = 0x1000, UVRIA_JOGO_ELIMINATORIAS = 0x2000 };

/* a divisão do time do usuário na árvore das ligas; -1 = não está em nenhuma */
static int32_t uvria_divisao_na_arvore(const uvria_ArvoreLigas *a, int32_t time)
{
    for (int i = 0; i < a->quantas; i++)
        for (int j = 0; j < a->contagens[i]; j++)
            if (a->times[i][j] == time) return i;
    return -1;
}
static int32_t uvria_divisao_do_usuario(void)
{
    if (!T->modo_tecnico) return (uint16_t)T->arvore_avulsa;
    return uvria_divisao_na_arvore(&T->arvores[T->temporada], T->time_do_usuario);
}

static bool uvria_de_selecoes(int32_t temporada)
{
    return temporada >= 9 && temporada <= 18;
}
static int32_t uvria_divisao_do_time(int32_t time)
{
    return T->modo_tecnico ? uvria_divisao_na_arvore(&T->arvores[T->temporada], time) : (uint16_t)T->arvore_avulsa;
}
static void uvria_zera_resumo(void)
{
    T->posicao = 0xff;
    T->venceu_copa = false;
    memset(T->desconhecido_11b6, 0, sizeof T->desconhecido_11b6);
    T->venceu_continental = T->venceu_continental_b = false;
    memset(T->desconhecido_11bd, 0, sizeof T->desconhecido_11bd);
    memset(T->desconhecido_11c5, 0, sizeof T->desconhecido_11c5);
    T->ultima_fase_copa = T->ultima_fase_continental = T->ultima_fase_continental_b = 0;
    T->venceu_supercopa = T->venceu_supercopa_continental = T->promovido = T->rebaixado = false;
    T->campeao_nacional = T->campeao_continental = T->classificado_continental = T->classificado_continental_b = false;
    for (int i = 0; i < 3; i++) T->promovidos[i] = T->rebaixados[i] = 0;
}
/* o que o técnico leva de um clube para o outro */
typedef struct {
    uvria_CCompCoaches treinadores;
    uvria_CCompAgents agentes;
    uvria_CClubHistory clubes;
    uvria_CTransferHistory transferencias;
} uvria_Bagagem;
static void uvria_guarda_bagagem(uvria_Bagagem *b)
{
    uvria_CCompCoaches_cria_copia(&b->treinadores, T->modo_tecnico ? T->treinadores : NULL);
    uvria_CCompAgents_cria_copia(&b->agentes, T->modo_tecnico ? T->agentes : NULL);
    uvria_CClubHistory_copia(&b->clubes, T->modo_tecnico ? T->historico_clubes : NULL);
    uvria_CTransferHistory_copia(&b->transferencias, T->modo_tecnico ? T->historico_transferencias : NULL);
}
static void uvria_devolve_bagagem(const uvria_Bagagem *b)
{
    if (T->treinadores) uvria_apaga(uvria_CCompCoaches_destroi(T->treinadores));
    T->treinadores = uvria_CCompCoaches_cria_copia(uvria_novo(sizeof(uvria_CCompCoaches), 0, 0), &b->treinadores);
    if (T->agentes) uvria_apaga(uvria_CCompAgents_destroi(T->agentes));
    T->agentes = uvria_CCompAgents_cria_copia(uvria_novo(sizeof(uvria_CCompAgents), 0, 0), &b->agentes);
    if (T->historico_clubes) uvria_apaga(uvria_CClubHistory_destroi(T->historico_clubes));
    T->historico_clubes = uvria_CClubHistory_copia(uvria_novo(sizeof(uvria_CClubHistory), 0, 0), &b->clubes);
    if (T->historico_transferencias) uvria_apaga(uvria_CTransferHistory_destroi(T->historico_transferencias));
    T->historico_transferencias = uvria_CTransferHistory_copia(uvria_novo(sizeof(uvria_CTransferHistory), 0, 0), &b->transferencias);
}
static void uvria_destroi_bagagem(uvria_Bagagem *b)
{
    uvria_CTransferHistory_destroi(&b->transferencias);
    uvria_CClubHistory_destroi(&b->clubes);
    uvria_CCompAgents_destroi(&b->agentes);
    uvria_CCompCoaches_destroi(&b->treinadores);
}
/* o time está na continental da carreira em curso ou, se ela não tem uma, na que o jogo sorteou para a temporada nova */
static bool uvria_joga_continental(int32_t temporada, int lugar, int32_t time)
{
    if (T->torneios[lugar]) return uvria_CTournament_DidTeamEnter(T->torneios[lugar], time);
    int32_t id = uvria_MC_tSeasonInfo[temporada].torneios[0][0][lugar];        /* nestes dois a tabela e a memória têm a mesma ordem */
    if (id == -1) return false;
    const uvria_TorneioGerado_16 *g = &uvria_MC_tTournamentGeneratedInfo[id];
    for (int i = 0; i < g->total; i++)
        if (g->times[i] == time) return true;
    return false;
}
static int32_t uvria_jogos_do_clube(int32_t temporada, int32_t time)
{
    int32_t jogos = UVRIA_JOGO_LIGA | UVRIA_JOGO_COPA | UVRIA_JOGO_AMISTOSO;
    if (uvria_joga_continental(temporada, UVRIA_LUGAR_LIGA_CONTINENTAL_16, time)) jogos |= UVRIA_JOGO_CONTINENTAL;
    if (uvria_joga_continental(temporada, UVRIA_LUGAR_LIGA_CONTINENTAL_B_16, time)) jogos |= UVRIA_JOGO_CONTINENTAL_B;
    return jogos;
}
static int32_t uvria_jogos_da_selecao(int32_t temporada)
{
    switch ((T->ano_inicial + T->temporadas) & 3) {
    case 0: return UVRIA_JOGO_AMISTOSO | UVRIA_JOGO_ELIMINATORIAS;
    case 2: return temporada == 11 ? UVRIA_JOGO_AMISTOSO : UVRIA_JOGO_AMISTOSO | UVRIA_JOGO_ELIMINATORIAS;
    default: return UVRIA_JOGO_AMISTOSO | UVRIA_JOGO_CONTINENTAL;
    }
}

/* _ZN7CSeason21JobOfferFindExtraInfoER13TJobOfferInfo @003379c8 : simula a carreira no clube que ofereceu o emprego, para mostrar posição, saldo e craques, e volta à atual
*/
void uvria_CSeason_JobOfferFindExtraInfo(uvria_OfertaDeEmprego_16 *oferta)
{
    bool mesma = uvria_divisao_do_usuario() == uvria_divisao_do_time(oferta->time);
    if (mesma) oferta->posicao = uvria_CTournament_GetTeamLeaguePos(T->torneios[UVRIA_LUGAR_LIGA_16], oferta->time);
    (void)uvria_CSeasonSchedule_GetCurrentTurn(&T->calendario);
    int32_t temporada = oferta->temporada, ano = T->temporadas;
    int32_t jogos = uvria_jogos_do_clube(temporada, oferta->time);
    uvria_CDateInfo hoje = uvria_CSeasonSchedule_GetCurrentDate(&T->calendario);
    uvria_Bagagem bagagem;
    uvria_guarda_bagagem(&bagagem);
    uvria_CSeason_FreePointers();
    uvria_CSeason_NewSeason(oferta->semana, true, temporada, ano, oferta->time, jogos, false, true);
    uvria_CSeason_SimSeason(3, hoje);
    oferta->data = hoje;
    uvria_CTournament *liga = T->torneios[UVRIA_LUGAR_LIGA_16];
    oferta->liga = uvria_CTournament_GetID(liga);
    if (!mesma) oferta->posicao = uvria_CTournament_HasStarted(liga) ? uvria_CTournament_GetTeamLeaguePos(liga, oferta->time) : -1;
    int32_t saldo = T->modo_tecnico && !uvria_de_selecoes(T->temporada) ? uvria_CCompFinance_GetBalance(T->financas) : 0;
    uvria_xsnprintf(oferta->saldo, UVRIA_CABEM(oferta->saldo), u"%s", uvria_FESU_GetMoneyString(saldo, 3, 2, -1, true));
    oferta->competicoes = T->competicoes_atuais;
    oferta->temporada = T->temporada;
    oferta->divisao = uvria_divisao_do_time(oferta->time);
    oferta->ano_do_ciclo = (T->temporadas + T->ano_inicial) & 3;
    uvria_CTeamManagement gestao;
    uvria_CTeamManagement_cria(&gestao);
    uvria_CTeamManagement_SetDefaults(&gestao, oferta->time, 1, T, NULL, NULL);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(&gestao);
    for (int i = 0; i < 4; i++) uvria_CTeamLineup_GetBestPlayer_setor(escalacao, &oferta->craques[i], i);
    uvria_CSeason_FreePointers();
    uvria_CSeason_Load(1, true);
    uvria_devolve_bagagem(&bagagem);
    uvria_CTeamManagement_destroi(&gestao);
    uvria_destroi_bagagem(&bagagem);
}

/* _ZN7CSeason9ChangeJobEi9ESeasonIDi9CDateInfoi @003382e4 : troca de clube no meio do ano. Na mesma divisão a carreira salva continua; em outra, vale a que foi simulada até hoje
*/
void uvria_CSeason_ChangeJob(int32_t semente, int32_t temporada, int32_t time, uvria_CDateInfo hoje, int32_t ano)
{
    float popularidade = T->popularidade;
    uvria_MC_bChangeJobs = true;
    bool mesma = uvria_divisao_do_usuario() == uvria_divisao_do_time(time);
    int32_t jogos = temporada < 9 ? uvria_jogos_do_clube(temporada, time) : uvria_jogos_da_selecao(temporada);
    uvria_Bagagem bagagem;
    uvria_guarda_bagagem(&bagagem);
    uvria_CSeason_FreePointers();
    uvria_zera_resumo();
    uvria_CSeason_ResetMonthlyObjectives();
    uvria_CSeason_NewSeason(semente, true, temporada, ano, time, jogos, false, true);
    uvria_CSeason_SimSeason(3, hoje);
    uvria_CSeason_SetMonthlyObjectives(false, true, true);
    if (mesma) {
        uvria_CCompFinance *financas = NULL;
        if (T->modo_tecnico && T->financas) financas = uvria_CCompFinance_cria_copia(uvria_novo(sizeof(uvria_CCompFinance), 0, 0), T->financas);
        uvria_CSeason_FreePointers();
        uvria_CSeason_Load(1, true);
        static const struct { uint8_t lugar, jogo; } uvria_copas[4] = {{UVRIA_LUGAR_LIGA_CONTINENTAL_16, UVRIA_JOGO_CONTINENTAL}, {UVRIA_LUGAR_LIGA_CONTINENTAL_B_16, UVRIA_JOGO_CONTINENTAL_B},
            {UVRIA_LUGAR_SUPERCOPA_16, UVRIA_JOGO_SUPERCOPA}, {UVRIA_LUGAR_SUPERCOPA_CONTINENTAL_16, UVRIA_JOGO_SUPERCOPA_CONTINENTAL}};
        for (int i = 0; i < 4; i++) {
            uvria_CTournament *torneio = T->torneios[uvria_copas[i].lugar];
            if (torneio && uvria_CTournament_DidTeamEnter(torneio, time)) T->competicoes_iniciais |= uvria_copas[i].jogo;
        }
        T->competicoes_totais = T->competicoes_atuais = T->competicoes_iniciais;
        T->time_do_usuario = time;
        uvria_CTeamManagement_SetDefaults(&T->gestao, T->time_do_usuario, 1, T, NULL, NULL);
        uvria_CSeason_SetSeasonObjectives();
        if (financas) {
            if (T->financas) {
                uvria_apaga(uvria_CCompFinance_destroi(T->financas));
                T->financas = NULL;
            }
            T->financas = uvria_CCompFinance_cria_copia(uvria_novo(sizeof(uvria_CCompFinance), 0, 0), financas);
            uvria_apaga(uvria_CCompFinance_destroi(financas));
        }
    }
    uvria_devolve_bagagem(&bagagem);
    uvria_CCompEmails_ClearEmails(T->emails);
    uvria_CSeason_ResetStadiumInfo();
    T->popularidade = (popularidade + 0.5f) * 0.5f;
    uvria_MC_bChangeJobs = false;
    uvria_destroi_bagagem(&bagagem);
}
