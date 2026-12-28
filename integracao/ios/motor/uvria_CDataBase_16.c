/* O banco do jogo: elencos, fichas e os arquivos teams.dat, players.dat, managers.dat e teamplayerlinks_N.dat. */
#include "uvria_CDataBase_16.h"
#include "uvria_CXGSFileSystem.h"

UVRIA_JOGO(_ZN9CDataBase12ms_pInstanceE) extern uvria_Banco_16 *uvria_CDataBase_ms_pInstance;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_bTeamsSwapped) extern bool uvria_XNET_bTeamsSwapped;
UVRIA_JOGO(XNET_cTeams) extern uvria_TimeEmRede_16 uvria_XNET_cTeams[2];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_Torneio_banco_16 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(s_iDefaultThirdGKCols) extern const uvria_TKitColours uvria_s_iDefaultThirdGKCols;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN9CDataBase14UncompressFileEP8CXGSFileRiRbbi) extern void *uvria_CDataBase_UncompressFile(uvria_CXGSFile *arquivo, int32_t *bytes, bool *falhou, bool fecha, int32_t espera);
UVRIA_JOGO(_ZN9CDataBase12CompressFileEPhiPc) extern bool uvria_CDataBase_CompressFile(uint8_t *dados, int32_t bytes, char *nome);
UVRIA_JOGO(_ZN9CDataBase19ResetPlayerGameVarsEP5CTeambi) extern void uvria_CDataBase_ResetPlayerGameVars(uvria_Time_16 *time, bool cansados, int32_t cansaco);
UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_Time_16 *uvria_CTeam_cria(uvria_Time_16 *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_Time_16 *uvria_CTeam_destroi(uvria_Time_16 *este);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_Time_16 *este);
UVRIA_JOGO(_ZN5CTeam10SetTeamManEP15CTeamManagement) extern void uvria_CTeam_SetTeamMan(uvria_Time_16 *este, uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_ZN5CTeam11GetPlayerIDEi) extern int uvria_CTeam_GetPlayerID(const uvria_Time_16 *este, int32_t lugar);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN15CTeamManagement7GetTypeEv) extern int uvria_CTeamManagement_GetType(const uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement11GetPlayerIDEi) extern int uvria_CTeamManagement_GetPlayerID(const uvria_CTeamManagement *este, int32_t lugar);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole) extern int uvria_CTeamRoles_GetPlayerRole(const uvria_CTeamRoles *este, int papel);
UVRIA_JOGO(_ZN15CTeamManagement9AddPlayerEibii) extern void uvria_CTeamManagement_AddPlayer(uvria_CTeamManagement *este, int32_t id, bool a, int32_t origem, int32_t b);
UVRIA_JOGO(_ZN15CTeamManagement12RemovePlayerEi) extern void uvria_CTeamManagement_RemovePlayer(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern void *uvria_CSeason_GetSuspensionInfo(void);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo13GetTournIndexEv) extern int uvria_CSeasonSuspensionInfo_GetTournIndex(const void *este);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_ZN7CSeason4InitEv) extern void uvria_CSeason_Init(void);
UVRIA_JOGO(_ZN7CSeason16LoadFileInfoOnlyE9ESaveSlot) extern bool uvria_CSeason_LoadFileInfoOnly(int32_t vaga);
UVRIA_JOGO(_ZN7CSeason18GetTransferHistoryEv) extern void *uvria_CSeason_GetTransferHistory(void);
UVRIA_JOGO(_ZN7CSeason23ValidateTransferHistoryEv) extern void uvria_CSeason_ValidateTransferHistory(void);
UVRIA_JOGO(_ZN7CSeason22ValidateTeamManagementEbb) extern void uvria_CSeason_ValidateTeamManagement(bool plantel, bool forcado);
UVRIA_JOGO(_ZN7CSeason19ValidateTournamentsEb) extern void uvria_CSeason_ValidateTournaments(bool a);
UVRIA_JOGO(_ZN16CTransferHistory16GetTransferCountEv) extern int32_t uvria_CTransferHistory_GetTransferCount(void *historico);
UVRIA_JOGO(_ZN16CTransferHistory15GetTransferInfoEv) extern const uvria_Contratacao_16 *uvria_CTransferHistory_GetTransferInfo(void *historico);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason11NewTransferEiiiib) extern void uvria_CSeason_NewTransfer(int32_t jogador, int32_t origem, int32_t destino, int32_t preco, bool atualizar);
UVRIA_JOGO(_ZN7CSeason17GetLeagueTreeInfoE9ESeasonID) extern uvria_Arvore_banco_16 *uvria_CSeason_GetLeagueTreeInfo(int32_t temporada);
UVRIA_JOGO(_Z23MCU_IsDomLeaguePlayable13ETournamentID) extern bool uvria_MCU_IsDomLeaguePlayable(int32_t torneio);
UVRIA_JOGO(_Z24MCU_GetCountryFromTeamIDi) extern int32_t uvria_MCU_GetCountryFromTeamID(int32_t time);
UVRIA_JOGO(_ZN10CTransfers17IsValidSearchTeamEi) extern bool uvria_CTransfers_IsValidSearchTeam(int32_t time);
UVRIA_JOGO(_ZN10CTransfers12CanAddPlayerEiP11TPlayerInfoi) extern int32_t uvria_CTransfers_CanAddPlayer(int32_t time, uvria_Ficha_16 *jogador, int32_t origem);
UVRIA_JOGO(_ZN10CTransfers15CanRemovePlayerEiP11TPlayerInfo) extern int32_t uvria_CTransfers_CanRemovePlayer(int32_t time, uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN11CCustomData19GetCustomPlayerDataEi) extern uvria_TCustomPlayerData *uvria_CCustomData_GetCustomPlayerData(const uvria_CCustomData *este, int32_t id);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z23PU_IsPositionEquivalent15EPlayerPositionS_) extern bool uvria_PU_IsPositionEquivalent(int32_t a, int32_t b);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(const uvria_Ficha_16 *j);
UVRIA_JOGO(_Z27PU_InsertionSortTPlayerInfoP11TPlayerInfoiPFiS0_E) extern void uvria_PU_InsertionSortTPlayerInfo(uvria_Ficha_16 *jogadores, int32_t quantos, int (*nota)(const uvria_Ficha_16 *jogador));
UVRIA_JOGO(_Z25PU_GetPlayerKeepingRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerKeepingRating(uvria_Ficha_16 *jogador);
UVRIA_JOGO(_Z25PU_GetPlayerDefenceRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerDefenceRating(uvria_Ficha_16 *jogador);
UVRIA_JOGO(_Z26PU_GetPlayerMidfieldRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerMidfieldRating(uvria_Ficha_16 *jogador);
UVRIA_JOGO(_Z24PU_GetPlayerAttackRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerAttackRating(uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN18CPlayerDevelopment15GetPlayerDeltasEi) extern uvria_Evolucao_16 *uvria_CPlayerDevelopment_GetPlayerDeltas(int32_t jogador);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN11CCustomDataC1Ev) extern uvria_CCustomData *uvria_CCustomData_cria(uvria_CCustomData *este);
UVRIA_JOGO(_ZN11CCustomData4LoadE9ESaveSlot) extern void uvria_CCustomData_Load(uvria_CCustomData *este, int32_t vaga);
UVRIA_JOGO(_ZN11CCustomData15GetTeamDataByIDEi) extern uvria_TCustomTeamData *uvria_CCustomData_GetTeamDataByID(const uvria_CCustomData *este, int32_t id);
UVRIA_JOGO(_ZN18CPlayerDevelopment10InitializeE9ESaveSlotb) extern void uvria_CPlayerDevelopment_Initialize(int32_t vaga, bool de_novo);
UVRIA_JOGO(_ZN13CTextDatabase15GetLangDatabaseE13ETextDatabase) extern void *uvria_CTextDatabase_GetLangDatabase(int32_t qual);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN16CXGSLangDatabase20GetUnicodeTextByNameEPKc) extern uvria_letra *uvria_CXGSLangDatabase_GetUnicodeTextByName(void *este, const char *nome);

uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
void uvria_CDataBase_TTeamROMtoTTeam(uvria_Banco_16 *este, uvria_TimeGravado_16 *gravado, uvria_Time_16 *time);
void uvria_CDataBase_ExpandTeam(uvria_Time_16 *time, uvria_Ficha_16 *jogadores, uvria_Ficha_16 *tecnico, int32_t id, uvria_CTeamManagement *gestao, int32_t lado, bool cansados, int32_t cansaco);
void uvria_CDataBase_LoadLinks(uvria_Banco_16 *este);
void uvria_CDataBase_SaveLinks(uvria_Banco_16 *este, const char *nome);
void uvria_CDataBase_CalculateTeamRating(uvria_Banco_16 *este, int32_t time, uvria_CTeamManagement *gestao);
int32_t uvria_CDataBase_RemovePlayer(uvria_Ficha_16 *jogador, int32_t time, uvria_DadosNoTime_16 dados, bool troca, bool sem_clube, bool grava);
void uvria_CDataBase_AddPlayerToLink(uvria_Banco_16 *este, int32_t time, uvria_Ficha_16 *jogador, const uvria_DadosNoTime_16 *dados);
void uvria_CDataBase_AddPlayerToDynamicLink(uvria_Banco_16 *este, uvria_ElencoLivre_16 *lista, uvria_Ficha_16 *jogador, const uvria_DadosNoTime_16 *dados);
void uvria_CDataBase_PlayersLoad(uvria_Banco_16 *este, uvria_Time_16 *time, uvria_CTeamManagement *gestao, int32_t lado);
bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
uvria_Elenco_16 *uvria_CDataBase_PopulateLinksArray(uvria_Banco_16 *este, uvria_CXGSFile *arquivo, int32_t *total, uvria_ElencoLivre_16 *livres);
uvria_Ficha_16 uvria_CDataBase_FindReplacementPlayer(uvria_Banco_16 *este, int32_t jogador, int32_t posicao, int32_t nota, int32_t time, uvria_DadosNoTime_16 *dados, int32_t *time_novo, int32_t evita, int32_t pais, uvria_Transferencia_16 *transferencias, int32_t total);
void uvria_CDataBase_VerifyLink(uvria_Banco_16 *este, uvria_Ficha_16 *jogador, int32_t posicao, int32_t time, const uvria_DadosNoTime_16 *dados, int32_t evita, int32_t pais, uvria_Transferencia_16 *transferencias, int32_t total, int32_t a);
void uvria_CDataBase_ValidateLinks(uvria_Banco_16 *este);
void uvria_CDataBase_CalculatePlayerStats(uvria_Banco_16 *este);

#define B uvria_CDataBase_ms_pInstance

static uvria_Banco_16 *uvria_banco_16(void)
{
    if (!B) {
        uvria_Banco_16 *b = uvria_novo(sizeof *b, 0, 0);
        b->iniciado = false;
        memset(b->versoes, 0, sizeof b->versoes);
        b->vaga = -1;
        b->times = NULL;
        b->elencos = NULL;
        b->sem_clube.dados = NULL;
        b->sem_clube.ids = NULL;
        b->personalizados = NULL;
        b->jogadores = NULL;
        b->menor_nota_time = 100;
        b->maior_nota_time = 0;
        b->tem_atualizacao = false;
        B = b;
    }
    return B;
}

/* o primeiro elenco cujo time não é menor que o pedido */
static int32_t uvria_lugar_do_elenco(const uvria_Elenco_16 *lista, int32_t total, int32_t time)
{
    int32_t de = 0, ate = total;
    while (de < ate) {
        int32_t meio = (de + ate) >> 1;
        if (lista[meio].time < time) de = meio + 1;
        else ate = meio;
    }
    return de;
}
static uvria_Elenco_16 *uvria_acha_elenco(int32_t time)
{
    int32_t i = uvria_lugar_do_elenco(B->elencos, B->total_elencos, time);
    return i < B->total_elencos && B->elencos[i].time == time ? &B->elencos[i] : NULL;
}
static bool uvria_numero_usado(const uvria_Elenco_16 *e, int32_t numero)
{
    for (int i = 0; i < e->total; i++)
        if (e->dados[i].numero == numero) return true;
    return false;
}
/* o menor número livre no elenco do time; o 1 fica para goleiro (posição 0) */
static uint8_t uvria_numero_livre(const uvria_Elenco_16 *e, bool goleiro)
{
    for (int n = goleiro ? 1 : 2; n < 99; n++)
        if (!uvria_numero_usado(e, n)) return n;
    return 0xff;
}

/* _ZN9CDataBase32SetPlayerGameVarsFromSeasonStateEP5CTeam @001b78bc */
void uvria_CDataBase_SetPlayerGameVarsFromSeasonState(uvria_Time_16 *time)
{
    uvria_CTeamManagement *gestao = uvria_CTeam_GetTeamMan(time);
    const void *suspensoes = uvria_CSeason_GetSuspensionInfo();
    for (int i = 0; i < time->total_jogadores; i++) {
        const uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(gestao, uvria_CTeam_GetPlayerID(time, i));
        if (!estado) continue;
        uvria_Ficha_16 *j = &time->jogadores[i];
        j->condicao = estado->energia;
        int32_t torneio = uvria_CSeasonSuspensionInfo_GetTournIndex(suspensoes);
        j->gancho = torneio == -1 ? 0 : estado->suspenso[torneio];
        memset(j->zerados, 0, sizeof j->zerados);
        j->substituicao = 0;
    }
}

/* _ZN9CDataBase17SetFreeMarketLinkEP22TDynamicTeamPlayerLink @001b239c */
void uvria_CDataBase_SetFreeMarketLink(uvria_Banco_16 *este, const uvria_ElencoLivre_16 *novo)
{
    uvria_ElencoLivre_16 *e = &este->sem_clube;
    if (e->ids) uvria_apaga_vetor(e->ids);
    if (e->dados) uvria_apaga_vetor(e->dados);
    e->total = novo->total;
    e->ids = uvria_novo_vetor(e->total * sizeof *e->ids, 0, 0);
    e->dados = uvria_novo_vetor(e->total * sizeof *e->dados, 0, 0);
    memcpy(e->ids, novo->ids, e->total * sizeof *e->ids);
    memcpy(e->dados, novo->dados, e->total * sizeof *e->dados);
}

static bool uvria_le_pendente(void)
{
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen("DOCS:/updating_temp.dat", "rb", 0);
    if (f) {
        if (f->vt->aberto(f)) f->vt->Read(f, &B->elencos_novos, 1);
        f->vt->destroi_e_apaga(f);
    }
    return B->elencos_novos;
}

/* _ZN9CDataBase13UpdatePendingEv @001b29b8 : guarda: arquivo que não abre */
bool uvria_CDataBase_UpdatePending(void)
{
    return uvria_le_pendente();
}

/* _ZN9CDataBase13IsTeamIDValidEi @001b6328 : morto: a segunda busca, igual à primeira, sempre acha */
bool uvria_CDataBase_IsTeamIDValid(int32_t time)
{
    for (int i = 0; i < B->total_times; i++) {
        if (B->times[i].id != time) continue;
        if (time == -1) return -1 <= B->total_elencos;
        return time >= -1 && i <= B->total_elencos;
    }
    return false;
}

/* _ZN9CDataBase17GetStarRatingByIDEi @001b6784 */
float uvria_CDataBase_GetStarRatingByID(int32_t time)
{
    static const uint8_t uvria_ate[] = {51, 55, 59, 63, 67, 71, 75, 79, 81};
    const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(time);
    if (!t) return 0.5f;
    float estrelas = 0.5f;
    for (int i = 0; i < 9 && t->nota >= uvria_ate[i]; i++) estrelas += 0.5f;
    return estrelas;
}

/* _ZN9CDataBase23AreLeaguesInSameCountryE7ELeagueS0_ @001b6ca4 */
bool uvria_CDataBase_AreLeaguesInSameCountry(int32_t a, int32_t b)
{
    switch (a) {
    case 0: case 1: case 18: return b == 0 || b == 1 || b == 18;
    case 2: case 19: return b == 2 || b == 19;
    case 3: case 20: return b == 3 || b == 20;
    case 4: case 21: return b == 4 || b == 21;
    case 5: case 22: return b == 5 || b == 22;
    case 6: case 26: return b == 6 || b == 26;
    case 7: case 23: return b == 7 || b == 23;
    }
    return false;
}

static void uvria_solta_elencos(uvria_Banco_16 *b)
{
    if (b->elencos) {
        uvria_apaga_vetor(b->elencos);
        b->elencos = NULL;
        if (b->sem_clube.total) {
            if (b->sem_clube.ids) uvria_apaga_vetor(b->sem_clube.ids);
            if (b->sem_clube.dados) uvria_apaga_vetor(b->sem_clube.dados);
            b->sem_clube.dados = NULL;
            b->sem_clube.ids = NULL;
        }
    }
}
static void uvria_solta_times(uvria_Banco_16 *b)
{
    uvria_QuatroTimes_16 *v = UVRIA_DONO_DE(b->times, uvria_QuatroTimes_16, times);
    for (uint32_t i = v->quantos; i > 0; i--) uvria_CTeam_destroi(&b->times[i - 1]);
    uvria_apaga_vetor(v);
    b->times = NULL;
}

/* _ZN9CDataBaseD2Ev @001adc80 : defeito da original: solta as fichas do banco em uso, e o resto, do banco pedido */
uvria_Banco_16 *uvria_CDataBase_destroi(uvria_Banco_16 *este)
{
    if (B->jogadores) {
        uvria_apaga_vetor(B->jogadores);
        B->jogadores = NULL;
    }
    if (este->times) {
        uvria_solta_times(este);
    }
    if (este->elencos) {
        uvria_apaga_vetor(este->elencos);
        este->elencos = NULL;
    }
    if (este->sem_clube.total) {
        if (este->sem_clube.ids) uvria_apaga_vetor(este->sem_clube.ids);
        if (este->sem_clube.dados) uvria_apaga_vetor(este->sem_clube.dados);
        este->sem_clube.dados = NULL;
        este->sem_clube.ids = NULL;
    }
    return este;
}

/* _ZN9CDataBase32GetSimpleLinkTeamIDsFromPlayerIDEP21TTeamPlayerLinkSimpleiiPiRi @001af42c : defeito da original: olha uma posição depois do fim. Morto: ela também procura para trás, mas a busca garante que o anterior é menor */
bool uvria_CDataBase_GetSimpleLinkTeamIDsFromPlayerID(const uvria_LigacaoSimples_16 *lista, int32_t total, int32_t jogador, uvria_TimesDoJogador_16 *times, int32_t *quantos)
{
    *quantos = 0;
    int32_t de = 0, ate = total;
    while (de < ate) {
        int32_t meio = (de + ate) >> 1;
        if (lista[meio].jogador < jogador) de = meio + 1;
        else ate = meio;
    }
    if (de > total || lista[de].jogador != jogador) return false;
    for (int i = de; i < total && lista[i].jogador == jogador; i++) times->ids[(*quantos)++] = lista[i].time;
    return true;
}

/* _ZN9CDataBase17IsPlayerFirstTeamEii @001b6234 */
bool uvria_CDataBase_IsPlayerFirstTeam(int32_t jogador, int32_t time)
{
    uvria_Ficha_16 fichas[UVRIA_VAGAS_16];
    uvria_CDataBase_ExpandTeam(uvria_CDataBase_GetTeamByID(time), fichas, NULL, time, NULL, -1, false, 0);
    for (int i = 0; i < 11; i++)
        if (fichas[i].id == jogador) return true;
    return false;
}

static uvria_DadosNoTime_16 *uvria_dados_no_elenco(uvria_Elenco_16 *e, int32_t id)
{
    for (int i = 0; i < e->total; i++)
        if (e->ids[i] == id) return &e->dados[i];
    return NULL;
}
static uvria_DadosNoTime_16 *uvria_dados_no_banco(int32_t time, int32_t id)
{
    if (time != UVRIA_SEM_CLUBE_16) return uvria_dados_no_elenco(&B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, time)], id);
    for (int i = 0; i < B->sem_clube.total; i++)
        if (B->sem_clube.ids[i] == id) return &B->sem_clube.dados[i];
    return NULL;
}

/* _ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki @001b204c : time -1 = sem clube. Defeito da original: não confere se achou o time certo, nem se a lista acabou */
uvria_DadosNoTime_16 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t id, uvria_Elenco_16 *lista, int32_t total)
{
    if (time != UVRIA_SEM_CLUBE_16 && lista) return uvria_dados_no_elenco(&lista[uvria_lugar_do_elenco(lista, total, time)], id);
    return uvria_dados_no_banco(time, id);
}

/* _ZN9CDataBase28GenerateSimpleLinksFromLinksEP15TTeamPlayerLinkiRi @001b228c */
uvria_LigacaoSimples_16 *uvria_CDataBase_GenerateSimpleLinksFromLinks(uvria_Banco_16 *este, const uvria_Elenco_16 *lista, int32_t quantos, int32_t *total)
{
    (void)este;
    *total = 0;
    for (int t = 0; t < quantos; t++)
        for (int i = 0; i < lista[t].total; i++) (*total)++;
    uvria_LigacaoSimples_16 *saida = uvria_novo_vetor(*total * sizeof *saida, 0, 0);
    int32_t feitos = 0;
    for (int t = 0; t < quantos; t++)
        for (int i = 0; i < lista[t].total; i++, feitos++) {
            saida[feitos].jogador = lista[t].ids[i];
            saida[feitos].time = lista[t].time;
        }
    return saida;
}

/* _ZN9CDataBase11GetTeamByIDEi @001ae7c0 : guarda: nunca lê depois do último time */
uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time)
{
    const uvria_Banco_16 *b = uvria_banco_16();
    int32_t de = 0, ate = b->total_times;
    while (de < ate) {
        int32_t meio = (de + ate) >> 1;
        if (b->times[meio].id < time) de = meio + 1;
        else ate = meio;
    }
    return de < b->total_times && b->times[de].id == time ? &b->times[de] : NULL;
}

/* _ZN9CDataBase20RemovePlayerFromLinkEii @001b0fe0 : guarda: time sem elenco. As vagas que sobram, que ninguém lê, ficam com o que havia na pilha, como na original. Morto: sem elenco a original lê o endereço 4 */
void uvria_CDataBase_RemovePlayerFromLink(uvria_Banco_16 *este, int32_t time, int32_t jogador)
{
    (void)este;
    uvria_Elenco_16 *e = uvria_acha_elenco(time);
    if (!e) return;
    bool tem = false;
    for (int i = 0; i < e->total && !tem; i++) tem = e->ids[i] == jogador;
    if (!tem) return;

    uvria_DadosNoTime_16 dados[UVRIA_VAGAS_16];
    int32_t ids[UVRIA_VAGAS_16];
    int32_t ficam = 0;
    for (int i = 0; i < e->total; i++)
        if (e->ids[i] != jogador) {
            ids[ficam] = e->ids[i];
            dados[ficam++] = e->dados[i];
        }
    e->total--;
    memcpy(e->ids, ids, sizeof ids);
    memcpy(e->dados, dados, sizeof dados);
}

void uvria_CDataBase_PlayerROMtoInfoSimple(uvria_Banco_16 *este, const uvria_FichaGravada_16 *gravada, uvria_Ficha_16 *ficha);
static const uvria_FichaGravada_16 *uvria_acha_ficha(int32_t id)
{
    int32_t de = 0, ate = B->total_jogadores;
    while (de < ate) {
        int32_t meio = (de + ate) >> 1;
        if (B->jogadores->jogadores[meio].id < id) de = meio + 1;
        else ate = meio;
    }
    return de < B->total_jogadores && B->jogadores->jogadores[de].id == id ? &B->jogadores->jogadores[de] : NULL;
}

/* _ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib @001b2168 : defeito da original: jogador que não existe vira uma ficha com o que havia na pilha; aqui, zerada */
bool uvria_CDataBase_GetPlayerInfoSimple(uvria_Ficha_16 *sai, int32_t id, bool editado)
{
    uvria_FichaGravada_16 gravada;
    const uvria_FichaGravada_16 *g = uvria_acha_ficha(id);
    if (g) gravada = *g;
    else memset(&gravada, 0, sizeof gravada);
    uvria_CDataBase_PlayerROMtoInfoSimple(B, &gravada, sai);
    const uvria_TCustomPlayerData *p = editado && B->personalizados ? uvria_CCustomData_GetCustomPlayerData(B->personalizados, id) : NULL;
    if (p) {
        uvria_xstrlcpy(sai->nomes[1], p->nomes[1], 17);
        uvria_xstrlcpy(sai->nomes[0], p->nomes[0], 17);
    }
    return true;
}

/* _ZN9CDataBase13GetSourceTeamEib @001b8934 : -1 sem clube, -2 em nenhum; defeito da original: conta os elencos pelo número de times */
int32_t uvria_CDataBase_GetSourceTeam(int32_t jogador, bool selecao)
{
    for (int i = 0; i < B->sem_clube.total; i++)
        if (B->sem_clube.ids[i] == jogador) return UVRIA_SEM_CLUBE_16;
    int32_t achado = -2;
    for (int t = 0; t < B->total_times; t++) {
        const uvria_Elenco_16 *e = &B->elencos[t];
        for (int i = 0; i < e->total; i++) {
            if (e->ids[i] != jogador) continue;
            const uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(e->time);
            if (time && time->liga >= 9 && time->liga <= 13) {
                if (selecao) return e->time;
            } else if (uvria_CTransfers_IsValidSearchTeam(e->time)) {
                achado = e->time;
                if (!selecao) return achado;
            }
        }
    }
    return achado;
}

/* _ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib @001b8444 : 5 deu certo; o resto é o motivo de não poder */
int32_t uvria_CDataBase_AddPlayer(uvria_Ficha_16 *jogador, int32_t destino, int32_t origem, uvria_DadosNoTime_16 dados, bool tira, bool grava, bool a, int32_t b, bool troca)
{
    int32_t pode = uvria_CTransfers_CanAddPlayer(destino, jogador, origem);
    if (pode != 0 && pode != 5) return pode;
    if (tira) uvria_CDataBase_RemovePlayer(jogador, origem, dados, troca, false, false);
    if (destino == UVRIA_SEM_CLUBE_16) uvria_CDataBase_AddPlayerToDynamicLink(B, &B->sem_clube, jogador, &dados);
    else uvria_CDataBase_AddPlayerToLink(B, destino, jogador, &dados);
    if (uvria_CSeason_GetUserTeamID() == destino) {
        uvria_CTeamManagement_AddPlayer(uvria_CSeason_GetTeamManagement(), jogador->id, a, origem, b);
        uvria_CSeason_Save(false, NULL);
    }
    if (destino != UVRIA_SEM_CLUBE_16) uvria_CDataBase_CalculateTeamRating(B, destino, NULL);
    if (grava) uvria_CDataBase_SaveLinks(B, NULL);
    return 5;
}

/* _ZN9CDataBase27RemovePlayerFromDynamicLinkEP22TDynamicTeamPlayerLinki @001b0984 : defeito da original: com um jogador só, tira esse, seja quem for */
void uvria_CDataBase_RemovePlayerFromDynamicLink(uvria_Banco_16 *este, uvria_ElencoLivre_16 *lista, int32_t jogador)
{
    (void)este;
    int32_t *ids = NULL;
    uvria_DadosNoTime_16 *dados = NULL;
    int32_t ficam = 0;
    if (lista->total >= 2) {
        bool tem = false;
        for (int i = 0; i < lista->total && !tem; i++) tem = lista->ids[i] == jogador;
        if (!tem) return;
        ids = uvria_novo_vetor((lista->total - 1) * sizeof *ids, 0, 0);
        dados = uvria_novo_vetor((lista->total - 1) * sizeof *dados, 0, 0);
        for (int i = 0; i < lista->total; i++)
            if (lista->ids[i] != jogador) {
                ids[ficam] = lista->ids[i];
                dados[ficam++] = lista->dados[i];
            }
        ficam = lista->total - 1;
    }
    lista->total = ficam;
    if (lista->ids) uvria_apaga_vetor(lista->ids);
    if (lista->dados) uvria_apaga_vetor(lista->dados);
    lista->dados = dados;
    lista->ids = ids;
}

static void uvria_copia_ficha(const uvria_FichaGravada_16 *g, uvria_Ficha_16 *j)
{
    j->id = g->id;
    uvria_xstrlcpy(j->nomes[1], g->nomes[1], 17);
    uvria_xstrlcpy(j->nomes[0], u"", 17);
    j->desconhecido_46 = g->desconhecido_46;
    j->nacionalidade = g->nacionalidade;
    j->aparencia[0] = g->desconhecido_46;
    j->aparencia[1] = g->aparencia[1];
    j->aparencia[2] = g->aparencia[3];
    j->aparencia[3] = g->aparencia[0];
    j->aparencia[4] = g->aparencia[2];
    j->aparencia[5] = g->aparencia[4];
    j->idade = g->idade;
    j->altura = g->altura;
    j->desconhecido_71 = g->desconhecido_50;
    j->desconhecido_56 = g->desconhecido_61;
    j->posicao = g->posicao;
    j->setor = uvria_PU_GetGeneralPosFromPos(g->posicao);
    j->desconhecido_67 = g->desconhecido_63;
    j->desconhecido_66 = g->desconhecido_62;
    j->pe = g->pe;
    j->aceleracao = g->aceleracao;
    j->velocidade = g->velocidade;
    j->folego = g->folego;
    j->forca = g->forca;
    j->desarme = g->desarme;
    j->dominio = g->dominio;
    j->chute = g->chute;
    j->cruzamento = g->cruzamento;
    j->passe = g->passe;
    j->bola_parada = g->bola_parada;
    j->cabeceio = g->cabeceio;
    j->defesa = g->defesa;
    j->maos = g->maos;
    j->presenca = g->presenca;
}

/* _ZN9CDataBase21PlayerROMtoInfoSimpleEP10TPlayerROMP11TPlayerInfo @001b4ce4 */
void uvria_CDataBase_PlayerROMtoInfoSimple(uvria_Banco_16 *este, const uvria_FichaGravada_16 *gravada, uvria_Ficha_16 *ficha)
{
    (void)este;
    uvria_copia_ficha(gravada, ficha);
}

/* _ZN9CDataBase10ReloadTeamEi @001ae5ac : defeito da original: time que não existe recebe os dados do primeiro do arquivo. Guarda: time nulo, id -1 e arquivo que não abre */
void uvria_CDataBase_ReloadTeam(int32_t time)
{
    int32_t indice = 0;
    for (int i = 0; i < B->total_times; i++)
        if (B->times[i].id == time) {
            indice = i;
            break;
        }
    uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(time);
    char nome[256];
    snprintf(nome, sizeof nome, "DOCS:/%s", "teams.dat");
    int32_t bytes;
    bool falhou;
    uvria_ArquivoTimes_16 *a = uvria_CDataBase_UncompressFile(uvria_CXGSFileSystem_fopen(nome, "rb", 0), &bytes, &falhou, true, 0);
    if (!a) return;
    a->versao = a->desconhecido_4 = a->total = 0;
    if (time != -1) {
        uvria_TimeGravado_16 gravado = a->times[indice];
        uvria_CDataBase_TTeamROMtoTTeam(B, &gravado, t);
    }
    uvria_apaga_vetor(a);
}

/* _ZN9CDataBase11LoadPlayersEv @001aef6c : guarda: arquivo que não abre */
void uvria_CDataBase_LoadPlayers(uvria_Banco_16 *este)
{
    if (B->jogadores) {
        uvria_apaga_vetor(B->jogadores);
        B->jogadores = NULL;
    }
    char nome[256];
    snprintf(nome, sizeof nome, "DOCS:/%s", "players.dat");
    int32_t bytes;
    bool falhou;
    B->jogadores = uvria_CDataBase_UncompressFile(uvria_CXGSFileSystem_fopen(nome, "rb", 0), &bytes, &falhou, true, 0);
    if (!B->jogadores) return;
    B->versoes[3] = B->jogadores->versao;
    B->total_jogadores = B->jogadores->total;
    este->maior_id_time = este->maior_id = 0;
    for (int i = 0; i < B->total_jogadores; i++)
        if (B->jogadores->jogadores[i].id > este->maior_id) este->maior_id = B->jogadores->jogadores[i].id;
}

/* _ZN9CDataBase14GetFileVersionE9EDataFile9ESaveSlot @001ae134 : sempre a versão dos elencos daquela vaga. Guarda: arquivo que não abre */
int32_t uvria_CDataBase_GetFileVersion(int32_t arquivo, int32_t vaga)
{
    (void)arquivo;
    uvria_banco_16();
    char nome[256], caminho[256];
    snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", vaga);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(caminho, "rb", 0);
    if (!f) return -1;
    if (!f->vt->aberto(f)) {
        f->vt->destroi_e_apaga(f);
        return -1;
    }
    int32_t bytes, versao;
    bool falhou;
    int32_t *dados = uvria_CDataBase_UncompressFile(f, &bytes, &falhou, true, 64);
    if (!dados) return -1;
    versao = dados[0];
    uvria_apaga_vetor(dados);
    return versao;
}

/* _ZN9CDataBase10GetManagerEi @001b54cc : defeito da original: técnico que não existe vira o último do arquivo. Guarda: arquivo vazio ou que não abre */
uvria_Ficha_16 uvria_CDataBase_GetManager(uvria_Banco_16 *este, int32_t id)
{
    char nome[256];
    snprintf(nome, sizeof nome, "DOCS:/%s", "managers.dat");
    int32_t bytes;
    bool falhou;
    uvria_ArquivoTecnicos_16 *a = uvria_CDataBase_UncompressFile(uvria_CXGSFileSystem_fopen(nome, "rb", 0), &bytes, &falhou, true, 0);
    uvria_FichaTecnico_16 t;
    memset(&t, 0, sizeof t);
    if (a) {
        este->versoes[1] = a->versao;
        int32_t total = a->total;
        for (int i = 0; i < total; i++) {
            t = a->tecnicos[i];
            if (t.id == id) break;
        }
        uvria_apaga_vetor(a);
    }
    uvria_Ficha_16 j;
    j.id = 0xffff;
    uvria_xstrlcpy(j.nomes[0], t.nomes[0], 17);
    uvria_xstrlcpy(j.nomes[1], t.nomes[1], 17);
    j.nacionalidade = t.nacionalidade;
    j.aparencia[0] = t.aparencia_51;
    j.aparencia[1] = t.aparencia[1];
    j.aparencia[2] = t.aparencia_50;
    j.aparencia[3] = t.aparencia[0];
    j.aparencia[4] = t.aparencia[2];
    j.aparencia[5] = t.aparencia[3];
    j.idade = t.idade;
    j.altura = t.altura;
    j.desconhecido_51 = t.desconhecido_52;
    j.desconhecido_71 = 0;
    return j;
}

/* _ZN9CDataBase19RestoreDefaultLinksEv @001b7b48 : volta aos elencos da cópia de reserva. Guarda: arquivo que não abre */
void uvria_CDataBase_RestoreDefaultLinks(uvria_Banco_16 *este)
{
    char nome[256], caminho[256];
    snprintf(nome, sizeof nome, "teamplayerlinks_%i_backup.dat", 0);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(caminho, "rb", 0);
    if (f && f->vt->aberto(f)) {
        int32_t bytes = (int32_t)f->vt->atributos(f)->tamanho;
        void *dados = uvria_novo_vetor(bytes < 0 ? UINT32_MAX : (uint32_t)bytes, 0, 0);
        f->vt->Read(f, dados, bytes);
        f->vt->destroi_e_apaga(f);
        snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", 0);
        snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
        f = uvria_CXGSFileSystem_fopen(caminho, "wb", 0);
        if (f && f->vt->aberto(f)) f->vt->Write(f, dados, bytes);
        if (dados) uvria_apaga_vetor(dados);
    }
    if (f) f->vt->destroi_e_apaga(f);
    uvria_CDataBase_LoadLinks(este);
}

/* times que nunca se escolhem: os que só existem para completar listas */
static bool uvria_time_reservado(int32_t time)
{
    static const uint8_t uvria_reservados[] = {221, 228, 232, 233, 234, 235, 237, 239, 240, 242, 243, 246, 248, 249, 250, 254};
    for (size_t i = 0; i < sizeof uvria_reservados; i++)
        if (time == uvria_reservados[i]) return true;
    return time == 384 || time == 398 || time == 418;
}
static bool uvria_time_no_torneio(const uvria_Torneio_banco_16 *t, int32_t time)
{
    for (int i = 0; i < t->total; i++)
        if (t->times[i] == time) return true;
    return false;
}

/* _ZN9CDataBase16IsTeamManageableEib @001b6944 */
bool uvria_CDataBase_IsTeamManageable(int32_t time, bool qualquer)
{
    if (uvria_time_reservado(time)) return false;
    const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(time);
    if (t && t->classico) return false;
    t = uvria_CDataBase_GetTeamByID(time);
    if (t && t->liga >= 9 && t->liga <= 13) return false;
    if (qualquer) {
        for (int i = 0; i < 64; i++)
            if (uvria_time_no_torneio(&uvria_MC_tTournamentGeneratedInfo[i], time)) return true;
        return false;
    }
    for (int temporada = 0; temporada < 9; temporada++) {
        const uvria_Arvore_banco_16 *a = uvria_CSeason_GetLeagueTreeInfo(temporada);
        for (int i = 0; i < a->quantas; i++)
            if (uvria_MCU_IsDomLeaguePlayable(a->ligas[i]) && uvria_time_no_torneio(&uvria_MC_tTournamentGeneratedInfo[a->ligas[i]], time)) return true;
    }
    return false;
}

/* número da camisa para quem entra no elenco: o que ele quer, se ninguém usa */
static uint8_t uvria_escolhe_numero(int32_t time, const uvria_Ficha_16 *jogador, uint8_t quer)
{
    const uvria_Elenco_16 *e = &B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, time)];
    return uvria_numero_usado(e, quer) ? uvria_numero_livre(e, jogador->posicao == 0) : quer;
}

/* _ZN9CDataBase22AddPlayerToDynamicLinkEP22TDynamicTeamPlayerLinkP11TPlayerInfoPK23TTeamSpecificPlayerData @001b4050 : morto: faltar número, porque as 32 vagas não ocupam 98 */
void uvria_CDataBase_AddPlayerToDynamicLink(uvria_Banco_16 *este, uvria_ElencoLivre_16 *lista, uvria_Ficha_16 *jogador, const uvria_DadosNoTime_16 *dados)
{
    (void)este;
    int32_t *ids = uvria_novo_vetor((lista->total + 1) * sizeof *ids, 0, 0);
    uvria_DadosNoTime_16 *novos = uvria_novo_vetor((lista->total + 1) * sizeof *novos, 0, 0);
    if (lista->total) {
        memcpy(ids, lista->ids, lista->total * sizeof *ids);
        memcpy(novos, lista->dados, lista->total * sizeof *novos);
    }
    ids[lista->total] = jogador->id;
    uvria_DadosNoTime_16 *d = &novos[lista->total];
    d->papeis = dados->papeis;
    d->posicao = dados->posicao;
    d->numero = lista->time == UVRIA_SEM_CLUBE_16 ? dados->numero : uvria_escolhe_numero(lista->time, jogador, dados->numero);
    lista->total++;
    if (lista->ids) uvria_apaga_vetor(lista->ids);
    if (lista->dados) uvria_apaga_vetor(lista->dados);
    lista->dados = novos;
    lista->ids = ids;
}

/* _ZN9CDataBase9SaveLinksEPKc @001af518 : com nome, grava ali em vez do arquivo da vaga */
void uvria_CDataBase_SaveLinks(uvria_Banco_16 *este, const char *nome)
{
    char arquivo[256], caminho[256];
    snprintf(arquivo, sizeof arquivo, "teamplayerlinks_%i.dat", este->vaga);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", arquivo);
    if (nome) strlcpy(caminho, nome, sizeof caminho);

    const uvria_ElencoLivre_16 *livres = &B->sem_clube;
    int32_t bytes = 16 + livres->total * 8;
    for (int i = 0; i < este->total_elencos; i++) bytes += este->elencos[i].total ? (int32_t)sizeof(uvria_Elenco_16) : 8;

    int32_t *saida = uvria_novo_vetor(bytes, 0, 0), *p = saida;
    *p++ = este->versoes[2];
    *p++ = este->total_elencos + 1;
    *p++ = livres->time;
    *p++ = livres->total;
    if (livres->total) {
        memcpy(p, livres->dados, livres->total * sizeof *livres->dados);
        p += livres->total;
        memcpy(p, livres->ids, livres->total * sizeof *livres->ids);
        p += livres->total;
    }
    for (int i = 0; i < este->total_elencos; i++) {
        const uvria_Elenco_16 *e = &este->elencos[i];
        *p++ = e->time;
        *p++ = e->total;
        if (!e->total) continue;
        __builtin_memset(p,0,sizeof e->dados);
        memcpy(p,e->dados,(e->total>0 && e->total<UVRIA_VAGAS_16)
              ? (size_t)e->total * sizeof e->dados[0] : sizeof e->dados);
        p += UVRIA_VAGAS_16;
        __builtin_memset(p,0,sizeof e->ids);
        memcpy(p,e->ids,(e->total>0 && e->total<UVRIA_VAGAS_16)
              ? (size_t)e->total * sizeof e->ids[0] : sizeof e->ids);
        p += UVRIA_VAGAS_16;
    }
    uvria_CDataBase_CompressFile((uint8_t *)saida, bytes, caminho);
    if (saida) uvria_apaga_vetor(saida);
}

/* _ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi @001b5984 : monta o time inteiro; gestão do tipo 2 traz a própria escalação. Guarda: time que não existe */
void uvria_CDataBase_ExpandTeam(uvria_Time_16 *time, uvria_Ficha_16 *jogadores, uvria_Ficha_16 *tecnico, int32_t id, uvria_CTeamManagement *gestao, int32_t lado, bool cansados, int32_t cansaco)
{
    time->tecnico = NULL;
    if (gestao && uvria_CTeamManagement_GetType(gestao) == 2) {
        time->id = id;
        time->total_jogadores = uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(gestao));
        time->formacao = uvria_CTeamManagement_GetTactics(gestao)->formacao;
        time->estilo = uvria_CTeamManagement_GetTactics(gestao)->estilo;
    } else {
        const uvria_Time_16 *base = uvria_CDataBase_GetTeamByID(id);
        if (base) memmove(time, base, sizeof *time);
        if (tecnico) {
            time->tecnico = tecnico;
            *tecnico = uvria_CDataBase_GetManager(B, id);
        }
        const uvria_Elenco_16 *e = uvria_acha_elenco(id);
        time->total_jogadores = e ? e->total : 0;
    }
    if (jogadores) {
        time->jogadores = jogadores;
        uvria_CDataBase_PlayersLoad(B, time, gestao, lado);
    }
    if (gestao) {
        uvria_CTeam_SetTeamMan(time, gestao);
        if (uvria_CTeamManagement_GetType(gestao)) {
            if (uvria_CTeamManagement_GetType(gestao) == 1) uvria_CDataBase_SetPlayerGameVarsFromSeasonState(time);
            return;
        }
    }
    uvria_CDataBase_ResetPlayerGameVars(time, cansados, cansaco);
}

static int32_t uvria_media(int32_t soma, int32_t quantos)
{
    return quantos > 0 ? soma / quantos : 0;
}

/* _ZN9CDataBase19CalculateTeamRatingEiP15CTeamManagement @001b5674 : média dos 18 melhores; goleiro conta na defesa. Guarda: time que não existe ou sem jogadores. Morto: sem jogadores a original divide por zero */
void uvria_CDataBase_CalculateTeamRating(uvria_Banco_16 *este, int32_t id, uvria_CTeamManagement *gestao)
{
    uvria_Time_16 *time = uvria_CDataBase_GetTeamByID(id);
    if (!uvria_acha_elenco(id) || !time) return;
    uvria_Ficha_16 fichas[UVRIA_VAGAS_16];
    uvria_CDataBase_ExpandTeam(time, fichas, NULL, id, gestao, -1, false, 0);
    uvria_PU_InsertionSortTPlayerInfo(fichas, time->total_jogadores, uvria_PU_GetPlayerRating_ficha);

    int32_t total = time->total_jogadores < 18 ? time->total_jogadores : 18;
    int32_t defesa = 0, meio = 0, ataque = 0, defensores = 0, meias = 0, atacantes = 0;
    for (int i = 0; i < total; i++) {
        uvria_Ficha_16 *j = &fichas[i];
        switch (uvria_PU_GetGeneralPosFromPos(j->posicao_no_time)) {
        case 0: defesa += uvria_PU_GetPlayerKeepingRating(j); defensores++; break;
        case 1: defesa += uvria_PU_GetPlayerDefenceRating(j); defensores++; break;
        case 2: meio += uvria_PU_GetPlayerMidfieldRating(j); meias++; break;
        case 3: ataque += uvria_PU_GetPlayerAttackRating(j); atacantes++; break;
        }
    }
    time->defesa = uvria_media(defesa, defensores);
    time->meio = uvria_media(meio, meias);
    time->ataque = uvria_media(ataque, atacantes);
    time->nota = uvria_media(defesa + meio + ataque, total);
    if (time->nota > este->maior_nota_time) este->maior_nota_time = time->nota;
    if (time->nota < este->menor_nota_time) este->menor_nota_time = time->nota;
}

/* _ZN9CDataBase12RemovePlayerEP11TPlayerInfoi23TTeamSpecificPlayerDatabbb @001b8590 : se o elenco não pode ficar menor e `troca`, entra um substituto */
int32_t uvria_CDataBase_RemovePlayer(uvria_Ficha_16 *jogador, int32_t time, uvria_DadosNoTime_16 dados, bool troca, bool sem_clube, bool grava)
{
    const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(time);
    int32_t pode = uvria_CTransfers_CanRemovePlayer(time, jogador);
    if (pode == 2) {
        if (time == UVRIA_SEM_CLUBE_16) uvria_CDataBase_RemovePlayerFromDynamicLink(B, &B->sem_clube, jogador->id);
        else {
            uvria_CDataBase_RemovePlayerFromLink(B, time, jogador->id);
            if (sem_clube) {
                uvria_CDataBase_AddPlayer(jogador, UVRIA_SEM_CLUBE_16, time, dados, false, grava, false, -1, true);
                uvria_CSeason_NewTransfer(jogador->id, time, UVRIA_SEM_CLUBE_16, 0, grava);
            }
        }
    } else {
        if (!troca) return pode;
        int32_t do_usuario = B->vaga == 1 ? uvria_CSeason_GetUserTeamID() : -1;
        int32_t id = jogador->id, posicao = jogador->posicao_no_time;
        uvria_DadosNoTime_16 dados_novo = {0};
        int32_t time_novo = 0;
        uvria_Ficha_16 novo = uvria_CDataBase_FindReplacementPlayer(B, id, posicao, uvria_PU_GetPlayerRating_id(id), time, &dados_novo, &time_novo, do_usuario, -1, NULL, 0);
        uvria_CDataBase_RemovePlayerFromLink(B, time, jogador->id);
        uvria_CDataBase_AddPlayer(&novo, time, time_novo, dados_novo, false, grava, false, -1, true);
    }
    if (time != UVRIA_SEM_CLUBE_16) uvria_CDataBase_VerifyLink(B, jogador, jogador->posicao, time, &dados, -1, -1, NULL, 0, -1);
    if (t) uvria_CDataBase_CalculateTeamRating(B, time, NULL);
    if (uvria_CSeason_GetUserTeamID() == time) {
        uvria_CTeamManagement_RemovePlayer(uvria_CSeason_GetTeamManagement(), jogador->id);
        uvria_CSeason_Save(false, NULL);
    }
    return pode;
}

/* _ZN9CDataBase18PopulateLinksArrayEP8CXGSFileRiP22TDynamicTeamPlayerLink @001afb14 : defeito da original: sem `livres`, a lista dos sem clube é montada e perdida. Guarda: arquivo que não abre */
uvria_Elenco_16 *uvria_CDataBase_PopulateLinksArray(uvria_Banco_16 *este, uvria_CXGSFile *arquivo, int32_t *total, uvria_ElencoLivre_16 *livres)
{
    int32_t bytes;
    bool falhou;
    uvria_ArquivoElencos_16 *a = uvria_CDataBase_UncompressFile(arquivo, &bytes, &falhou, true, 0);
    if (!a) {
        *total = 0;
        return NULL;
    }
    este->versoes[2] = a->versao;
    *total = a->total_mais_1 - 1;
    uvria_Elenco_16 *elencos = uvria_novo_vetor(*total * sizeof *elencos, 0, 0);
    for (int i = 0; i < *total; i++) {
        memset(elencos[i].dados, 0, sizeof elencos[i].dados);
        memset(elencos[i].ids, 0xff, sizeof elencos[i].ids);
    }

    uvria_ElencoLivre_16 perdida;
    if (!livres) livres = &perdida;
    livres->time = a->time_livre;
    livres->total = a->total_livres;
    livres->dados = NULL;
    livres->ids = NULL;
    const int32_t *p = a->resto;
    if (livres->total) {
        livres->dados = uvria_novo_vetor(livres->total * sizeof *livres->dados, 0, 0);
        livres->ids = uvria_novo_vetor(livres->total * sizeof *livres->ids, 0, 0);
        memcpy(livres->dados, p, livres->total * sizeof *livres->dados);
        p += livres->total;
        memcpy(livres->ids, p, livres->total * sizeof *livres->ids);
        p += livres->total;
    }
    for (int i = 0; i < *total; i++) {
        elencos[i].time = *p++;
        elencos[i].total = *p++;
        if (!elencos[i].total) continue;
        memcpy(elencos[i].dados, p, sizeof elencos[i].dados);
        p += UVRIA_VAGAS_16;
        memcpy(elencos[i].ids, p, sizeof elencos[i].ids);
        p += UVRIA_VAGAS_16;
    }
    uvria_apaga_vetor(a);
    return elencos;
}

/* _ZN9CDataBase9LoadLinksEv @001af818 : a vaga sem arquivo ganha uma cópia da vaga 0. Defeito da original: se essa cópia não abre para gravar, a outra fica aberta. Guarda: arquivo que não abre */
void uvria_CDataBase_LoadLinks(uvria_Banco_16 *este)
{
    int32_t versao = este->vaga ? uvria_CDataBase_GetFileVersion(este->vaga, 0) : -1;
    char nome[256], caminho[256], padrao[256];
    snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", este->vaga);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen(caminho, "rb", 0);
    este->elencos_novos = false;
    if (!f || !f->vt->aberto(f)) {
        if (f) f->vt->destroi_e_apaga(f);
        uvria_CXGSFile *copia = uvria_CXGSFileSystem_fopen(caminho, "wb", 0);
        snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", 0);
        snprintf(padrao, sizeof padrao, "DOCS:/%s", nome);
        uvria_CXGSFile *original = uvria_CXGSFileSystem_fopen(padrao, "rb", 0);
        if (!copia || !copia->vt->aberto(copia)) {
            if (copia) copia->vt->destroi_e_apaga(copia);
            return;
        }
        if (!original) {
            copia->vt->destroi_e_apaga(copia);
            return;
        }
        int32_t bytes = (int32_t)original->vt->atributos(original)->tamanho;
        void *dados = uvria_novo_vetor(bytes < 0 ? UINT32_MAX : (uint32_t)bytes, 0, 0);
        original->vt->Read(original, dados, (uint32_t)bytes);
        copia->vt->Write(copia, dados, (uint32_t)bytes);
        if (dados) uvria_apaga_vetor(dados);
        copia->vt->destroi_e_apaga(copia);
        original->vt->destroi_e_apaga(original);
        f = uvria_CXGSFileSystem_fopen(caminho, "rb", 0);
    } else if (este->vaga == 1 && uvria_CDataBase_GetFileVersion(1, 1) < versao) este->elencos_novos = true;

    uvria_solta_elencos(este);
    este->elencos = uvria_CDataBase_PopulateLinksArray(este, f, &este->total_elencos, &este->sem_clube);
}

/* _ZN9CDataBase15TTeamROMtoTTeamEP8TTeamROMP5CTeam @001ae8dc */
void uvria_CDataBase_TTeamROMtoTTeam(uvria_Banco_16 *este, uvria_TimeGravado_16 *gravado, uvria_Time_16 *time)
{
    (void)este;
    static const uint8_t uvria_ordem[5] = {0, 3, 4, 1, 2};
    time->id = gravado->id;
    time->pais = uvria_MCU_GetCountryFromTeamID(gravado->id);
    time->liga = gravado->liga;
    time->rival = gravado->rival;
    time->ataque = gravado->ataque;
    time->meio = gravado->meio;
    time->defesa = gravado->defesa;
    time->nota = (gravado->ataque + gravado->defesa + gravado->meio) / 3;
    time->desconhecido_e0 = gravado->desconhecido_e4;
    time->formacao = gravado->formacao;
    time->estilo = 50;
    const uvria_Elenco_16 *e = uvria_acha_elenco(gravado->id);
    time->total_jogadores = e ? e->total : 0;
    for (int i = 0; i < 5; i++) time->papeis[i] = gravado->papeis[uvria_ordem[i]];
    time->classico = gravado->classico;
    for (int i = 0; i < 4; i++) {
        time->modelos[i] = gravado->modelos[i];
        time->detalhes[i] = gravado->detalhes[i];
        time->uniformes[i] = gravado->uniformes[i];
    }
    time->modelos[4] = gravado->modelos[2];
    time->detalhes[4] = gravado->detalhes[2];
    time->uniformes[4] = uvria_s_iDefaultThirdGKCols;
    time->desconhecido_ee[0] = gravado->desconhecido_100[0];
    time->desconhecido_ee[1] = gravado->desconhecido_100[1];
    time->desconhecido_f0 = gravado->desconhecido_11c;
    time->copas = gravado->desconhecido_124;
    memcpy(time->desenho, gravado->desenho, sizeof time->desenho);
    time->jogadores = NULL;
    uvria_CTeam_SetTeamMan(time, NULL);
}

/* _ZN9CDataBase9LoadTeamsEv @001aecb8 : guarda: arquivo que não abre */
void uvria_CDataBase_LoadTeams(uvria_Banco_16 *este)
{
    if (este->times) uvria_solta_times(este);
    char nome[256];
    snprintf(nome, sizeof nome, "DOCS:/%s", "teams.dat");
    int32_t bytes;
    bool falhou;
    uvria_ArquivoTimes_16 *a = uvria_CDataBase_UncompressFile(uvria_CXGSFileSystem_fopen(nome, "rb", 0), &bytes, &falhou, true, 0);
    if (!a) return;
    este->versoes[0] = a->versao;
    int32_t total = a->total;
    memset(este->times_na_liga, 0, sizeof este->times_na_liga);
    memset(este->ids_da_liga, 0xff, sizeof este->ids_da_liga);
    este->total_times = total;

    uvria_VetorDeTimes_16 *v = uvria_novo_vetor(sizeof *v + total * sizeof v->times[0], 0, 0);
    v->tamanho_do_time = sizeof v->times[0];
    v->quantos = total;
    for (int i = 0; i < total; i++) uvria_CTeam_cria(&v->times[i]);
    este->times = v->times;
    este->maior_id_time = 0;
    for (int i = 0; i < total; i++) {
        uvria_TimeGravado_16 gravado = a->times[i];
        uvria_Time_16 *t = &este->times[i];
        uvria_CDataBase_TTeamROMtoTTeam(este, &gravado, t);
        int32_t *na_liga = &este->times_na_liga[t->liga + 1];
        este->ids_da_liga[t->liga + 1][*na_liga] = t->id;
        (*na_liga)++;
        if (t->id > este->maior_id_time) este->maior_id_time = t->id;
    }
    uvria_apaga_vetor(a);
}

/* _ZN9CDataBase4InitE9ESaveSlotb @001b5e34 : morto: criar o banco de novo no meio do caminho, porque ele já está em uso ali */
void uvria_CDataBase_Init(int32_t vaga, bool de_novo)
{
    if (!de_novo && uvria_banco_16()->vaga == vaga) return;
    uvria_banco_16()->vaga = vaga;
    uvria_CDataBase_LoadPlayers(B);
    uvria_CDataBase_LoadLinks(B);
    uvria_CDataBase_LoadTeams(B);
    uvria_CDataBase_ValidateLinks(B);
    uvria_CDataBase_CalculatePlayerStats(B);
    if (!B->personalizados) {
        B->personalizados = uvria_CCustomData_cria(uvria_novo(sizeof *B->personalizados, 0, 0));
        uvria_CCustomData_Load(B->personalizados, B->vaga);
    }
    uvria_CPlayerDevelopment_Initialize(vaga, de_novo);
    if (!B->tem_atualizacao)
        for (int i = 0; i < B->total_times; i++) uvria_CDataBase_CalculateTeamRating(B, B->times[i].id, NULL);
    B->iniciado = true;
    if ((B->versoes[2] == B->versoes[3]) == B->versoes[0]) B->tem_atualizacao = false;
}

static void uvria_ordena_ligacoes(uvria_LigacaoSimples_16 *lista, int32_t total)
{
    for (int i = 1; i < total; i++) {
        uvria_LigacaoSimples_16 esta = lista[i];
        int j = i;
        for (; j > 0 && lista[j - 1].jogador > esta.jogador; j--) lista[j] = lista[j - 1];
        lista[j] = esta;
    }
}
static bool uvria_tem_time(const int32_t *times, int32_t total, int32_t time)
{
    for (int i = 0; i < total; i++)
        if (times[i] == time) return true;
    return false;
}
/* os times de `estes` que não estão em `outros` viram transferências */
static void uvria_anota_diferenca(uvria_Transferencia_16 *saida, int32_t *total, int32_t jogador, const int32_t *estes, int32_t n_estes, const int32_t *outros, int32_t n_outros, bool saiu)
{
    for (int i = 0; i < n_estes; i++) {
        if (uvria_tem_time(outros, n_outros, estes[i])) continue;
        uvria_Transferencia_16 *t = &saida[*total];
        t->time = estes[i];
        t->saiu = saiu;
        t->jogador = jogador;
        (*total)++;
    }
}

/* _ZN9CDataBase18CalculateTransfersEP21TTeamPlayerLinkSimpleiS1_iRi @001b256c : compara os elencos de antes com os de agora; saídas primeiro e, em cada grupo, por time */
uvria_Transferencia_16 *uvria_CDataBase_CalculateTransfers(uvria_Banco_16 *este, uvria_LigacaoSimples_16 *antes, int32_t total_antes, uvria_LigacaoSimples_16 *depois, int32_t total_depois, int32_t *total)
{
    uvria_ordena_ligacoes(antes, total_antes);
    uvria_ordena_ligacoes(depois, total_depois);
    *total = 0;
    uvria_Transferencia_16 *saida = uvria_novo_vetor((total_antes < total_depois ? total_depois : total_antes) * 2 * sizeof *saida, 0, 0);
    for (int i = 0; i < este->total_jogadores; i++) {
        int32_t id = B->jogadores->jogadores[i].id;
        uvria_TimesDoJogador_16 tinha, tem;
        int32_t n_tinha, n_tem;
        memset(&tinha, 0xff, sizeof tinha);
        memset(&tem, 0xff, sizeof tem);
        bool a = uvria_CDataBase_GetSimpleLinkTeamIDsFromPlayerID(depois, total_depois, id, &tem, &n_tem);
        bool b = uvria_CDataBase_GetSimpleLinkTeamIDsFromPlayerID(antes, total_antes, id, &tinha, &n_tinha);
        if (!a && !b) continue;
        uvria_anota_diferenca(saida, total, id, tinha.ids, n_tinha, tem.ids, n_tem, true);
        uvria_anota_diferenca(saida, total, id, tem.ids, n_tem, tinha.ids, n_tinha, false);
    }
    for (int i = 1; i < *total; i++) {
        uvria_Transferencia_16 esta = saida[i];
        int j = i;
        for (; j > 0; j--) {
            const uvria_Transferencia_16 *t = &saida[j - 1];
            if (t->saiu > esta.saiu || (t->saiu == esta.saiu && t->time <= esta.time)) break;
            saida[j] = *t;
        }
        saida[j] = esta;
    }
    return saida;
}

/* _ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi @001b7148 : 2 longo, 1 médio, 0 curto. Guarda: outro tamanho. Morto: nesse caso a original mede um texto nulo e cai */
const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a)
{
    (void)a;
    static const char *const uvria_nomes[3] = {"TXT_TEAMNAMESHORT_%i", "TXT_TEAMNAMEMED_%i", "TXT_TEAMNAMELONG_%i"};
    if (time == -1) return uvria_FTSstring(1646);
    const uvria_TCustomTeamData *meu = NULL;
    if (editado && B->personalizados) meu = uvria_CCustomData_GetTeamDataByID(B->personalizados, time);
    void *idioma = uvria_CTextDatabase_GetLangDatabase(2);
    if (tamanho < 0 || tamanho > 2) return u"";
    if (meu) return tamanho == 2 ? meu->nome : meu->sigla;
    char chave[256];
    snprintf(chave, sizeof chave, uvria_nomes[tamanho], time);
    return uvria_CXGSLangDatabase_GetUnicodeTextByName(idioma, chave);
}

/* acerta quantos têm um papel: dá a quem é titular e não tem, ou tira dos primeiros */
static void uvria_acerta_papel(uvria_Elenco_16 *e, uint16_t papel, int32_t certo)
{
    int32_t tem = 0;
    for (int i = 0; i < e->total; i++) tem += (e->dados[i].papeis & papel) != 0;
    if (tem == certo) return;
    bool falta = tem < certo;
    for (int i = 0; i < e->total && tem != certo; i++) {
        uint16_t *p = &e->dados[i].papeis;
        if (!falta && (*p & papel)) {
            *p ^= papel;
            tem--;
        } else if (falta && !(*p & papel) && (papel == UVRIA_TITULAR_16 || (*p & UVRIA_TITULAR_16))) {
            *p |= papel;
            tem++;
        }
    }
}

/* _ZN9CDataBase7FixLinkER15TTeamPlayerLink @001b0ac8 : camisas de 1 a 99, onze titulares e um dono para cada papel. Morto: faltar número, porque as 32 vagas não ocupam 98 */
void uvria_CDataBase_FixLink(uvria_Elenco_16 *elenco)
{
    if (elenco->total <= 0) return;
    for (int i = 0; i < elenco->total; i++) {
        uvria_DadosNoTime_16 *d = &elenco->dados[i];
        if (d->numero >= 1 && d->numero <= 99) continue;
        d->numero = uvria_numero_livre(&B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, elenco->time)], d->posicao == 0);
    }
    uvria_acerta_papel(elenco, UVRIA_TITULAR_16, 11);
    for (uint16_t papel = 2; papel <= 32; papel <<= 1) uvria_acerta_papel(elenco, papel, 1);
}

static uint8_t uvria_evolui(uint8_t valor, int8_t ganho)
{
    uint8_t novo = valor + ganho;
    return novo > 100 ? 100 : novo;
}

/* _ZN9CDataBase15PlayerROMtoInfoEP10TPlayerROMP11TPlayerInfoibi @001b4efc : time -2 = sem dados do elenco; em rede, valem os que o adversário mandou */
void uvria_CDataBase_PlayerROMtoInfo(uvria_Banco_16 *este, const uvria_FichaGravada_16 *gravada, uvria_Ficha_16 *ficha, int32_t time, bool evoluido, int32_t lado)
{
    (void)este;
    const uvria_Evolucao_16 *e = uvria_CPlayerDevelopment_GetPlayerDeltas(gravada->id);
    const uvria_DadosNoTime_16 *d = NULL;
    if (uvria_XNET_bAreLinked && uvria_XNET_bTeamsSwapped) {
        const uvria_TimeEmRede_16 *t = &uvria_XNET_cTeams[lado];
        for (int i = 0; i < t->total; i++)
            if (t->jogadores[i].id == gravada->id) {
                e = &t->evolucao[i];
                d = &t->dados[i];
            }
    }
    if (!d && time != -2) d = uvria_dados_no_banco(time, gravada->id);

    uvria_copia_ficha(gravada, ficha);
    ficha->desconhecido_72 = gravada->desconhecido_51;
    ficha->desconhecido_51 = 0;
    ficha->posicao_no_time = d ? d->posicao : ficha->posicao;
    if (d) ficha->numero = d->numero;
    if (!e || !evoluido) return;
    ficha->velocidade = uvria_evolui(ficha->velocidade, e->velocidade);
    ficha->aceleracao = uvria_evolui(ficha->aceleracao, e->aceleracao);
    ficha->folego = uvria_evolui(ficha->folego, e->folego);
    ficha->forca = uvria_evolui(ficha->forca, e->forca);
    ficha->dominio = uvria_evolui(ficha->dominio, e->dominio);
    ficha->passe = uvria_evolui(ficha->passe, e->passe);
    ficha->cruzamento = uvria_evolui(ficha->cruzamento, e->cruzamento);
    ficha->chute = uvria_evolui(ficha->chute, e->chute);
    ficha->cabeceio = uvria_evolui(ficha->cabeceio, e->cabeceio);
    ficha->desarme = uvria_evolui(ficha->desarme, e->desarme);
    ficha->bola_parada = uvria_evolui(ficha->bola_parada, e->bola_parada);
    ficha->defesa = uvria_evolui(ficha->defesa, e->defesa);
    ficha->maos = uvria_evolui(ficha->maos, e->maos);
    ficha->presenca = uvria_evolui(ficha->presenca, e->presenca);
}

/* _ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi @001b3c78 : o nome do Modo Editar vale mais que o do arquivo, e o que veio pela rede, mais que os dois */
bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado)
{
    const uvria_TCustomPlayerData *p = B->personalizados ? uvria_CCustomData_GetCustomPlayerData(B->personalizados, id) : NULL;
    uvria_FichaGravada_16 local;
    if (!gravada) gravada = &local;
    const uvria_FichaGravada_16 *g = uvria_acha_ficha(id);
    if (!g) return false;
    *gravada = *g;
    uvria_CDataBase_PlayerROMtoInfo(B, gravada, sai, time, evoluido, lado);
    if (p) {
        uvria_xstrlcpy(sai->nomes[1], p->nomes[1], 17);
        uvria_xstrlcpy(sai->nomes[0], p->nomes[0], 17);
        sai->desconhecido_71 = p->desconhecido_4;
    }
    if (!uvria_XNET_bAreLinked) return true;
    for (int t = 0; t < 2; t++) {
        const uvria_TimeEmRede_16 *r = &uvria_XNET_cTeams[t];
        if (r->time != time) continue;
        for (int i = 0; i < r->total; i++) {
            if (r->jogadores[i].id != id) continue;
            uvria_xstrlcpy(sai->nomes[1], r->jogadores[i].nomes[1], 17);
            uvria_xstrlcpy(sai->nomes[0], r->jogadores[i].nomes[0], 17);
        }
    }
    return true;
}

/* _ZN9CDataBase11PlayersLoadEP5CTeamP15CTeamManagementi @001b5ba4 : guarda: time sem elenco */
void uvria_CDataBase_PlayersLoad(uvria_Banco_16 *este, uvria_Time_16 *time, uvria_CTeamManagement *gestao, int32_t lado)
{
    (void)este;
    uvria_Elenco_16 *e;
    if (gestao) {
        e = uvria_novo(sizeof *e, 0, 0);
        memset(e->dados, 0, sizeof e->dados);
        memset(e->ids, 0xff, sizeof e->ids);
        e->time = time->id;
        e->total = uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(gestao));
        time->total_jogadores = e->total;
        for (int i = 0; i < e->total; i++) {
            int32_t id = uvria_CTeamManagement_GetPlayerID(gestao, i);
            e->ids[i] = id;
            for (int papel = 0; papel < 5; papel++)
                if (uvria_CTeamRoles_GetPlayerRole(uvria_CTeamManagement_GetRoles(gestao), papel) == id) time->papeis[papel] = id;
        }
    } else e = uvria_acha_elenco(time->id);
    if (!e) return;
    int32_t total = uvria_XNET_bAreLinked ? time->total_jogadores : e->total;
    for (int i = 0; i < total; i++) uvria_CDataBase_GetPlayerInfo(&time->jogadores[i], e->ids[i], time->id, true, NULL, lado);
    if (gestao) uvria_apaga(e);
}

/* _ZN9CDataBase15AddPlayerToLinkEiP11TPlayerInfoPK23TTeamSpecificPlayerData @001b1da0 : quem chega toma os papéis do titular pior da mesma posição. Guarda: time sem elenco. Morto: time sem elenco, banco sem elencos depois de achar um, e faltar número (32 vagas não ocupam 98) */
void uvria_CDataBase_AddPlayerToLink(uvria_Banco_16 *este, int32_t time, uvria_Ficha_16 *jogador, const uvria_DadosNoTime_16 *dados)
{
    (void)este;
    uvria_Elenco_16 *e = uvria_acha_elenco(time);
    if (!e || e->total >= UVRIA_VAGAS_16) return;
    uvria_DadosNoTime_16 *novo = &e->dados[e->total];
    e->ids[e->total] = jogador->id;
    novo->papeis = 0;
    novo->posicao = dados->posicao;
    novo->numero = e->time == UVRIA_SEM_CLUBE_16 ? dados->numero : uvria_escolhe_numero(e->time, jogador, dados->numero);
    e->total++;

    int32_t menor = uvria_PU_GetPlayerRating_id(jogador->id), pior = -1;
    for (int i = 0; i < e->total; i++) {
        uvria_Ficha_16 f;
        if (!(e->dados[i].papeis & UVRIA_TITULAR_16) || !uvria_CDataBase_GetPlayerInfo(&f, e->ids[i], -2, true, NULL, -1)) continue;
        if (!uvria_PU_IsPositionEquivalent(jogador->posicao, f.posicao)) continue;
        int32_t nota = uvria_PU_GetPlayerRating_id(f.id);
        if (nota < menor) {
            menor = nota;
            pior = i;
        }
    }
    if (pior == -1) return;
    uint16_t papeis = e->dados[pior].papeis;
    e->dados[pior].papeis = 0;
    e->dados[e->total - 1].papeis = papeis;
}

/* o candidato e o time de onde ele viria */
typedef struct { uvria_Ficha_16 ficha; int32_t time; } uvria_Candidato_16;
enum { UVRIA_CANDIDATOS_16 = 10 };

static uvria_Time_16 *uvria_sorteia_time(int32_t evita)
{
    for (;;) {
        uvria_Time_16 *t = &B->times[uvria_XSYS_Random(B->total_times)];
        if (evita != -1 && t->id == evita) continue;
        if (uvria_CTransfers_IsValidSearchTeam(t->id)) return t;
    }
}
static bool uvria_ja_transferido(const uvria_Transferencia_16 *lista, int32_t total, int32_t id)
{
    for (int i = 0; lista && i < total; i++)
        if (lista[i].jogador == id) return true;
    return false;
}
static bool uvria_esta_no_elenco(const uvria_Elenco_16 *e, int32_t id)
{
    for (int i = 0; e && i < e->total; i++)
        if (e->ids[i] == id) return true;
    return false;
}

/* _ZN9CDataBase21FindReplacementPlayerEiiiiR23TTeamSpecificPlayerDataRii8ECountryP15TPlayerTransferi @001b17c8 : sorteia dez da mesma área e fica com o de nota mais próxima. Guarda: time sem elenco. Morto: esse mesmo caso, em que a original cai; e candidato vindo do mercado (-1), porque nenhum time do banco tem esse número */
uvria_Ficha_16 uvria_CDataBase_FindReplacementPlayer(uvria_Banco_16 *este, int32_t jogador, int32_t posicao, int32_t nota, int32_t time, uvria_DadosNoTime_16 *dados, int32_t *time_novo, int32_t evita, int32_t pais, uvria_Transferencia_16 *transferencias, int32_t total)
{
    (void)este;
    int32_t setor = uvria_PU_GetGeneralPosFromPos(posicao);
    const uvria_Elenco_16 *meu = uvria_acha_elenco(time);
    uvria_Candidato_16 c[UVRIA_CANDIDATOS_16];
    int32_t quantos = 0;
    while (quantos < UVRIA_CANDIDATOS_16) {
        const uvria_Time_16 *t = uvria_sorteia_time(evita);
        const uvria_Elenco_16 *e = &B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, t->id)];
        for (int i = 0; i < e->total; i++) {
            int32_t setor_dele = uvria_PU_GetGeneralPosFromPos(e->dados[i].posicao), id = e->ids[i];
            if (id == jogador || uvria_ja_transferido(transferencias, total, id) || uvria_esta_no_elenco(meu, id) || setor_dele != setor) continue;
            uvria_Ficha_16 f;
            if (!uvria_acha_ficha(id) || !uvria_CDataBase_GetPlayerInfo(&f, id, t->id, true, NULL, -1)) break;
            if (pais != -1 && f.nacionalidade != pais) continue;
            c[quantos].ficha = f;
            c[quantos++].time = t->id;
            break;
        }
    }

    uvria_Candidato_16 *melhor = &c[0];
    int32_t menor = 0;
    for (int i = 0; i < UVRIA_CANDIDATOS_16; i++) {
        int32_t diferenca = abs(uvria_PU_GetPlayerRating_ficha(&c[i].ficha) - nota);
        if (i == 0 || diferenca < menor) {
            menor = diferenca;
            melhor = &c[i];
        }
    }
    const uvria_Elenco_16 *e = &B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, melhor->time)];
    int i = 0;
    while (i < UVRIA_VAGAS_16 - 1 && e->ids[i] != melhor->ficha.id) i++;
    *dados = e->dados[i];
    *time_novo = melhor->time;
    return melhor->ficha;
}

static bool uvria_escala_por_posicao(uvria_Elenco_16 *e, int32_t posicao)
{
    for (int i = 0; i < e->total; i++)
        if (!(e->dados[i].papeis & UVRIA_TITULAR_16) && e->dados[i].posicao == posicao) {
            e->dados[i].papeis |= UVRIA_TITULAR_16;
            return true;
        }
    return false;
}
static bool uvria_escala_por_setor(uvria_Elenco_16 *e, int32_t setor)
{
    for (int i = 0; i < e->total; i++)
        if (!(e->dados[i].papeis & UVRIA_TITULAR_16) && uvria_PU_GetGeneralPosFromPos(e->dados[i].posicao) == setor) {
            e->dados[i].papeis |= UVRIA_TITULAR_16;
            return true;
        }
    return false;
}
/* o primeiro titular que serve ganha o papel; só o de capitão (2) pode ficar com goleiro */
static void uvria_entrega_papel(uvria_Elenco_16 *e, uint16_t papel)
{
    for (int i = 0; i < e->total; i++) {
        uvria_DadosNoTime_16 *d = &e->dados[i];
        if ((papel == 2 || d->posicao) && (d->papeis & (papel | UVRIA_TITULAR_16)) == UVRIA_TITULAR_16) {
            d->papeis |= papel;
            return;
        }
    }
}
static int32_t uvria_conta_papel(const uvria_Elenco_16 *e, uint16_t papel)
{
    int32_t n = 0;
    for (int i = 0; i < e->total; i++) n += (e->dados[i].papeis & papel) != 0;
    return n;
}

/* _ZN9CDataBase10VerifyLinkEP11TPlayerInfoiiPK23TTeamSpecificPlayerDatai8ECountryP15TPlayerTransferii @001b1100 : depois de uma saída, completa 16 jogadores e passa adiante os papéis de quem saiu. Guarda: time sem elenco, setor inválido. Morto: sem elenco a original cai; a contagem de menos de 4 jogadores, porque aqui são 16 ou mais; e faltar quem herde a braçadeira: o capitão é um só e acabou de sair, então os outros titulares servem */
void uvria_CDataBase_VerifyLink(uvria_Banco_16 *este, uvria_Ficha_16 *jogador, int32_t posicao, int32_t time, const uvria_DadosNoTime_16 *dados, int32_t evita, int32_t pais, uvria_Transferencia_16 *transferencias, int32_t total, int32_t nota)
{
    /* por setor de quem saiu: onde procurar o novo titular, em ordem */
    static const uint8_t uvria_setores[4][4] = {{0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 1, 0}, {3, 2, 1, 0}};
    (void)este;
    uvria_Elenco_16 *e = uvria_acha_elenco(time);
    if (!e) return;
    while (e->total < 16) {
        uvria_DadosNoTime_16 dados_novo;
        int32_t time_novo;
        uvria_Ficha_16 novo = uvria_CDataBase_FindReplacementPlayer(B, jogador->id, posicao, nota, time, &dados_novo, &time_novo, evita, pais, transferencias, total);
        uvria_CDataBase_AddPlayer(&novo, time, time_novo, dados_novo, true, false, false, -1, true);
    }
    if (dados) {
        if ((dados->papeis & UVRIA_TITULAR_16) && !uvria_escala_por_posicao(e, posicao) && (uint8_t)jogador->setor < 4)
            for (int i = 0; i < 4 && !uvria_escala_por_setor(e, uvria_setores[jogador->setor][i]); i++) {}
        for (uint16_t papel = 2; papel <= 32; papel <<= 1)
            if (dados->papeis & papel) uvria_entrega_papel(e, papel);
    }
    bool certo = uvria_conta_papel(e, UVRIA_TITULAR_16) == 11;
    for (uint16_t papel = 2; papel <= 32; papel <<= 1) certo = certo && uvria_conta_papel(e, papel) == 1;
    if (!certo) uvria_CDataBase_FixLink(e);
}

enum { UVRIA_EVENTO_ELENCO_16 = 0x6a };
static void uvria_avisa_sem_ficha(int32_t jogador, int32_t time)
{
    uvria_letra texto[256];
    uvria_xsprintf(texto, u"Player ID = %i, Team ID = %i", jogador, time);
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_ELENCO_16, false, texto, uvria_aEvents[UVRIA_EVENTO_ELENCO_16]);
}
/* o id do time que vem antes ou depois do vizinho na lista de times */
static int32_t uvria_id_ao_lado(int32_t vizinho, int32_t passo)
{
    int32_t lugar = 0;
    if (vizinho == UVRIA_SEM_CLUBE_16) lugar = -1;
    else
        for (int i = 0; i < B->total_times; i++)
            if (B->times[i].id == vizinho) {
                lugar = i;
                break;
            }
    return B->times[lugar + passo].id;
}
/* elenco com mais de 32: corta no primeiro id impossível e deduz de que time ele era pelo vizinho */
static void uvria_corta_elenco(uvria_Banco_16 *este, int32_t i)
{
    uvria_Elenco_16 *e = &este->elencos[i];
    e->total = UVRIA_VAGAS_16;
    for (int j = 0; j < UVRIA_VAGAS_16; j++)
        if (e->ids[j] < 0 || e->ids[j] > este->maior_id) {
            e->total = j;
            e->time = i > 0 ? uvria_id_ao_lado(e[-1].time, 1) : uvria_id_ao_lado(e[1].time, -1);
            uvria_CDataBase_GetTeamByID(e->time)->total_jogadores = j;
            uvria_CDataBase_FixLink(e);
            return;
        }
}
static int32_t uvria_nota_media(const uvria_Elenco_16 *e)
{
    int32_t soma = 0, quantos = 0;
    for (int i = 0; i < e->total; i++)
        if (uvria_acha_ficha(e->ids[i])) {
            soma += uvria_PU_GetPlayerRating_id(e->ids[i]);
            quantos++;
        }
    return uvria_XMATH_Clamp(quantos ? soma / quantos : 0, 0, 100);
}
/* o país de uma seleção, tirado de um dos jogadores; -1 para clube */
static int32_t uvria_pais_da_selecao(const uvria_Elenco_16 *e)
{
    const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(e->time);
    if (t && t->liga >= 9 && t->liga <= 13)
        for (int i = 0; i < e->total; i++) {
            const uvria_FichaGravada_16 *f = uvria_acha_ficha(e->ids[i]);
            if (f) return f->nacionalidade;
        }
    return -1;
}
/* tira do elenco quem não existe mais e, se ficar curto, põe outro no lugar */
static void uvria_troca_sem_ficha(uvria_Banco_16 *este, uvria_Elenco_16 *e, int32_t vaga, int32_t meu_time)
{
    int32_t id = e->ids[vaga];
    uvria_avisa_sem_ficha(id, e->time);
    uvria_DadosNoTime_16 dados = e->dados[vaga];
    if (e->total > 16) {
        uvria_CDataBase_RemovePlayerFromLink(este, e->time, id);
        uvria_CDataBase_VerifyLink(este, NULL, dados.posicao, e->time, dados.posicao == -1 ? NULL : &dados, -1, -1, NULL, 0, -1);
        return;
    }
    int32_t nota = uvria_nota_media(e), pais = uvria_pais_da_selecao(e), time_novo;
    uvria_DadosNoTime_16 dados_novo;
    uvria_Ficha_16 novo = uvria_CDataBase_FindReplacementPlayer(este, id, dados.posicao, nota, e->time, &dados_novo, &time_novo, meu_time, pais, NULL, 0);
    uvria_CDataBase_RemovePlayerFromLink(este, e->time, id);
    uvria_CDataBase_AddPlayerToLink(este, e->time, &novo, &dados_novo);
    uvria_CDataBase_VerifyLink(este, &novo, novo.posicao, e->time, &dados, -1, -1, NULL, 0, -1);
}
/* número ou posição impossível: volta ao do elenco padrão ou, sem ele, à posição da ficha */
static void uvria_restaura_dados(uvria_Banco_16 *este, uvria_Elenco_16 *e, int32_t vaga, const uvria_Elenco_16 *padrao, int32_t total)
{
    int32_t id = e->ids[vaga];
    uvria_DadosNoTime_16 *d = &e->dados[vaga];
    const uvria_DadosNoTime_16 *certo = NULL;
    if (e->time == UVRIA_SEM_CLUBE_16) {
        for (int i = 0; i < B->sem_clube.total && !certo; i++)
            if (B->sem_clube.ids[i] == id) certo = &B->sem_clube.dados[i];
    } else {
        if (!padrao) {
            padrao = B->elencos;
            total = B->total_elencos;
        }
        const uvria_Elenco_16 *p = &padrao[uvria_lugar_do_elenco(padrao, total, e->time)];
        for (int i = 0; i < p->total && !certo; i++)
            if (p->ids[i] == id) certo = &p->dados[i];
    }
    if (certo) {
        *d = *certo;
        return;
    }
    uvria_FichaGravada_16 gravada = *uvria_acha_ficha(id);
    uvria_Ficha_16 ficha;
    uvria_CDataBase_PlayerROMtoInfoSimple(este, &gravada, &ficha);
    d->posicao = ficha.posicao;
    uvria_CDataBase_FixLink(e);
}

/* _ZN9CDataBase13ValidateLinksEv @001afd58 : confere todos os elencos com as fichas do arquivo de jogadores e grava se trocou alguém. Morto: criar o banco que falta, porque logo depois a original lê o ponteiro nulo de antes e cai; e a média de um elenco vazio ou sem nenhum jogador válido. Defeito da original: se o vizinho é o primeiro time da lista, ou nem está nela, a original lê antes do começo dela */
void uvria_CDataBase_ValidateLinks(uvria_Banco_16 *este)
{
    uvria_Banco_16 *b = uvria_banco_16();
    if (b->tem_atualizacao) return;
    char nome[256], caminho[256];
    snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", 0);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    int32_t total_padrao;
    uvria_Elenco_16 *padrao = uvria_CDataBase_PopulateLinksArray(este, uvria_CXGSFileSystem_fopen(caminho, "rb", 0), &total_padrao, NULL);

    uvria_ElencoLivre_16 *livres = &b->sem_clube;
    for (int i = 0; i < livres->total; i++) {
        int32_t id = livres->ids[i];
        if (uvria_acha_ficha(id)) continue;
        uvria_avisa_sem_ficha(id, livres->time);
        uvria_CDataBase_RemovePlayerFromDynamicLink(este, livres, id);
        i--;
    }

    int32_t meu_time = -1;
    if (B->vaga) {
        uvria_CSeason_Init();
        uvria_CSeason_LoadFileInfoOnly(este->vaga);
        meu_time = uvria_CSeason_GetUserTeamID();
    }
    bool trocou = false;
    for (int i = 0; i < este->total_elencos; i++) {
        if (este->elencos[i].total > UVRIA_VAGAS_16) uvria_corta_elenco(este, i);
        for (int j = 0; j < este->elencos[i].total; j++) {
            uvria_Elenco_16 *e = &este->elencos[i];
            const uvria_DadosNoTime_16 *d = &e->dados[j];
            if (!uvria_acha_ficha(e->ids[j])) {
                uvria_troca_sem_ficha(este, e, j, meu_time);
                trocou = true;
                j--;
            } else if ((uint8_t)d->posicao > 22 || d->numero >= 100) uvria_restaura_dados(este, e, j, padrao, total_padrao);
        }
    }
    if (padrao) uvria_apaga_vetor(padrao);
    if (trocou) uvria_CDataBase_SaveLinks(este, NULL);
}

static void uvria_soma_atributo(uvria_FaixaAtributo_16 *f, int32_t valor)
{
    if (valor < f->minimo) f->minimo = valor;
    if (valor > f->maximo) f->maximo = valor;
    f->media += valor;
}
/* a menor e a maior nota de um setor */
static void uvria_abre_faixa(int32_t *menor, int32_t *maior, int32_t nota)
{
    if (nota > *maior) *maior = nota;
    if (nota < *menor) *menor = nota;
}
/* marca quem joga em clube de verdade ou está sem clube: só eles entram nas contas */
static void uvria_marca_em_uso(uint8_t *em_uso, int32_t total)
{
    const uvria_ElencoLivre_16 *livres = &B->sem_clube;
    for (int i = 0; i < livres->total; i++)
        if (livres->ids[i] >= 0 && livres->ids[i] < total) em_uso[livres->ids[i]] = 1;
    int32_t times = B->total_times;
    for (int i = 0; i < times; i++) {
        const uvria_Elenco_16 *e = &B->elencos[i];
        for (int j = 0; j < e->total; j++) {
            const uvria_Time_16 *t = uvria_CDataBase_GetTeamByID(e->time);
            if (t && t->liga >= 9 && t->liga <= 13) continue;
            if (uvria_CTransfers_IsValidSearchTeam(e->time) && e->ids[j] >= 0 && e->ids[j] < total) em_uso[e->ids[j]] = 1;
        }
    }
}

/* _ZN9CDataBase20CalculatePlayerStatsEv @001b425c : menor, maior e média de cada atributo e das notas por setor. A velocidade fica fixa em 40 a 100, média 70. Guarda: jogo sem jogadores. Morto: sem jogadores a original divide por zero */
void uvria_CDataBase_CalculatePlayerStats(uvria_Banco_16 *este)
{
    enum { FORCA, FOLEGO, VELOCIDADE, ACELERACAO, DOMINIO, PASSE, CRUZAMENTO, CHUTE, CABECEIO, DESARME, BOLA_PARADA, DEFESA, MAOS, PRESENCA };
    for (int i = 0; i < 4; i++) {
        este->menor_nota[i] = este->menor_nota_geral[i] = INT32_MAX;
        este->maior_nota[i] = este->maior_nota_geral[i] = 0;
    }
    uvria_FaixaAtributo_16 *a = este->atributos;
    for (int i = 0; i < UVRIA_ATRIBUTOS_16; i++) a[i] = (uvria_FaixaAtributo_16){INT32_MAX, 0, 0};

    int32_t total = B->maior_id + 1;
    uint8_t *em_uso = uvria_novo_vetor(total < 0 ? UINT32_MAX : (uint32_t)total, 0, 0);
    memset(em_uso, 0, total);
    uvria_marca_em_uso(em_uso, total);

    for (int i = 0; i < este->total_jogadores; i++) {
        uvria_FichaGravada_16 g = B->jogadores->jogadores[i];
        uvria_Ficha_16 ficha;
        uvria_CDataBase_PlayerROMtoInfoSimple(este, &g, &ficha);
        if (!em_uso[ficha.id]) continue;
        if (g.id > este->maior_id) este->maior_id = g.id;
        if (g.posicao == 0) {
            uvria_soma_atributo(&a[DEFESA], g.defesa);
            uvria_soma_atributo(&a[PRESENCA], g.presenca);
            uvria_soma_atributo(&a[MAOS], g.maos);
        } else {
            uvria_soma_atributo(&a[VELOCIDADE], g.velocidade);
            uvria_soma_atributo(&a[ACELERACAO], g.aceleracao);
            uvria_soma_atributo(&a[FORCA], g.forca);
            uvria_soma_atributo(&a[FOLEGO], g.folego);
            uvria_soma_atributo(&a[DESARME], g.desarme);
            uvria_soma_atributo(&a[DOMINIO], g.dominio);
            uvria_soma_atributo(&a[CRUZAMENTO], g.cruzamento);
            uvria_soma_atributo(&a[CHUTE], g.chute);
            uvria_soma_atributo(&a[BOLA_PARADA], g.bola_parada);
            uvria_soma_atributo(&a[PASSE], g.passe);
            uvria_soma_atributo(&a[CABECEIO], g.cabeceio);
        }
        int32_t setor = uvria_PU_GetGeneralPosFromPos(g.posicao), nota = uvria_PU_GetPlayerRating_id(g.id);
        uvria_abre_faixa(&este->menor_nota_geral[setor], &este->maior_nota_geral[setor], nota);
        if (!ficha.desconhecido_66) uvria_abre_faixa(&este->menor_nota[setor], &este->maior_nota[setor], nota);
    }
    if (em_uso) uvria_apaga_vetor(em_uso);
    if (este->total_jogadores)
        for (int i = 0; i < UVRIA_ATRIBUTOS_16; i++) a[i].media /= este->total_jogadores;
    a[VELOCIDADE] = (uvria_FaixaAtributo_16){40, 100, 70};
}

/* o elenco do time, ou o seguinte na ordem quando o time não tem */
static uvria_Elenco_16 *uvria_elenco_ou_seguinte(int32_t time)
{
    return &B->elencos[uvria_lugar_do_elenco(B->elencos, B->total_elencos, time)];
}
static uvria_CXGSFile *uvria_abre_elencos(int32_t vaga, const char *modo)
{
    char nome[256], caminho[256];
    snprintf(nome, sizeof nome, "teamplayerlinks_%i.dat", vaga);
    snprintf(caminho, sizeof caminho, "DOCS:/%s", nome);
    return uvria_CXGSFileSystem_fopen(caminho, modo, 0);
}
/* a carreira (vaga 1) recomeça com os elencos atualizados da vaga 0 */
static void uvria_copia_elencos_para_carreira(void)
{
    uvria_CXGSFile *para = uvria_abre_elencos(1, "wb"), *de = uvria_abre_elencos(0, "rb");
    if (para && de) {
        int32_t bytes = (int32_t)de->vt->atributos(de)->tamanho;
        void *dados = uvria_novo_vetor(bytes < 0 ? UINT32_MAX : (uint32_t)bytes, 0, 0);
        de->vt->Read(de, dados, (uint32_t)bytes);
        para->vt->Write(para, dados, (uint32_t)bytes);
        if (dados) uvria_apaga_vetor(dados);
    }
    if (para) para->vt->destroi_e_apaga(para);
    if (de) de->vt->destroi_e_apaga(de);
}
static bool uvria_ficha_da_carreira(uvria_Ficha_16 *f, int32_t jogador)
{
    return uvria_CDataBase_GetPlayerInfo(f, jogador, -2, true, NULL, -1);
}
static uvria_DadosNoTime_16 uvria_dados_de_chegada(const uvria_Ficha_16 *f, int32_t time)
{
    return (uvria_DadosNoTime_16){uvria_numero_livre(uvria_elenco_ou_seguinte(time), f->setor == 0), f->posicao, 0};
}
/* a atualização trouxe este jogador para o time do usuário, que ficou com o elenco antigo: ele volta para onde estava */
static void uvria_desfaz_chegada(const uvria_Transferencia_16 *lista, int32_t total, int32_t jogador, int32_t meu_time)
{
    for (int i = 0; i < total; i++) {
        const uvria_Transferencia_16 *t = &lista[i];
        uvria_Ficha_16 f;
        if (t->jogador != jogador || !t->saiu || t->time == meu_time || !uvria_CTransfers_IsValidSearchTeam(t->time) || !uvria_ficha_da_carreira(&f, jogador)) continue;
        uvria_DadosNoTime_16 dados = uvria_dados_de_chegada(&f, t->time);
        if (uvria_elenco_ou_seguinte(t->time)->total < UVRIA_VAGAS_16) uvria_CDataBase_AddPlayerToLink(B, t->time, &f, &dados);
        else uvria_CDataBase_AddPlayerToDynamicLink(B, &B->sem_clube, &f, &dados);
    }
}
/* como uvria_dados_no_banco, mas olha as 32 vagas do elenco, mesmo as que já saíram da conta */
static const uvria_DadosNoTime_16 *uvria_dados_na_vaga(int32_t time, int32_t jogador)
{
    if (time == UVRIA_SEM_CLUBE_16) return uvria_dados_no_banco(time, jogador);
    const uvria_Elenco_16 *e = uvria_elenco_ou_seguinte(time);
    for (int i = 0; i < UVRIA_VAGAS_16; i++)
        if (e->ids[i] == jogador) return &e->dados[i];
    return NULL;
}
/* a atualização levou este jogador do time do usuário: sai do time novo, porque aqui ele fica */
static void uvria_desfaz_saida(uvria_Transferencia_16 *lista, int32_t total, int32_t jogador, int32_t meu_time)
{
    for (int i = 0; i < total; i++) {
        const uvria_Transferencia_16 *t = &lista[i];
        uvria_Ficha_16 f;
        if (t->jogador != jogador || t->saiu || t->time == meu_time || !uvria_CTransfers_IsValidSearchTeam(t->time) || !uvria_ficha_da_carreira(&f, jogador)) continue;
        const uvria_DadosNoTime_16 *p = uvria_dados_na_vaga(t->time, jogador);
        if (!p) continue;
        uvria_DadosNoTime_16 dados = *p;
        uvria_CDataBase_RemovePlayerFromLink(B, t->time, jogador);
        int32_t nota = uvria_PU_GetPlayerRating_ficha(&f);
        uvria_CDataBase_VerifyLink(B, &f, f.posicao, t->time, &dados, -1, -1, lista, total, nota);
    }
}
/* refaz uma contratação da carreira que os elencos novos esqueceram */
static void uvria_refaz_contratacao(const uvria_Contratacao_16 *c, const uvria_LigacaoSimples_16 *ligacoes, int32_t total, const uvria_Elenco_16 *meu)
{
    uvria_TimesDoJogador_16 dele;
    const int32_t *times = dele.ids;
    int32_t quantos;
    uvria_CDataBase_GetSimpleLinkTeamIDsFromPlayerID(ligacoes, total, c->jogador, &dele, &quantos);
    if (uvria_tem_time(times, quantos, c->origem) || uvria_tem_time(meu->ids, meu->total, c->jogador) || c->origem == UVRIA_SEM_CLUBE_16) {
        if (c->origem != UVRIA_SEM_CLUBE_16) return;
        for (int i = 0; i < quantos; i++)
            if (times[i] != UVRIA_SEM_CLUBE_16 && uvria_CTransfers_IsValidSearchTeam(times[i])) {
                uvria_CDataBase_RemovePlayerFromDynamicLink(B, &B->sem_clube, c->jogador);
                return;
            }
        return;
    }
    uvria_Ficha_16 f;
    uvria_DadosNoTime_16 dados;
    int32_t deixado = -1;
    for (int i = 0; i < quantos; i++) {
        if (!uvria_CTransfers_IsValidSearchTeam(times[i]) || !uvria_ficha_da_carreira(&f, c->jogador)) continue;
        const uvria_DadosNoTime_16 *p = uvria_dados_no_banco(times[i], c->jogador);
        if (!p) continue;
        deixado = times[i];
        dados = *p;
        uvria_CDataBase_RemovePlayerFromLink(B, deixado, c->jogador);
        int32_t nota = uvria_PU_GetPlayerRating_id(c->jogador);
        uvria_CDataBase_VerifyLink(B, &f, f.posicao, deixado, &dados, -1, -1, NULL, 0, nota);
        break;
    }
    if (!uvria_ficha_da_carreira(&f, c->jogador)) return;
    uvria_DadosNoTime_16 novos = uvria_dados_de_chegada(&f, c->origem);
    if (uvria_elenco_ou_seguinte(c->origem)->total < UVRIA_VAGAS_16) uvria_CDataBase_AddPlayerToLink(B, c->origem, &f, &novos);
    else if (uvria_elenco_ou_seguinte(deixado)->total < UVRIA_VAGAS_16) uvria_CDataBase_AddPlayerToLink(B, deixado, &f, &dados);
    else uvria_CDataBase_AddPlayerToDynamicLink(B, &B->sem_clube, &f, &dados);
}

/* _ZN9CDataBase26UpdateManagerModeLinksFileEP20TAsyncSeasonLoadInfoi @001b2a80 : leva os elencos de uma atualização para a carreira, sem mexer no time do usuário. Defeito da original: quem não tinha time e não coube em lugar nenhum entra com número e posição sem valor. Guarda: arquivo que não abre. Morto: time sem elenco, em que a original cai, e não sobrar número com 32 jogadores */
bool uvria_CDataBase_UpdateManagerModeLinksFile(int32_t *etapa, int32_t time)
{
    if (!uvria_le_pendente()) return false;
    uvria_CXGSFile *f = uvria_CXGSFileSystem_fopen("DOCS:/updating_temp.dat", "wb", 0);
    if (f) {
        f->vt->Write(f, &B->elencos_novos, 1);
        f->vt->destroi_e_apaga(f);
    }
    f = uvria_CXGSFileSystem_fopen("DOCS:/teamplayerlinks_temp.dat", "rb", 0);
    if (f && f->vt->aberto(f)) B->elencos = uvria_CDataBase_PopulateLinksArray(B, f, &B->total_elencos, &B->sem_clube);
    else uvria_CDataBase_SaveLinks(B, "DOCS:/teamplayerlinks_temp.dat");
    *etapa = 0xa11;

    uvria_Elenco_16 meu = *uvria_acha_elenco(time);
    uvria_ElencoLivre_16 livres = {B->sem_clube.time, B->sem_clube.total, NULL, NULL};
    if (livres.total) {
        uint32_t bytes = (uint32_t)livres.total > UINT32_MAX / 4 ? UINT32_MAX : (uint32_t)livres.total * 4;
        livres.ids = uvria_novo_vetor(bytes, 0, 0);
        livres.dados = uvria_novo_vetor(bytes, 0, 0);
        memcpy(livres.ids, B->sem_clube.ids, livres.total * sizeof *livres.ids);
        memcpy(livres.dados, B->sem_clube.dados, livres.total * sizeof *livres.dados);
    }

    int32_t total_padrao, total_novas, total_velhas, total;
    uvria_Elenco_16 *padrao = uvria_CDataBase_PopulateLinksArray(B, uvria_abre_elencos(0, "rb"), &total_padrao, NULL);
    uvria_LigacaoSimples_16 *novas = uvria_CDataBase_GenerateSimpleLinksFromLinks(B, padrao, total_padrao, &total_novas);
    uvria_LigacaoSimples_16 *velhas = uvria_CDataBase_GenerateSimpleLinksFromLinks(B, B->elencos, B->total_elencos, &total_velhas);
    if (padrao) uvria_apaga_vetor(padrao);
    uvria_Transferencia_16 *mudancas = uvria_CDataBase_CalculateTransfers(B, velhas, total_velhas, novas, total_novas, &total);
    if (mudancas) {
        uvria_copia_elencos_para_carreira();
        f = uvria_abre_elencos(0, "rb");
        uvria_solta_elencos(B);
        B->elencos = uvria_CDataBase_PopulateLinksArray(B, f, &B->total_elencos, NULL);
        *uvria_acha_elenco(time) = meu;
        uvria_CDataBase_SetFreeMarketLink(B, &livres);
        if (livres.ids) uvria_apaga_vetor(livres.ids);
        if (livres.dados) uvria_apaga_vetor(livres.dados);

        for (int i = 0; i < total; i++) {
            if (mudancas[i].time != time) continue;
            if (mudancas[i].saiu) uvria_desfaz_saida(mudancas, total, mudancas[i].jogador, time);
            else uvria_desfaz_chegada(mudancas, total, mudancas[i].jogador, time);
        }
        if (novas) uvria_apaga_vetor(novas);
        novas = uvria_CDataBase_GenerateSimpleLinksFromLinks(B, B->elencos, total_padrao, &total_novas);
        uvria_ordena_ligacoes(novas, total_novas);

        void *historico = uvria_CSeason_GetTransferHistory();
        int32_t contratacoes = historico ? uvria_CTransferHistory_GetTransferCount(historico) : 0;
        if (contratacoes) {
            const uvria_Contratacao_16 *c = uvria_CTransferHistory_GetTransferInfo(historico);
            for (int i = 0; i < contratacoes; i++)
                if (c[i].vale && c[i].destino == time) uvria_refaz_contratacao(&c[i], novas, total_novas, &meu);
        }
        if (velhas) uvria_apaga_vetor(velhas);
        if (novas) uvria_apaga_vetor(novas);
        uvria_CDataBase_SaveLinks(B, NULL);
        uvria_apaga_vetor(mudancas);
    }
    uvria_CDataBase_ValidateLinks(B);
    uvria_CSeason_ValidateTransferHistory();
    uvria_CSeason_ValidateTeamManagement(true, true);
    uvria_CSeason_ValidateTournaments(true);
    B->elencos_novos = false;
    uvria_CXGSFileSystem *docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    docs->vt->Delete(docs, "DOCS:/updating_temp.dat");
    docs = uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    docs->vt->Delete(docs, "DOCS:/teamplayerlinks_temp.dat");
    return true;
}
