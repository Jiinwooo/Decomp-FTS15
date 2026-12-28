/* Temporada: solta, salva, abre e confere a carreira. */
#include "uvria_disco.h"
#include "uvria_CSeason_16.h"
#include "uvria_CClubHistory_11.h"
#include "uvria_Contratados_11.h"
#include "uvria_CTransferHistory.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_ZN11CTournamentD2Ev) extern uvria_CTournament *uvria_CTournament_destroi(uvria_CTournament *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN11CCompEmailsD1Ev) extern uvria_CCompEmails *uvria_CCompEmails_destroi(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN12CCompFinanceD2Ev) extern uvria_CCompFinance *uvria_CCompFinance_destroi(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompCoachesD1Ev) extern uvria_CCompCoaches *uvria_CCompCoaches_destroi(uvria_CCompCoaches *este);
UVRIA_JOGO(_ZN11CCompAgentsD2Ev) extern uvria_CCompAgents *uvria_CCompAgents_destroi(uvria_CCompAgents *este);
UVRIA_JOGO(_ZN12CClubHistoryD2Ev) extern uvria_CClubHistory *uvria_CClubHistory_destroi(uvria_CClubHistory *este);
UVRIA_JOGO(_ZN16CTransferHistoryD1Ev) extern uvria_CTransferHistory *uvria_CTransferHistory_destroi(uvria_CTransferHistory *este);
UVRIA_JOGO(MC_bChangeJobs) extern bool uvria_MC_bChangeJobs;
UVRIA_JOGO(MC_bSearchJobs) extern bool uvria_MC_bSearchJobs;
UVRIA_JOGO(sp_SeasonSaveFileNameTemp) extern const char *uvria_sp_SeasonSaveFileNameTemp;
UVRIA_JOGO(sp_SeasonSaveFileName) extern const char *uvria_sp_SeasonSaveFileName;
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN21TSeasonLeagueTreeInfo4SaveEP8CXGSFile) extern bool uvria_TSeasonLeagueTreeInfo_Save(uvria_ArvoreLigas *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CTournament4SaveEP8CXGSFile) extern bool uvria_CTournament_Save(uvria_CTournament *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CCompEmails4SaveEP8CXGSFile) extern bool uvria_CCompEmails_Save(uvria_CCompEmails *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CCompFinance4SaveEP8CXGSFile) extern bool uvria_CCompFinance_Save(uvria_CCompFinance *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CCompCoaches4SaveEP8CXGSFile) extern bool uvria_CCompCoaches_Save(const uvria_CCompCoaches *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CCompAgents4SaveEP8CXGSFile) extern bool uvria_CCompAgents_Save(const uvria_CCompAgents *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CClubHistory4SaveEP8CXGSFile) extern bool uvria_CClubHistory_Save(uvria_CClubHistory *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN16CTransferHistory4SaveEP8CXGSFile) extern bool uvria_CTransferHistory_Save(uvria_CTransferHistory *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t vaga, bool a);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN15CSeasonScheduleC2Ev) extern uvria_CSeasonSchedule *uvria_CSeasonSchedule_cria(uvria_CSeasonSchedule *calendario);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfoC2Ev) extern uvria_CSeasonMonthlyInfo *uvria_CSeasonMonthlyInfo_cria(uvria_CSeasonMonthlyInfo *mes);
UVRIA_JOGO(_ZN15CTeamManagementC1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason27InitGeneratedTournamentInfoEv) extern void uvria_CSeason_InitGeneratedTournamentInfo(void);
void uvria_CSeason_FreePointers(void);
UVRIA_JOGO(_ZN15CTeamManagement13SetOwnerCTeamEP5CTeam) extern void uvria_CTeamManagement_SetOwnerCTeam(uvria_CTeamManagement *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN15CTeamManagement8ValidateEbb) extern void uvria_CTeamManagement_Validate(uvria_CTeamManagement *este, bool plantel, bool forcado);
UVRIA_JOGO(_ZN21TSeasonLeagueTreeInfo4LoadEP8CXGSFile) extern bool uvria_TSeasonLeagueTreeInfo_Load(uvria_ArvoreLigas *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN7CSeason15NullAllPointersEv) extern void uvria_CSeason_NullAllPointers(void);
UVRIA_JOGO(_ZN7CSeason6DeleteE9ESaveSlotb) extern void uvria_CSeason_Delete(int32_t vaga, bool fecha);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_InfoTemporada_16 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN11CTournamentC1Ev) extern uvria_CTournament *uvria_CTournament_cria_vazio(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament4LoadEP8CXGSFile) extern bool uvria_CTournament_Load(uvria_CTournament *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CCompEmailsC2Ev) extern uvria_CCompEmails *uvria_CCompEmails_cria(uvria_CCompEmails *este);
UVRIA_JOGO(_ZN11CCompEmails4LoadEP8CXGSFile) extern void uvria_CCompEmails_Load(uvria_CCompEmails *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CCompFinanceC1Ev) extern uvria_CCompFinance *uvria_CCompFinance_cria(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompFinance4LoadEP8CXGSFile) extern void uvria_CCompFinance_Load(uvria_CCompFinance *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CCompCoachesC1Ev) extern uvria_CCompCoaches *uvria_CCompCoaches_cria(uvria_CCompCoaches *este);
UVRIA_JOGO(_ZN12CCompCoaches4LoadEP8CXGSFile) extern void uvria_CCompCoaches_Load(uvria_CCompCoaches *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN11CCompAgentsC1Ev) extern uvria_CCompAgents *uvria_CCompAgents_cria(uvria_CCompAgents *este);
UVRIA_JOGO(_ZN11CCompAgents4LoadEP8CXGSFile) extern void uvria_CCompAgents_Load(uvria_CCompAgents *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN12CClubHistoryC1Ev) extern uvria_CClubHistory *uvria_CClubHistory_cria(uvria_CClubHistory *este);
UVRIA_JOGO(_ZN12CClubHistory4LoadEP8CXGSFile) extern void uvria_CClubHistory_Load(uvria_CClubHistory *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN16CTransferHistoryC2Ev) extern uvria_CTransferHistory *uvria_CTransferHistory_cria(uvria_CTransferHistory *este);
UVRIA_JOGO(_ZN16CTransferHistory4LoadEP8CXGSFile) extern void uvria_CTransferHistory_Load(uvria_CTransferHistory *este, uvria_CXGSFile *arquivo);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo5ResetEv) extern void uvria_CSeasonPerTurnInfo_Reset(uvria_CSeasonPerTurnInfo *info);
void uvria_CSeason_ValidateTournaments(bool forca);
UVRIA_JOGO(_ZN11CCompEmails8ValidateEb) extern void uvria_CCompEmails_Validate(uvria_CCompEmails *este, bool sobra);
UVRIA_JOGO(_ZN12CClubHistory8ValidateEb) extern void uvria_CClubHistory_Validate(uvria_CClubHistory *este, bool grava);
bool uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN9CDataBase26UpdateManagerModeLinksFileEP20TAsyncSeasonLoadInfoi) extern bool uvria_CDataBase_UpdateManagerModeLinksFile(uvria_TCargaTemporada *carga, int32_t time);
UVRIA_JOGO(_ZN9CDataBase18GetUpdateAvailableEv) extern bool uvria_CDataBase_GetUpdateAvailable(void);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TorneioFixo_16 uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(_Z16MCU_GetMatchType16ETournamentIndex) extern int32_t uvria_MCU_GetMatchType(int32_t indice);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament20GetNumStartingGroupsEv) extern int32_t uvria_CTournament_GetNumStartingGroups(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament10GetNumLegsEv) extern int32_t uvria_CTournament_GetNumLegs(const uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(const uvria_CTournament *este);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicC2Ev) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_16 *este);
UVRIA_JOGO(_ZN11CTournament15GetCurRoundInfoER25TTournamentRoundInfoBasic) extern void uvria_CTournament_GetCurRoundInfo(const uvria_CTournament *este, uvria_RodadaBasica_16 *sai);
UVRIA_JOGO(_ZN25TTournamentRoundInfoBasicD2Ev) extern uvria_RodadaBasica_16 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_16 *este);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN11CTournamentC1Eb13ETournamentIDibbb) extern uvria_CTournament *uvria_CTournament_cria(uvria_CTournament *este, bool liga, int32_t id, int32_t time, bool joga, bool estatistica, bool completo);
UVRIA_JOGO(_ZN7CSeason15SetFriendlyInfoEv) extern void uvria_CSeason_SetFriendlyInfo(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN7CSeason17SetupNextFriendlyEv) extern void uvria_CSeason_SetupNextFriendly(uvria_Temporada_16 *este);
UVRIA_JOGO(_ZN11CTournament8ValidateEb) extern void uvria_CTournament_Validate(uvria_CTournament *este, bool forca);
UVRIA_JOGO(dado_007de460) extern char uvria_nome_do_save[256];
UVRIA_JOGO(dado_007de360) extern char uvria_nome_do_save_temporario[256];
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_FORMATO_DO_SAVE = 4, UVRIA_NAO_EXISTE = 0x12 };
UVRIA_CONFERE_DISCO(uvria_Temporada_16, 0x2654, 81);
static const uvria_PonteirosNoBloco uvria_ponteiros_temporada[] = {
    UVRIA_LISTA_PONTEIROS(uvria_Temporada_16, torneios, 14, sizeof(void *)),
    UVRIA_LISTA_PONTEIROS(uvria_Temporada_16, arvores[0].ligas, 20, sizeof(uvria_ArvoreLigas)),
    UVRIA_LISTA_PONTEIROS(uvria_Temporada_16, arvores[0].contagens, 20, sizeof(uvria_ArvoreLigas)),
    UVRIA_LISTA_PONTEIROS(uvria_Temporada_16, arvores[0].times, 20, sizeof(uvria_ArvoreLigas)),
    UVRIA_PONTEIRO(uvria_Temporada_16, gestao.dono),
    UVRIA_LISTA_PONTEIROS(uvria_Temporada_16, financas, 6, sizeof(void *)),     /* até historico_transferencias */
};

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
/* o torneio que o time do usuário joga neste ano do ciclo de quatro; -1 = nenhum */
static int32_t uvria_torneio_do_ano(const uvria_Temporada_16 *este, int32_t qual)
{
    int32_t divisao = uvria_divisao_do_usuario();
    if (divisao < 0) return -1;
    return uvria_MC_tSeasonInfo[este->temporada].torneios[divisao][(T->temporadas + T->ano_inicial) & 3][qual];
}
static uvria_CTournament *uvria_novo_torneio(const uvria_Temporada_16 *este, bool liga, int32_t id, bool joga, bool completo)
{
    return uvria_CTournament_cria(uvria_novo(sizeof(uvria_CTournament), 0, 0), liga, id, este->time_do_usuario, joga, T->premios_mensais, completo);
}
static const char *uvria_monta_nome_do_save(int32_t vaga, bool temporario)
{
    char *nome = temporario ? uvria_nome_do_save_temporario : uvria_nome_do_save;
    snprintf(nome, 256, temporario ? uvria_sp_SeasonSaveFileNameTemp : uvria_sp_SeasonSaveFileName, vaga);
    return nome;
}
/* a ordem na memória não é a de ETournamentIndex */
static uvria_CTournament **uvria_vaga_do_torneio(uvria_Temporada_16 *este, int32_t qual)
{
    static const uint8_t uvria_vagas[UVRIA_TIPOS_DE_TORNEIO_16] = {0, 1, 2, 3, 4, 5, 8, 9, 6, 7, 10, 11, 12, 13};
    return &este->torneios[uvria_vagas[qual]];
}

/* MC_IsInternational…: as temporadas 9 a 18 são de seleções e não têm finanças nem liga */
static bool uvria_e_de_selecoes(int32_t temporada)
{
    return temporada >= 9 && temporada <= 18;
}
/* a ordem em que os torneios vão para o arquivo, por lugar na memória */
static const uint8_t uvria_ordem_no_arquivo[14] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 10, 13};
/* o índice (ETournamentIndex) de cada lugar */
static const uint8_t uvria_indice_do_lugar[14] = {0, 1, 2, 3, 4, 5, 8, 9, 6, 7, 10, 11, 12, 13};

/* _ZN7CSeason12FreePointersEv @0031fce8 : solta tudo que a temporada aponta
*/
void uvria_CSeason_FreePointers(void)
{
    if (!T) return;
    for (int i = 0; i < 14; i++)
        if (T->torneios[i]) {
            uvria_apaga(uvria_CTournament_destroi(T->torneios[i]));
            T->torneios[i] = NULL;
        }
    for (int i = 0; i < 20; i++) {
        uvria_ArvoreLigas *a = &T->arvores[i];
        if (a->ligas) uvria_apaga_vetor(a->ligas), a->ligas = NULL;
        if (a->contagens) uvria_apaga_vetor(a->contagens), a->contagens = NULL;
        if (!a->times) continue;
        for (int j = 0; j < a->quantas; j++)
            if (a->times[j]) uvria_apaga_vetor(a->times[j]), a->times[j] = NULL;
        uvria_apaga_vetor(a->times);
        a->times = NULL;
    }
    if (T->emails) uvria_apaga(uvria_CCompEmails_destroi(T->emails)), T->emails = NULL;
    if (T->financas) uvria_apaga(uvria_CCompFinance_destroi(T->financas)), T->financas = NULL;
    if (T->treinadores) uvria_apaga(uvria_CCompCoaches_destroi(T->treinadores)), T->treinadores = NULL;
    if (T->agentes) uvria_apaga(uvria_CCompAgents_destroi(T->agentes)), T->agentes = NULL;
    if (T->historico_clubes) uvria_apaga(uvria_CClubHistory_destroi(T->historico_clubes)), T->historico_clubes = NULL;
    if (T->historico_transferencias) uvria_apaga(uvria_CTransferHistory_destroi(T->historico_transferencias)), T->historico_transferencias = NULL;
}

/* _ZN7CSeason4SaveEbPKc @0031ea34 : escreve num arquivo temporário e só depois põe no lugar do definitivo. O bloco da temporada vai como está na memória, com ponteiros
*/
bool uvria_CSeason_Save(bool partida, const char *nome)
{
    if ((T->simulando && !partida) || uvria_MC_bSearchJobs || uvria_MC_bChangeJobs) return false;
    const char *temporario = uvria_monta_nome_do_save(T->slot, true), *definitivo = uvria_monta_nome_do_save(T->slot, false);
    if (nome) snprintf(uvria_nome_do_save, sizeof uvria_nome_do_save, "%s", nome);
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(temporario, "wb", 0);
    if (!f) return false;
    if (!f->vt->aberto(f)) {
        f->vt->destroi_e_apaga(f);
        return false;
    }
    bool certo = uvria_grava_bloco(f, T, uvria_ponteiros_temporada) == sizeof *T;
    for (int i = 0; i < 20; i++) certo &= uvria_TSeasonLeagueTreeInfo_Save(&T->arvores[i], f);
    for (int i = 0; i < 14; i++) {
        uvria_CTournament *torneio = T->torneios[uvria_ordem_no_arquivo[i]];
        if (torneio) certo &= uvria_CTournament_Save(torneio, f);
    }
    if (T->emails) certo &= uvria_CCompEmails_Save(T->emails, f);
    if (T->financas) certo &= uvria_CCompFinance_Save(T->financas, f);
    if (T->treinadores) certo &= uvria_CCompCoaches_Save(T->treinadores, f);
    if (T->agentes) certo &= uvria_CCompAgents_Save(T->agentes, f);
    if (T->historico_clubes) certo &= uvria_CClubHistory_Save(T->historico_clubes, f);
    if (T->historico_transferencias) certo &= uvria_CTransferHistory_Save(T->historico_transferencias, f);
    f->vt->destroi_e_apaga(f);
    if (!certo) return false;
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS");
    int32_t erro = docs->vt->Delete(docs, definitivo);
    if ((erro == 0 || erro == UVRIA_NAO_EXISTE) && docs->vt->Copy(docs, temporario, definitivo, 0) == 0) docs->vt->Delete(docs, temporario);
    return true;
}

static uvria_CXGSFile *uvria_abre_save(const char *nome)
{
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!f || f->vt->aberto(f)) return f;
    f->vt->destroi_e_apaga(f);
    return NULL;
}
static void uvria_cria_a_temporada(void)
{
    if (!T) {
        uvria_Temporada_16 *nova = uvria_novo(sizeof *nova, 0, 0);
        uvria_CSeasonSchedule_cria(&nova->calendario);
        uvria_CSeasonMonthlyInfo_cria(&nova->resumo_mensal);
        for (int i = 0; i < 14; i++) nova->torneios[i] = NULL;
        uvria_CTeamManagement_cria(&nova->gestao);
        memset(nova, 0, sizeof *nova);
        T = nova;
    }
    uvria_CSeason_InitGeneratedTournamentInfo();
}
/* o andamento fica na temporada que estava aberta, para a tela de carregamento ler */
static void uvria_marca_andamento(uvria_Temporada_16 *antiga, int32_t etapa)
{
    if (!antiga) return;
    antiga->carga.desconhecido_0 = 0xa12;
    antiga->carga.etapa = etapa;
}

/* _ZN7CSeason4LoadE9ESaveSlotb @00323384 : a vaga já aberta só é lida de novo se mandarem. Um save de outro formato é apagado. Morto: time fora das ligas, em que a original lê antes da tabela
*/
bool uvria_CSeason_Load(int32_t vaga, bool recarrega)
{
    uvria_Temporada_16 *antiga = T;
    uvria_marca_andamento(antiga, 1);
    uvria_CXGSFile *f = uvria_abre_save(uvria_monta_nome_do_save(vaga, false));
    if (f) {
        const char *temporario = uvria_monta_nome_do_save(vaga, true);
        uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
        docs->vt->Delete(docs, temporario);
    } else f = uvria_abre_save(uvria_monta_nome_do_save(vaga, true));
    if (!f) {
        if (antiga) antiga->carga.etapa = 2;
        return false;
    }
    if (!T || !T->ativa) {
        uvria_CDataBase_Init(vaga, false);
        uvria_cria_a_temporada();
    }
    int32_t aberta = T->slot;
    uvria_CDataBase_Init(vaga, false);
    if (aberta == vaga && !recarrega) {
        f->vt->destroi_e_apaga(f);
        if (antiga) antiga->carga.etapa = 2;
        return true;
    }
    uvria_CSeason_FreePointers();
    uvria_le_bloco(f, T, uvria_ponteiros_temporada);
    if (T->formato != UVRIA_FORMATO_DO_SAVE) {
        f->vt->destroi_e_apaga(f);
        uvria_CSeason_NullAllPointers();
        uvria_CSeason_Delete(vaga, true);
        return false;
    }
    uvria_CTeamManagement_SetOwnerCTeam(&T->gestao, NULL);
    uvria_CTeamManagement_Validate(&T->gestao, false, false);
    uvria_marca_andamento(antiga, 1);
    memset(T->arvores, 0, sizeof T->arvores);
    for (int i = 0; i < 20; i++) uvria_TSeasonLeagueTreeInfo_Load(&T->arvores[i], f);
    for (int i = 0; i < 14; i++) T->torneios[i] = NULL;
    for (int i = 0; i < 14; i++) {
        int32_t lugar = uvria_ordem_no_arquivo[i];
        if (uvria_torneio_do_ano(T, uvria_indice_do_lugar[lugar]) == -1 || (lugar == UVRIA_LUGAR_AMISTOSO_16 && !T->modo_tecnico)) {
            T->torneios[lugar] = NULL;
            continue;
        }
        T->torneios[lugar] = uvria_CTournament_cria_vazio(uvria_novo(sizeof(uvria_CTournament), 0, 0));
        uvria_CTournament_Load(T->torneios[lugar], f);
    }
    T->emails = NULL;
    T->financas = NULL;
    T->treinadores = T->agentes = T->historico_clubes = T->historico_transferencias = NULL;
    if (T->modo_tecnico) {
        T->emails = uvria_CCompEmails_cria(uvria_novo(sizeof(uvria_CCompEmails), 0, 0));
        uvria_CCompEmails_Load(T->emails, f);
        if (!uvria_e_de_selecoes(T->temporada)) {
            T->financas = uvria_CCompFinance_cria(uvria_novo(sizeof(uvria_CCompFinance), 0, 0));
            uvria_CCompFinance_Load(T->financas, f);
        }
        T->treinadores = uvria_CCompCoaches_cria(uvria_novo(sizeof(uvria_CCompCoaches), 0, 0));
        uvria_CCompCoaches_Load(T->treinadores, f);
        T->agentes = uvria_CCompAgents_cria(uvria_novo(sizeof(uvria_CCompAgents), 0, 0));
        uvria_CCompAgents_Load(T->agentes, f);
        T->historico_clubes = uvria_CClubHistory_cria(uvria_novo(sizeof(uvria_CClubHistory), 0, 0));
        uvria_CClubHistory_Load(T->historico_clubes, f);
        T->historico_transferencias = uvria_CTransferHistory_cria(uvria_novo(sizeof(uvria_CTransferHistory), 0, 0));
        uvria_CTransferHistory_Load(T->historico_transferencias, f);
    }
    uvria_CSeasonPerTurnInfo_Reset(&uvria_MC_tPerTurnInfo);
    f->vt->destroi_e_apaga(f);
    uvria_CSeason_ValidateTournaments(false);
    if (T->emails) uvria_CCompEmails_Validate(T->emails, false);
    if (T->historico_clubes) uvria_CClubHistory_Validate(T->historico_clubes, false);
    uvria_CSeason_Save(false, NULL);
    uvria_CDataBase_UpdateManagerModeLinksFile(&T->carga, T->time_do_usuario);
    if (antiga) antiga->carga.etapa = 2;
    return true;
}

static bool uvria_torneio_esta_inteiro(uvria_CTournament *t, int32_t id)
{
    int32_t atual = uvria_CTournament_GetID(t), times = uvria_CTournament_GetNumStartingTeams(t), grupos = uvria_CTournament_GetNumStartingGroups(t);
    int32_t rodadas = uvria_CTournament_GetNumRounds(t), turnos = uvria_CTournament_GetNumLegs(t), rodada = uvria_CTournament_GetCurRound(t);
    return atual == id && times && grupos && rodadas && turnos && rodada <= rodadas;
}

/* _ZN7CSeason19ValidateTournamentsEb @00324db4 : refaz o torneio estragado. Defeito original: o novo não entra no lugar do velho, e a temporada continua apontando para o que foi apagado. Morto: time fora das ligas, em que a original lê antes da tabela
*/
void uvria_CSeason_ValidateTournaments(bool forca)
{
    if (uvria_CDataBase_GetUpdateAvailable()) return;
    for (int i = 0; i < UVRIA_TIPOS_DE_TORNEIO_16; i++) {
        uint32_t jogos = uvria_MCU_GetMatchType(i);
        uvria_CTournament *t = *uvria_vaga_do_torneio(T, i);
        if (!t) continue;
        int32_t id = uvria_torneio_do_ano(T, i);
        if (uvria_torneio_esta_inteiro(t, id)) {
            uvria_RodadaBasica_16 rodada;
            uvria_TTournamentRoundInfoBasic_cria_vazia(&rodada);
            uvria_CTournament_GetCurRoundInfo(t, &rodada);
            uvria_TTournamentRoundInfoBasic_destroi(&rodada);
        } else {
            uvria_letra texto[256];
            uvria_xsnprintf(texto, UVRIA_CABEM(texto), u"Tourn ID = %i", id);
            uvria_FootballAnalytics_LogEvent_valor(0x6d, false, texto, uvria_aEvents[0x6d]);
            uvria_CTournament_destroi(t);
            uvria_apaga(t);
            bool joga = (T->competicoes_atuais & jogos) != 0;
            t = id == -1 ? NULL : uvria_novo_torneio(T, joga || uvria_MC_tTournamentHardCodedInfo[id].liga, id, joga, true);
            if (uvria_CTournament_GetID(t) == 9) {
                uvria_CSeason_SetFriendlyInfo(T);
                uvria_CSeason_SetupNextFriendly(T);
            }
            if (!t) continue;
        }
        uvria_CTournament_Validate(t, forca);
    }
}
