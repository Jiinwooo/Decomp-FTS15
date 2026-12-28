/* Gestão do time: escalação, tática e o estado de cada jogador na carreira. */
#include "uvria_CTeamManagement.h"
#include "uvria_CDataBase.h"
#include "uvria_CMatchSetup.h"

typedef struct {
    uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)];
    bool em_rede;
    uint8_t desconhecido_8abf[0xa6d + UVRIA_PONTEIROS(15)];
} uvria_TGame_tecnico;

UVRIA_JOGO(tGame) extern uvria_TGame_tecnico uvria_tGame;
UVRIA_JOGO(_ZN11CTeamLineupC1Ev) extern uvria_CTeamLineup *uvria_CTeamLineup_cria(uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineupD2Ev) extern uvria_CTeamLineup *uvria_CTeamLineup_destroi(uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN12CTeamTacticsC2Ev) extern uvria_CTeamTactics *uvria_CTeamTactics_cria(uvria_CTeamTactics *este);
UVRIA_JOGO(_ZN12CTeamTacticsD2Ev) extern uvria_CTeamTactics *uvria_CTeamTactics_destroi(uvria_CTeamTactics *este);
UVRIA_JOGO(_ZN10CTeamRolesC1Ev) extern uvria_CTeamRoles *uvria_CTeamRoles_cria(uvria_CTeamRoles *este);
UVRIA_JOGO(_ZN10CTeamRolesD1Ev) extern uvria_CTeamRoles *uvria_CTeamRoles_destroi(uvria_CTeamRoles *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(const uvria_CTeamLineup *este, int32_t lugar);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup13GetBestPlayerER11TPlayerInfoiib) extern void uvria_CTeamLineup_GetBestPlayer(uvria_CTeamLineup *este, uvria_TPlayerInfo *sai, int32_t a, int32_t b, bool c);
UVRIA_JOGO(_ZN11CTeamLineup13GetBestPlayerER11TPlayerInfo10EPlayerPos) extern bool uvria_CTeamLineup_GetBestPlayer_setor(uvria_CTeamLineup *este, uvria_TPlayerInfo *sai, int32_t setor);
UVRIA_JOGO(_ZN5CTeam18SetPendingSubFlagsEv) extern void uvria_CTeam_SetPendingSubFlags(uvria_CTeam *este);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a, const char *nome);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
void uvria_CTeamManagement_Verify(uvria_CTeamManagement *este);
void uvria_CTeamManagement_ReduceInjuries(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_ZN7CSeason20GetNumWeeksRemainingEv) extern int32_t uvria_CSeason_GetNumWeeksRemaining(void);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai, int32_t jogador, int32_t time, bool completo, uvria_TPlayerROM *rom, int32_t indice);
UVRIA_JOGO(_Z13QSortPositionPKvS0_) extern int uvria_QSortPosition(const uvria_TPlayerInfo *a, const uvria_TPlayerInfo *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(void *lista, uint32_t quantos, uint32_t bytes, int (*compara)(const uvria_TPlayerInfo *, const uvria_TPlayerInfo *));
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);

/* _ZN15CTeamManagementC1Ev @00312780 */
uvria_CTeamManagement *uvria_CTeamManagement_cria(uvria_CTeamManagement *este)
{
    uvria_CTeamLineup_cria(&este->escalacao);
    uvria_CTeamTactics_cria(&este->tatica);
    uvria_CTeamRoles_cria(&este->funcoes);
    este->dono = NULL;
    return este;
}

/* _ZN15CTeamManagementD1Ev @003127b8 */
uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este)
{
    uvria_CTeamRoles_destroi(&este->funcoes);
    uvria_CTeamTactics_destroi(&este->tatica);
    uvria_CTeamLineup_destroi(&este->escalacao);
    return este;
}

/* _ZN15CTeamManagement8CopyDataEPKS_ @003127e8 : copia tudo, menos o dono */
void uvria_CTeamManagement_CopyData(uvria_CTeamManagement *este, const uvria_CTeamManagement *outro)
{
    este->escalacao = outro->escalacao;
    este->tatica = outro->tatica;
    este->funcoes = outro->funcoes;
    este->tipo = outro->tipo;
    este->desconhecido_85c = outro->desconhecido_85c;
    este->time = outro->time;
    este->jogador_fixo = outro->jogador_fixo;
    memcpy(este->jogadores, outro->jogadores, sizeof este->jogadores);
}

/* _ZN15CTeamManagement10NextSeasonEv @00312868 : nas férias, a lesão perde 12 semanas */
void uvria_CTeamManagement_NextSeason(uvria_CTeamManagement *este)
{
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    for (int i = 0; i < 32; i++) {
        uvria_TSeasonPlayerState *j = &este->jogadores[i];
        if (j->id == -1) continue;
        j->energia = 37500;
        j->lesao = j->lesao >= 12 ? j->lesao - 12 : 0;
        memset(j->amarelos, 0, sizeof j->amarelos);
    }
}

/* _ZN15CTeamManagement13SetOwnerCTeamEP5CTeam @00312aec */
void uvria_CTeamManagement_SetOwnerCTeam(uvria_CTeamManagement *este, uvria_CTeam *time)
{
    este->dono = time;
}

/* _ZN15CTeamManagement9GetTeamIDEv @00312afc */
int uvria_CTeamManagement_GetTeamID(const uvria_CTeamManagement *este)
{
    return este->time;
}

/* _ZN15CTeamManagement7GetTypeEv @00312b04 */
int uvria_CTeamManagement_GetType(const uvria_CTeamManagement *este)
{
    return este->tipo;
}

static uvria_TSeasonPlayerState *uvria_acha(uvria_CTeamManagement *t, int32_t id)
{
    if (t->tipo == UVRIA_TECNICO_CARREIRA)
        for (int i = 0; i < 32; i++)
            if (t->jogadores[i].id == id) return &t->jogadores[i];
    return NULL;
}

/* _ZN15CTeamManagement24GetSeasonPlayerStateByIDEi @00312bf4 */
uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id)
{
    return uvria_acha(este, id);
}

/* _ZN15CTeamManagement11GetPlayerIDEi @00312c2c */
int uvria_CTeamManagement_GetPlayerID(const uvria_CTeamManagement *este, int32_t lugar)
{
    return uvria_CTeamLineup_GetID(&este->escalacao, lugar);
}

/* _ZN15CTeamManagement9GetLineupEv @00312c34 */
uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este)
{
    return &este->escalacao;
}

/* _ZN15CTeamManagement10GetTacticsEv @00312c3c */
uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este)
{
    return &este->tatica;
}

/* _ZN15CTeamManagement8GetRolesEv @00312c48 */
uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este)
{
    return &este->funcoes;
}

/* _ZN15CTeamManagement4SaveEv @0031316c */
void uvria_CTeamManagement_Save(uvria_CTeamManagement *este)
{
    uvria_CTeamManagement_Verify(este);
    if (uvria_tGame.em_rede) uvria_CTeam_SetPendingSubFlags(este->dono);
    else if (este->tipo == UVRIA_TECNICO_CARREIRA) uvria_CSeason_Save(false, NULL);
}

/* _ZN15CTeamManagement15SetLineupAdjustE13ELineupAdjust @003131c8 */
void uvria_CTeamManagement_SetLineupAdjust(uvria_CTeamManagement *este, int32_t ajuste)
{
    este->escalacao.ajuste = ajuste;
}

/* _ZN15CTeamManagement16CopyPlayerStatesEPS_ @00313538 */
void uvria_CTeamManagement_CopyPlayerStates(uvria_CTeamManagement *este, uvria_CTeamManagement *outro)
{
    if (este->tipo == UVRIA_TECNICO_CARREIRA) memcpy(este->jogadores, outro->jogadores, sizeof este->jogadores);
}

/* _ZN15CTeamManagement21IncContractRejectionsEi @003135c0 : defeito da original: quebra se o jogador não estiver no time */
void uvria_CTeamManagement_IncContractRejections(uvria_CTeamManagement *este, int32_t id)
{
    uvria_TSeasonPlayerState *j = uvria_acha(este, id);
    j->contrato.recusas++;
    j->moral = j->moral >= 10 ? j->moral - 10 : 0;
}

/* _ZN15CTeamManagement23ClearContractRejectionsEi @0031361c : defeito da original: procura sem parar se o jogador não estiver no time */
void uvria_CTeamManagement_ClearContractRejections(uvria_CTeamManagement *este, int32_t id)
{
    int i = 0;
    while (este->jogadores[i].id != id) i++;
    este->jogadores[i].contrato.recusas = 0;
}

/* _ZN15CTeamManagement16ResetSuspensionsEv @00313668 : zera também os amarelos */
void uvria_CTeamManagement_ResetSuspensions(uvria_CTeamManagement *este)
{
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    int32_t total = uvria_CDataBase_GetTeamByID(este->time)->total_jogadores;
    for (int i = 0; i < 32 && i < total; i++) {
        memset(este->jogadores[i].suspenso, 0, sizeof este->jogadores[i].suspenso);
        memset(este->jogadores[i].amarelos, 0, sizeof este->jogadores[i].amarelos);
    }
}

/* _ZN15CTeamManagement22ResetInjuriesAndEnergyEv @003136bc */
void uvria_CTeamManagement_ResetInjuriesAndEnergy(uvria_CTeamManagement *este)
{
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    int32_t total = uvria_CDataBase_GetTeamByID(este->time)->total_jogadores;
    for (int i = 0; i < 32 && i < total; i++) {
        este->jogadores[i].lesao = 0;
        este->jogadores[i].energia = 37500;
    }
}

/* _ZN15CTeamManagement16GetFixedPlayerIDEv @003138dc */
int uvria_CTeamManagement_GetFixedPlayerID(const uvria_CTeamManagement *este)
{
    return este->jogador_fixo;
}

/* _ZN15CTeamManagement13GetBestPlayerER11TPlayerInfoii @00313a80 */
void uvria_CTeamManagement_GetBestPlayer(uvria_CTeamManagement *este, uvria_TPlayerInfo *sai, int32_t a, int32_t b)
{
    uvria_CTeamLineup_GetBestPlayer(&este->escalacao, sai, a, b, false);
}

/* _ZN15CTeamManagement13GetBestPlayerER11TPlayerInfo10EPlayerPos @00313aa0 */
bool uvria_CTeamManagement_GetBestPlayer_setor(uvria_CTeamManagement *este, uvria_TPlayerInfo *sai, int32_t setor)
{
    return uvria_CTeamLineup_GetBestPlayer_setor(&este->escalacao, sai, setor);
}

typedef struct {                        /* vai junto do e-mail de fim de contrato */
    uvria_TPlayerInfo jogadores[32];
    uvria_ContratoDoJogador contratos[32];
    uvria_letra texto[256];
} uvria_EmailDeContratos;
UVRIA_LAYOUT32(uvria_EmailDeContratos, contratos, 0xe80);
UVRIA_TAMANHO32(uvria_EmailDeContratos, 0x1300);

static int32_t ultima_temporada(uvria_CTeamManagement *este, uvria_EmailDeContratos *email)
{
    int32_t n = 0;
    for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        const uvria_TSeasonPlayerState *j = &este->jogadores[i]; uvria_TPlayerInfo ficha;
        if (j->id != -1 && j->contrato.temporadas == 1 && uvria_CDataBase_GetPlayerInfo(&ficha, j->id, -2, true, NULL, -1)) email->jogadores[n++] = ficha;
    }
    return n;
}
static const uvria_TSeasonPlayerState *estado_de(const uvria_CTeamManagement *este, int32_t id)
{
    if (este->tipo == UVRIA_TECNICO_CARREIRA) for (int32_t i = 0; i < 32; i++) if (este->jogadores[i].id == id) return &este->jogadores[i];
    return NULL;
}

/* _ZN15CTeamManagement15ContractWarningEv @0031331c : avisa por e-mail, com 26, 13 e 4 semanas para o fim, quem está na última temporada do contrato (0x31348c: a volta sem achar o jogador leria um ponteiro nulo) */
void uvria_CTeamManagement_ContractWarning(uvria_CTeamManagement *este)
{
    if (uvria_CSeason_GetIsInternational() || uvria_CSeason_GetSimmingSeason()) return;
    int32_t semanas = uvria_CSeason_GetNumWeeksRemaining();
    if (semanas != 4 && semanas != 13 && semanas != 26) return;
    uvria_EmailDeContratos email;
    memset(&email, 0, 0x1100);          /* as fichas e os contratos; o texto vem depois */
    int32_t n = ultima_temporada(este, &email);
    uvria_qsort(email.jogadores, (uint32_t)n, sizeof email.jogadores[0], uvria_QSortPosition);
    for (int32_t i = 0; i < n; i++) email.contratos[i] = estado_de(este, email.jogadores[i].id)->contrato;
    if (!n) return;
    uvria_xsnprintf(email.texto, 256, u"%s", uvria_FTSstring(0x810));
    uvria_CSeason_NewEmail(17, 16, 1, (uvria_letra *)uvria_FTSstring(0x8cb), &email);
}

/* _ZN15CTeamManagement11ProcessWeekEv @00313aa8 */
void uvria_CTeamManagement_ProcessWeek(uvria_CTeamManagement *este)
{
    uvria_CTeamManagement_ReduceInjuries(este);
    uvria_CTeamManagement_ContractWarning(este);
}

/* _ZN15CTeamManagement16CanSuspendPlayerEv @003144e0 : precisa sobrar mais de 11 sem gancho no torneio de agora */
bool uvria_CTeamManagement_CanSuspendPlayer(uvria_CTeamManagement *este)
{
    int32_t torneio = uvria_CSeason_GetActiveTournamentIndex(), livres = 0;
    for (int32_t i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i), j = 0;
        while (este->jogadores[j].id != id) j++;
        if (!este->jogadores[j].suspenso[torneio]) livres++;
    }
    return livres > 11;
}

/* ---- o time inteiro ---- */
typedef struct {                        /* TCustomTeamInfo */
    int32_t desconhecido_0, formacao, jogadores[11];
} uvria_TimeMontado;
typedef struct uvria_SuspensaoTime_3 uvria_SuspensaoTime_3;
typedef struct uvria_CSeason uvria_CSeason;
enum { UVRIA_ENERGIA_CHEIA = 37500, UVRIA_MORAL_INICIAL = 75, UVRIA_PASSE_PROPRIO = -2, UVRIA_TECNICO_MONTADO = 2, UVRIA_ONZE = 11, UVRIA_PAPEIS = 5 };
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int32_t id);
UVRIA_JOGO(_ZN5CTeam14GetPlayerIndexEi) extern int uvria_CTeam_GetPlayerIndex(const uvria_CTeam *este, int32_t jogador);
UVRIA_JOGO(_ZN5CTeam14GetNumSubsLeftEiib) extern int uvria_CTeam_GetNumSubsLeft(const uvria_CTeam *este, int32_t a, int32_t b, bool todas);
UVRIA_JOGO(_ZN5CTeam11SwapPlayersEii) extern void uvria_CTeam_SwapPlayers(uvria_CTeam *este, int32_t a, int32_t b);
UVRIA_JOGO(_ZN11CTeamLineup11SetDefaultsEP5CTeam) extern void uvria_CTeamLineup_SetDefaults(uvria_CTeamLineup *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN11CTeamLineup17SetCustomDefaultsEPi) extern void uvria_CTeamLineup_SetCustomDefaults(uvria_CTeamLineup *este, const int32_t *jogadores);
UVRIA_JOGO(_ZN11CTeamLineup8SwapByIDEiiP15CTeamManagement) extern void uvria_CTeamLineup_SwapByID(uvria_CTeamLineup *este, int32_t a, int32_t b, uvria_CTeamManagement *tecnico);
UVRIA_JOGO(_ZN11CTeamLineup9AddPlayerEi) extern void uvria_CTeamLineup_AddPlayer(uvria_CTeamLineup *este, int32_t jogador);
UVRIA_JOGO(_ZN11CTeamLineup12RemovePlayerEi) extern void uvria_CTeamLineup_RemovePlayer(uvria_CTeamLineup *este, int32_t jogador);
UVRIA_JOGO(_ZN12CTeamTactics11SetDefaultsEP5CTeam) extern void uvria_CTeamTactics_SetDefaults(uvria_CTeamTactics *este, const uvria_CTeam *time);
UVRIA_JOGO(_ZN12CTeamTactics17SetCustomDefaultsEi) extern void uvria_CTeamTactics_SetCustomDefaults(uvria_CTeamTactics *este, int32_t formacao);
UVRIA_JOGO(_ZN10CTeamRoles11SetDefaultsEP15TTeamPlayerLink) extern void uvria_CTeamRoles_SetDefaults(uvria_CTeamRoles *este, const uvria_TTeamPlayerLink *time);
UVRIA_JOGO(_ZN10CTeamRoles13SetPlayerRoleE12ETeamManRolei) extern void uvria_CTeamRoles_SetPlayerRole(uvria_CTeamRoles *este, int32_t papel, int32_t jogador);
UVRIA_JOGO(_ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole) extern int32_t uvria_CTeamRoles_GetPlayerRole(const uvria_CTeamRoles *este, int32_t papel);
UVRIA_JOGO(_ZN10CTeamRoles4SwapEii) extern void uvria_CTeamRoles_Swap(uvria_CTeamRoles *este, int32_t a, int32_t b);
UVRIA_JOGO(_ZN10CTeamRoles12RemovePlayerEiP11CTeamLineup) extern void uvria_CTeamRoles_RemovePlayer(uvria_CTeamRoles *este, int32_t jogador, const uvria_CTeamLineup *escala);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time, uvria_TPlayerInfo *jogadores, uvria_TPlayerInfo *fixo, int32_t id, uvria_CTeamManagement *tecnico, int32_t lado, bool a, int32_t b);
UVRIA_JOGO(_ZN9CDataBase13UpdatePendingEv) extern bool uvria_CDataBase_UpdatePending(void);
UVRIA_JOGO(_ZN12CCompFinance20GetDefaultPlayerWageEii) extern int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador, int32_t time);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador, int32_t a, bool b);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(_ZN7CSeason17GetSuspensionInfoEv) extern uvria_SuspensaoTime_3 *uvria_CSeason_GetSuspensionInfo(void);
UVRIA_JOGO(_ZN21CSeasonSuspensionInfo13GetTournIndexEv) extern int uvria_CSeasonSuspensionInfo_GetTournIndex(const uvria_SuspensaoTime_3 *este);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t torneio, bool curto);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z18MCU_GetEmailSender16ETournamentIndex) extern int32_t uvria_MCU_GetEmailSender(int32_t torneio);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
void uvria_CTeamManagement_RemovePlayer(uvria_CTeamManagement *este, int32_t jogador);
void uvria_CTeamManagement_AddPlayer(uvria_CTeamManagement *este, int32_t jogador, bool emprestado, int32_t clube, int32_t salario);
int32_t uvria_CTeamManagement_CanSwapPlayersByID(uvria_CTeamManagement *este, int32_t a, int32_t b, int32_t lugar_a, int32_t lugar_b);

/* a ficha de carreira de quem tem esse número (-1 acha a primeira vaga); nula se não houver */
static uvria_TSeasonPlayerState *uvria_estado(uvria_CTeamManagement *este, int32_t id)
{
    for (int i = 0; i < 32; i++)
        if (este->jogadores[i].id == id) return &este->jogadores[i];
    return NULL;
}
static void uvria_descansado(uvria_TSeasonPlayerState *j, int32_t id)
{
    j->id = id;
    j->energia = UVRIA_ENERGIA_CHEIA;
    j->lesao = 0;
    j->moral = UVRIA_MORAL_INICIAL;
    memset(j->suspenso, 0, sizeof j->suspenso);
    memset(j->amarelos, 0, sizeof j->amarelos);
}
static bool uvria_e_titular(const uvria_CTeamManagement *este, int32_t id)
{
    for (int i = 0; i < UVRIA_ONZE; i++)
        if (uvria_CTeamLineup_GetID(&este->escalacao, i) == id) return true;
    return false;
}
/* capitão e batedores precisam estar em campo; quem não está dá lugar ao titular "reserva" */
static void uvria_acerta_papeis(uvria_CTeamManagement *este, int32_t reserva)
{
    for (int p = 0; p < UVRIA_PAPEIS; p++)
        if (!uvria_e_titular(este, uvria_CTeamRoles_GetPlayerRole(&este->funcoes, p))) uvria_CTeamRoles_SetPlayerRole(&este->funcoes, p, uvria_CTeamLineup_GetID(&este->escalacao, reserva));
}

/* _ZN15CTeamManagementC1ERKS_ @003126b8 */
uvria_CTeamManagement *uvria_CTeamManagement_cria_copia(uvria_CTeamManagement *este, const uvria_CTeamManagement *outro)
{
    uvria_CTeamLineup_cria(&este->escalacao);
    uvria_CTeamTactics_cria(&este->tatica);
    uvria_CTeamRoles_cria(&este->funcoes);
    este->escalacao = outro->escalacao;
    este->tatica = outro->tatica;
    este->funcoes = outro->funcoes;
    este->tipo = outro->tipo;
    este->desconhecido_85c = outro->desconhecido_85c;
    este->time = outro->time;
    este->jogador_fixo = outro->jogador_fixo;
    memcpy(este->jogadores, outro->jogadores, sizeof este->jogadores);
    este->dono = NULL;
    return este;
}

/* contrato de quem começa a carreira no time: de 1 a 5 temporadas */
static void uvria_contrato_inicial(uvria_TSeasonPlayerState *j, int32_t time)
{
    int32_t sorte = uvria_XSYS_Random(10), qual = uvria_XSYS_Random(2);
    j->contrato.temporadas = sorte >= 7 ? qual + 2 : qual ? 1 : 5;
    j->contrato.recusas = 0;
    j->contrato.salario = uvria_CCompFinance_GetDefaultPlayerWage(j->id, time);
    j->contrato.a_venda = 0;
    j->contrato.emprestado = false;
    j->contrato.clube = UVRIA_PASSE_PROPRIO;
}

/* _ZN15CTeamManagement11SetDefaultsEi12ETeamManTypeP7CSeasonP15TCustomTeamInfoP11TPlayerInfo @003128cc : monta a gestão a partir do banco de dados, ou de um time montado */
void uvria_CTeamManagement_SetDefaults(uvria_CTeamManagement *este, int32_t id, int32_t tipo, uvria_CSeason *temporada, const uvria_TimeMontado *montado, uvria_TPlayerInfo *fichas)
{
    uvria_TPlayerInfo proprias[32];
    (void)temporada;
    if (tipo == UVRIA_TECNICO_MONTADO) {
        este->time = id;
        uvria_CTeamLineup_SetCustomDefaults(&este->escalacao, montado->jogadores);
        uvria_CTeamTactics_SetCustomDefaults(&este->tatica, montado->formacao);
        este->tipo = UVRIA_TECNICO_MONTADO;
        return;
    }
    uvria_CTeam *time = uvria_CDataBase_GetTeamByID(id);
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(id, NULL, 0);
    este->time = id;
    este->jogador_fixo = 0xffff;
    uvria_CDataBase_ExpandTeam(time, fichas ? fichas : proprias, NULL, id, NULL, -1, false, 0);
    uvria_CTeamLineup_SetDefaults(&este->escalacao, time);
    uvria_CTeamTactics_SetDefaults(&este->tatica, time);
    uvria_CTeamRoles_SetDefaults(&este->funcoes, elenco);
    este->tipo = tipo;
    if (tipo != UVRIA_TECNICO_CARREIRA) {
        memset(este->jogadores, 0xff, sizeof este->jogadores);
        return;
    }
    for (int i = 0; i < 32; i++) {
        uvria_TSeasonPlayerState *j = &este->jogadores[i];
        if (i < time->total_jogadores) {
            uvria_descansado(j, time->jogadores[i].id);
            uvria_contrato_inicial(j, este->time);
        } else {
            memset(j, 0, sizeof *j);
            j->id = -1;
        }
    }
}

/* _ZN15CTeamManagement12GetTeamValueERib @00312b0c : soma o valor do elenco e diz quem é o mais caro; emprestado só conta com "todos" */
int32_t uvria_CTeamManagement_GetTeamValue(uvria_CTeamManagement *este, int32_t *mais_caro, bool todos)
{
    int32_t soma = 0, maior = 0;
    for (int i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        const uvria_TSeasonPlayerState *estado = todos ? NULL : uvria_estado(este, id);
        uvria_TPlayerInfo ficha;
        if (estado && estado->contrato.emprestado) continue;
        if (!uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1)) continue;
        int32_t valor = uvria_CCompFinance_GetPlayerValue(&ficha, -1, false);
        soma += valor;
        if (valor > maior) {
            *mais_caro = ficha.id;
            maior = valor;
        }
    }
    return soma;
}

/* 0 pode; 5 goleiro, 6 banco, 7 fora da lista: onde o jogador fixo da partida não pode ir parar */
static int32_t uvria_lugar_proibido(int32_t destino)
{
    if (destino == 0) return 5;
    if (destino >= 11 && destino <= 17) return 6;
    return destino >= 18 ? 7 : 0;
}
/* um dos dois entra no lugar de quem não pode sair, ou não pode entrar */
static int32_t uvria_impedido(const uvria_TPlayerInfo *ja, const uvria_TPlayerInfo *jb, int32_t a, int32_t b)
{
    bool suspenso_a = ja->desconhecido_6c[2] & 2, suspenso_b = jb->desconhecido_6c[2] & 2;
    if (b < 18 && a > 11 && ja->desconhecido_6c[3]) return 4;
    if (a < 18 && b > 11 && jb->desconhecido_6c[3]) return 4;
    if (suspenso_a && ((b < 18 && a > 11) || (b > 10 && a < 11) || b == 0)) return 1;
    if (suspenso_b && ((a < 18 && b > 11) || (a > 10 && b < 11) || a == 0)) return 1;
    return 0;
}

/* _ZN15CTeamManagement18CanSwapPlayersByIDEiiii @00312c54 : 0 se a troca vale, ou o motivo de não valer; lugar negativo = procurar */
int32_t uvria_CTeamManagement_CanSwapPlayersByID(uvria_CTeamManagement *este, int32_t a, int32_t b, int32_t lugar_a, int32_t lugar_b)
{
    const uvria_TPlayerInfo *ja = uvria_CTeam_GetPlayerInfoByID(este->dono, a), *jb = uvria_CTeam_GetPlayerInfoByID(este->dono, b);
    if (lugar_a < 0) lugar_a = uvria_CTeam_GetPlayerIndex(este->dono, a);
    if (lugar_b < 0) lugar_b = uvria_CTeam_GetPlayerIndex(este->dono, b);
    uint8_t sub_a = ja->substituicao, sub_b = jb->substituicao;
    if ((sub_a & UVRIA_SUB_PENDENTE) && (sub_b == 0 || (sub_b & UVRIA_SUB_PENDENTE))) return 0;
    if ((sub_b & UVRIA_SUB_PENDENTE) && (sub_a == 0 || (sub_a & UVRIA_SUB_PENDENTE))) return 0;
    if (uvria_CTeam_GetNumSubsLeft(este->dono, -1, -1, true) < 1 && (lugar_a > 10 || lugar_b > 10)) return 3;
    if ((sub_a & (UVRIA_SUB_JOGOU | UVRIA_SUB_PENDENTE)) == UVRIA_SUB_JOGOU || (sub_b & (UVRIA_SUB_JOGOU | UVRIA_SUB_PENDENTE)) == UVRIA_SUB_JOGOU) return 2;
    int32_t motivo = uvria_XNET_bAreLinked ? 0 : uvria_impedido(ja, jb, lugar_a, lugar_b);
    if (motivo) return motivo;
    int32_t fixo = uvria_CMatchSetup_ms_tInfo.controles[0].controle;
    if (fixo == a) return uvria_lugar_proibido(lugar_b);
    if (fixo != b) return 0;
    if (lugar_a >= 11 && lugar_b <= 17) return 6;     /* a original olha aqui o lugar errado */
    return lugar_a == 0 ? 5 : lugar_a >= 18 ? 7 : 0;
}

/* _ZN15CTeamManagement15SwapPlayersByIDEiibii @00312eec : devolve 0 se trocou, ou o motivo de não poder */
int32_t uvria_CTeamManagement_SwapPlayersByID(uvria_CTeamManagement *este, int32_t a, int32_t b, bool forca, int32_t lugar_a, int32_t lugar_b)
{
    if (!forca) {
        int32_t motivo = uvria_CTeamManagement_CanSwapPlayersByID(este, a, b, lugar_a, lugar_b);
        if (motivo) return motivo;
    }
    uvria_CTeamLineup_SwapByID(&este->escalacao, a, b, este);
    int32_t ia = uvria_CTeam_GetPlayerIndex(este->dono, a), ib = uvria_CTeam_GetPlayerIndex(este->dono, b);
    if (ia >= UVRIA_ONZE || ib >= UVRIA_ONZE) uvria_CTeamRoles_Swap(&este->funcoes, a, b);
    if (!uvria_tGame.em_rede) uvria_CTeam_SwapPlayers(este->dono, ia, ib);
    return 0;
}

/* _ZN15CTeamManagement6VerifyEv @00312fcc : acerta capitão e batedores e passa para o time */
void uvria_CTeamManagement_Verify(uvria_CTeamManagement *este)
{
    uvria_acerta_papeis(este, 5);
    if (!este->dono) return;
    for (int p = 0; p < UVRIA_PAPEIS; p++) este->dono->papeis[p] = uvria_CTeamRoles_GetPlayerRole(&este->funcoes, p);
}

/* _ZN15CTeamManagement14ReduceInjuriesEv @003131e8 : uma semana a menos de lesão; avisa por e-mail quem ficou bom */
void uvria_CTeamManagement_ReduceInjuries(uvria_CTeamManagement *este)
{
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    for (int i = 0; i < 32; i++) {
        uvria_TSeasonPlayerState *j = &este->jogadores[i];
        uvria_TPlayerInfo ficha;
        uvria_letra texto[128], assunto[128];
        struct { uvria_TPlayerInfo ficha; uvria_letra texto[256]; } aviso;     /* o anexo do e-mail de jogador: a ficha e a frase */
        if (j->id == -1 || !j->lesao) continue;
        j->lesao--;
        if (uvria_CSeason_GetSimmingSeason() || j->lesao) continue;
        if (!uvria_CDataBase_GetPlayerInfo(&ficha, j->id, -2, true, NULL, -1)) continue;
        uvria_xsnprintf(texto, 128, uvria_FTSstring(0x797), ficha.nomes[1]);
        uvria_xsnprintf(assunto, 128, uvria_FTSstring(0x988), ficha.nomes[1]);
        uvria_xsnprintf(aviso.texto, 256, texto);
        aviso.ficha = ficha;
        uvria_CSeason_NewEmail(2, 17, 1, assunto, &aviso);
    }
}

/* _ZN15CTeamManagement17ReduceSuspensionsEv @00313708 : um jogo a menos de gancho no torneio de agora; avisa por e-mail quem volta */
void uvria_CTeamManagement_ReduceSuspensions(uvria_CTeamManagement *este)
{
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    const uvria_SuspensaoTime_3 *info = uvria_CSeason_GetSuspensionInfo();
    for (int i = 0; i < 32; i++) {
        uvria_TSeasonPlayerState *j = &este->jogadores[i];
        uvria_TPlayerInfo ficha;
        uvria_letra nome[128], assunto[128], texto[128];
        if (!j->suspenso[uvria_CSeasonSuspensionInfo_GetTournIndex(info)]) continue;
        j->suspenso[uvria_CSeasonSuspensionInfo_GetTournIndex(info)]--;
        if (j->suspenso[uvria_CSeasonSuspensionInfo_GetTournIndex(info)]) continue;
        if (!uvria_CDataBase_GetPlayerInfo(&ficha, j->id, -2, true, NULL, -1)) continue;
        const uvria_letra *formato = uvria_FTSstring(0x811), *quem = uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
        const uvria_letra *torneio = uvria_FESU_GetTournamentName_indice(uvria_CSeasonSuspensionInfo_GetTournIndex(info), false);
        uvria_xsnprintf(texto, 128, formato, quem, torneio);
        uvria_MCU_GetEmailSender(uvria_CSeasonSuspensionInfo_GetTournIndex(info));
        uvria_xsnprintf(assunto, 128, uvria_FTSstring(0x989), ficha.nomes[1]);
        uvria_CSeason_NewEmail(0, 17, 1, assunto, texto);
    }
}

/* _ZN15CTeamManagement12RemovePlayerEi @003138e8 : tira do time e esvazia a ficha de carreira */
void uvria_CTeamManagement_RemovePlayer(uvria_CTeamManagement *este, int32_t jogador)
{
    uvria_CTeamLineup_RemovePlayer(&este->escalacao, jogador);
    uvria_CTeamRoles_RemovePlayer(&este->funcoes, jogador, &este->escalacao);
    if (este->dono) este->dono->total_jogadores--;
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    uvria_TSeasonPlayerState *j = uvria_estado(este, jogador);
    if (!j) return;
    j->id = -1;
    j->energia = -1;
    j->lesao = 0;
    j->moral = 0;
    memset(j->suspenso, 0, sizeof j->suspenso);
    memset(j->amarelos, 0, sizeof j->amarelos);
    j->contrato.a_venda = 0;
    j->contrato.salario = 0;
    j->contrato.temporadas = 0;
    j->contrato.recusas = 0;
}

/* _ZN15CTeamManagement9AddPlayerEibii @003139a4 : contrato de 3 temporadas com o salário padrão, ou de 1 se veio emprestado */
void uvria_CTeamManagement_AddPlayer(uvria_CTeamManagement *este, int32_t jogador, bool emprestado, int32_t clube, int32_t salario)
{
    uvria_CTeamLineup_AddPlayer(&este->escalacao, jogador);
    if (este->dono) este->dono->total_jogadores++;
    if (este->tipo != UVRIA_TECNICO_CARREIRA) return;
    uvria_TSeasonPlayerState *j = uvria_estado(este, -1);
    if (!j) return;
    uvria_descansado(j, jogador);
    j->contrato.a_venda = 0;
    j->contrato.emprestado = emprestado;
    j->contrato.salario = emprestado ? salario : uvria_CCompFinance_GetDefaultPlayerWage(jogador, este->time);
    j->contrato.temporadas = emprestado ? 1 : 3;
    j->contrato.clube = clube;
    j->contrato.recusas = 0;
}

/* _ZN15CTeamManagement12SetKitValuesEP5CTeam @00313ac0 : passa os uniformes de outro time para o dono */
void uvria_CTeamManagement_SetKitValues(uvria_CTeamManagement *este, const uvria_CTeam *time)
{
    uvria_CTeam *dono = este->dono;
    if (!dono) return;
    memcpy(dono->uniformes, time->uniformes, sizeof dono->uniformes);
    memcpy(dono->uniformes_goleiro, time->uniformes_goleiro, sizeof dono->uniformes_goleiro);
    dono->desconhecido_e0 = time->desconhecido_e0;
    memcpy(dono->modelos, time->modelos, sizeof dono->modelos);
    memcpy(dono->modelos_goleiro, time->modelos_goleiro, sizeof dono->modelos_goleiro);
    memcpy(dono->desconhecido_e9, time->desconhecido_e9, sizeof dono->desconhecido_e9);
    dono->patrocinador = time->patrocinador;
    dono->fabricante = time->fabricante;
}

/* todos os jogadores de um lado existem no outro */
static bool uvria_no_elenco(const uvria_TTeamPlayerLink *elenco, int32_t id)
{
    for (int i = 0; i < elenco->total; i++)
        if (elenco->ids[i] == id) return true;
    return false;
}
static bool uvria_na_escalacao(const uvria_CTeamManagement *este, int32_t id)
{
    int32_t total = uvria_CTeamLineup_GetNumPlayers(&este->escalacao);
    for (int i = 0; i < total; i++)
        if (uvria_CTeamLineup_GetID(&este->escalacao, i) == id) return true;
    return false;
}

/* _ZN15CTeamManagement7IsValidEv @00313b84 : a escalação bate com o banco de dados, com as fichas de carreira e com os papéis (que a original confere duas vezes) */
bool uvria_CTeamManagement_IsValid(uvria_CTeamManagement *este)
{
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(este->time, NULL, 0);
    int32_t total = uvria_CTeamLineup_GetNumPlayers(&este->escalacao);
    for (int i = 0; i < total; i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        if (id != -1 && !uvria_no_elenco(elenco, id)) return false;
    }
    for (int i = 0; i < elenco->total; i++)
        if (!uvria_na_escalacao(este, elenco->ids[i])) return false;
    for (int i = 0; este->tipo == UVRIA_TECNICO_CARREIRA && i < total; i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        if (id != -1 && !uvria_estado(este, id)) return false;
    }
    for (int p = 0; p < 2 * UVRIA_PAPEIS; p++)
        if (!uvria_e_titular(este, uvria_CTeamRoles_GetPlayerRole(&este->funcoes, p % UVRIA_PAPEIS))) return false;
    return true;
}

static void uvria_avisa_problema(const uvria_letra *qual)
{
    uvria_letra texto[256];
    uvria_xsnprintf(texto, 256, qual);
    uvria_FootballAnalytics_LogEvent_valor(107, false, texto, uvria_aEvents[107]);
}
/* cria a ficha de carreira de quem está escalado e não tem uma */
static bool uvria_completa_fichas(uvria_CTeamManagement *este, int32_t total)
{
    bool mudou = false;
    for (int i = 0; i < total; i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        if (id == -1 || uvria_estado(este, id)) continue;
        uvria_avisa_problema(u"Lineup player not found in player states");
        mudou = true;
        uvria_TSeasonPlayerState *j = uvria_estado(este, -1);
        if (!j) continue;
        uvria_descansado(j, id);
        j->contrato.temporadas = 2;
        j->contrato.salario = uvria_CCompFinance_GetDefaultPlayerWage(id, este->time);
        j->contrato.a_venda = 0;
        j->contrato.recusas = 0;
    }
    return mudou;
}
/* em cada torneio precisa haver 11 sem gancho; se faltar, perdoa na ordem da escalação */
static void uvria_perdoa_ganchos(uvria_CTeamManagement *este, int32_t torneio)
{
    int32_t livres = 0;
    for (int i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        const uvria_TSeasonPlayerState *j = uvria_estado(este, uvria_CTeamLineup_GetID(&este->escalacao, i));
        if (j && !j->suspenso[torneio]) livres++;
    }
    if (livres >= UVRIA_ONZE) return;
    for (int i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        uvria_TSeasonPlayerState *j = uvria_estado(este, uvria_CTeamLineup_GetID(&este->escalacao, i));
        if (!j || !j->suspenso[torneio]) continue;
        j->suspenso[torneio] = 0;
        if (livres > 9) break;
        livres++;
    }
}

/* _ZN15CTeamManagement8ValidateEbb @00313f04 : conserta a gestão que não bate com o banco de dados */
void uvria_CTeamManagement_Validate(uvria_CTeamManagement *este, bool dados_novos, bool forca)
{
    if (uvria_CDataBase_UpdatePending() && !forca) return;
    bool mudou = false;
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(este->time, NULL, 0);
    int32_t total = uvria_CTeamLineup_GetNumPlayers(&este->escalacao);
    for (int i = 0; i < total; i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        if (id == -1 || uvria_no_elenco(elenco, id)) continue;
        uvria_avisa_problema(u"Lineup player not found in link");
        uvria_CTeamManagement_RemovePlayer(este, id);
        i--;
        mudou = true;
    }
    for (int i = 0; i < elenco->total; i++) {
        if (uvria_na_escalacao(este, elenco->ids[i])) continue;
        uvria_avisa_problema(u"Link Player not found in lineup");
        uvria_CTeamManagement_AddPlayer(este, elenco->ids[i], false, UVRIA_PASSE_PROPRIO, -1);
        mudou = true;
    }
    if (este->tipo == UVRIA_TECNICO_CARREIRA) {
        if (uvria_completa_fichas(este, total)) mudou = true;
        for (int t = 0; t < UVRIA_TORNEIOS; t++) uvria_perdoa_ganchos(este, t);
    }
    uvria_acerta_papeis(este, 10);
    if (!mudou) return;
    uvria_letra texto[256];
    uvria_xstrlcpy(texto, dados_novos ? u"After Team Data Update" : u"CSeason::Load", 256);
    uvria_FootballAnalytics_LogEvent_valor(108, false, texto, uvria_aEvents[108]);
}

/* _ZN15CTeamManagement22GetNumPermanentPlayersERi @00314570 : quantos não são emprestados e, desses, quantos são goleiros */
int32_t uvria_CTeamManagement_GetNumPermanentPlayers(uvria_CTeamManagement *este, int32_t *goleiros)
{
    int32_t total = 0;
    *goleiros = 0;
    for (int i = 0; i < uvria_CTeamLineup_GetNumPlayers(&este->escalacao); i++) {
        int32_t id = uvria_CTeamLineup_GetID(&este->escalacao, i);
        const uvria_TSeasonPlayerState *j = uvria_estado(este, id);
        uvria_TPlayerInfo ficha;
        if (!j || j->contrato.emprestado) continue;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, id, -2, true, NULL, -1) && ficha.setor == 0) ++*goleiros;
        total++;
    }
    return total;
}
