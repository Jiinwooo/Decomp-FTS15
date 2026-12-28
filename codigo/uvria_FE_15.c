/* Fluxo entre telas: volta para uma tela da pilha, próximo passo de cada modo de jogo e números da partida em rede. */
#include "uvria_CFEScreen.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"

typedef struct {
    uint8_t desconhecido_0[4];
    uvria_CFEScreen *telas[16];
    int32_t ids[16], proxima, retorno, total;
} uvria_CContext_15;
UVRIA_LAYOUT32(uvria_CContext_15, ids, 0x44);
UVRIA_LAYOUT32(uvria_CContext_15, retorno, 0x88);
UVRIA_LAYOUT32(uvria_CContext_15, total, 0x8c);
typedef struct { uint8_t desconhecido_0[0x10]; } uvria_TEnvConfig_15;
typedef struct { int32_t id; uint8_t desconhecido_4[0x110 - 4]; uvria_TEnvConfig_15 ambiente; uint8_t desconhecido_120[0x10f8 - 0x120 + UVRIA_PONTEIROS(3)]; } uvria_Time_15;
UVRIA_TAMANHO32(uvria_Time_15, 0x10f8);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_Time_15 times[2];
    uint8_t desconhecido_4a30[0x8a91 - 0x4a30 + UVRIA_PONTEIROS(52)], resultado;
    uint8_t desconhecido_8a92[0x8ab0 - 0x8a92];
    int32_t tipo_replay;
    uint8_t gols[2], desconhecido_8ab6[8];
    bool volta_local;
} uvria_TGame_15;
UVRIA_LAYOUT32(uvria_TGame_15, resultado, 0x8a91);
UVRIA_LAYOUT32(uvria_TGame_15, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_15, volta_local, 0x8abe);
typedef struct { uint8_t desconhecido_0[4 + UVRIA_PONTEIROS(1)]; bool ligado; } uvria_Feitos_15;
typedef struct {
    bool retomada;
    int32_t desconhecido_4[2], modo;
    uint8_t desconhecido_10[0x38 - 0x10];
    int32_t dificuldade;
    uint8_t desconhecido_3c[0x10b0 - 0x3c];
    int32_t times[2];
    void *tecnicos[4];
    uint8_t desconhecido_10c8[0x10fc - 0x10c8];
    uvria_Feitos_15 *feitos;
} uvria_TMatchSetupInfo_15;
UVRIA_LAYOUT32(uvria_TMatchSetupInfo_15, dificuldade, 0x38);
UVRIA_LAYOUT32(uvria_TMatchSetupInfo_15, times, 0x10b0);
UVRIA_LAYOUT32(uvria_TMatchSetupInfo_15, feitos, 0x10fc);
typedef struct {
    uint8_t desconhecido_0[0x11ec + UVRIA_PONTEIROS(3)];
    uvria_Feitos_15 feitos;
    uint8_t desconhecido_11f1[0x8bd8 - 0x11f4 + UVRIA_PONTEIROS(2)];
    struct { uint8_t desconhecido_0[0x48]; int32_t clima; } ajustes;
    uint8_t desconhecido_8c24[0x8c48 - 0x8c24], controles[5];
} uvria_Perfil_fluxo_15;
UVRIA_LAYOUT32(uvria_Perfil_fluxo_15, ajustes, 0x8bd8);
UVRIA_LAYOUT32(uvria_Perfil_fluxo_15, controles, 0x8c48);
typedef struct {                /* desafio do dia */
    uint8_t desconhecido_0[0x10];
    int32_t casa, fora;
    uint8_t lado, desconhecido_19[0x28 - 0x19];
    uvria_TMatchDateTime data;
    int32_t clima;
} uvria_TDailyMatchChallengeInfo_15;
UVRIA_LAYOUT_FIXO(uvria_TDailyMatchChallengeInfo_15, clima, 0x40);
typedef struct { uint8_t desconhecido_0[0x38]; int32_t numeros[10]; uint8_t desconhecido_60[4]; } uvria_TTeamStats_15;
UVRIA_TAMANHO_FIXO(uvria_TTeamStats_15, 100);
typedef struct { uint8_t desconhecido_0[0x10f8 + UVRIA_PONTEIROS(3)]; } uvria_TimeDaCarreira_15;

enum { MODO_AMISTOSO = 1, MODO_DESAFIO, MODO_CARREIRA, MODO_TORNEIO, MODO_TORNEIO_2, MODO_PENALTIS, MODO_TREINO, MODO_REDE, MODO_FIM_DE_JOGO = 10, MODO_TREINADOR, MODO_CARREIRA_2 };
enum { TELA_PRINCIPAL = 1, TELA_TIMES = 6, TELA_ESTATISTICAS = 0x10, TELA_CONTROLE = 0x22, TELA_ELENCO = 0x27, TELA_TREINADOR = 0x3b, TELA_TREINOS };

UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(tGame) extern uvria_TGame_15 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo_15 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_fluxo_15 uvria_MP_cMyProfile;
UVRIA_JOGO(DMC_tDailyMatchChallengeInfo) extern uvria_TDailyMatchChallengeInfo_15 uvria_DMC_tDailyMatchChallengeInfo;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_TTeamStats_15 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_ZN7CSeason8ms_cTeamE) extern uvria_TimeDaCarreira_15 uvria_CSeason_ms_cTeam;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(FE_bPlayedGame) extern bool uvria_FE_bPlayedGame;
UVRIA_JOGO(FE_iNumMultiplayerMatches) extern int32_t uvria_FE_iNumMultiplayerMatches;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(FE_iFlowDir) extern int32_t uvria_FE_iFlowDir;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(MR_bReplayViewer) extern bool uvria_MR_bReplayViewer;
UVRIA_JOGO(NISTEST_bActive) extern bool uvria_NISTEST_bActive;
UVRIA_JOGO(g_bDeleteScreenStack) extern bool uvria_g_bDeleteScreenStack;
UVRIA_JOGO(Context_NextContext) extern int32_t uvria_Context_NextContext;
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_ZN15CFESCoachingHUB13ms_eCoachModeE) extern int32_t uvria_CFESCoachingHUB_modo;
UVRIA_JOGO(_Z31CM_ApplySavedMatchStateCallbackv) extern void uvria_CM_ApplySavedMatchStateCallback(void);
UVRIA_JOGO(_Z24FE_GenericEndOfMatchFlowv) extern void uvria_FE_GenericEndOfMatchFlow(void);
UVRIA_JOGO(_ZN11CMatchSetup25SetMatchInitMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchInitMatchCallBack(void (*aviso)(void));
UVRIA_JOGO(_ZN11CMatchSetup26SetMatchEndOfMatchCallBackEPFvvE) extern void uvria_CMatchSetup_SetMatchEndOfMatchCallBack(void (*aviso)(void));
UVRIA_JOGO(_ZN11CMatchSetup28SetMatchControlsSinglePlayerEiP16TControlSettings) extern void uvria_CMatchSetup_SetMatchControlsSinglePlayer(int32_t lado, const uvria_TControlSettings *controle);
UVRIA_JOGO(_Z28XSYS_GetCurrentMatchDateTimeP14TMatchDateTime) extern void uvria_XSYS_GetCurrentMatchDateTime(uvria_TMatchDateTime *quando);
UVRIA_JOGO(_ZN8CContext15DeleteTopScreenEv) extern void uvria_CContext_DeleteTopScreen(void *este);
UVRIA_JOGO(_ZN8CContext4BackEbbb) extern void uvria_CContext_Back(void *ctx, bool animar, bool a, bool b);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento, bool final, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int uvria_CGameSetup_GetPlayerSide(int jogador);
UVRIA_JOGO(_ZN8CContext7ForwardEibPvS0_) extern void uvria_CContext_Forward(void *ctx, int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_ZN17CXNetworkGameFlow16GameFlowStepBackEv) extern void uvria_CXNetworkGameFlow_GameFlowStepBack(void);
UVRIA_JOGO(_ZN11CMatchSetup10MatchResetEv) extern void uvria_CMatchSetup_MatchReset(void);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int jogador, int lado);
UVRIA_JOGO(_ZN10CGameSetup8GetTeamsERiS0_) extern void uvria_CGameSetup_GetTeams(int *a, int *b);
UVRIA_JOGO(_ZN11CMatchSetup13SetMatchTeamsEiiP15CTeamManagementS1_bbi) extern void uvria_CMatchSetup_SetMatchTeams(int a, int b, void *ta, void *tb, bool c, bool d, int e);
UVRIA_JOGO(_ZN11CMatchSetup19SetMatchEnvironmentERK14TMatchDateTimeRK10TEnvConfig8EWeatheri) extern void uvria_CMatchSetup_SetMatchEnvironment(const void *data, const void *ambiente, int clima, int estadio);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_15 *uvria_CDataBase_GetTeamByID(int time);
UVRIA_JOGO(_ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb) extern void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(void *este, bool b);
UVRIA_JOGO(_ZN11CMatchSetup17RandomiseSettingsEv) extern void uvria_CMatchSetup_RandomiseSettings(void);
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int tipo, int a, bool b, int subtipo, int lado1, int lado2, bool c);
UVRIA_JOGO(_Z24CM_LoadCurrentMatchStateb) extern bool uvria_CM_LoadCurrentMatchState(bool reinicia);
UVRIA_JOGO(_ZN11CMatchSetup10SetResumedEb) extern void uvria_CMatchSetup_SetResumed(bool retomada);
UVRIA_JOGO(_ZN14CLoadingScreen4InitEf) extern void uvria_CLoadingScreen_Init(float tempo);
UVRIA_JOGO(_ZN10CGameSetup21SetFixedPlayerControlEib) extern void uvria_CGameSetup_SetFixedPlayerControl(int32_t lado, bool fixo);
UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
UVRIA_JOGO(_ZN17CXNetworkGameFlow19GameFlowStepForwardEv) extern void uvria_CXNetworkGameFlow_GameFlowStepForward(void);
UVRIA_JOGO(_ZN10CGameSetup23GetFixedPlayerControlIDEi) extern int32_t uvria_CGameSetup_GetFixedPlayerControlID(int32_t lado);
UVRIA_JOGO(_Z15CM_SetStartDatel) extern void uvria_CM_SetStartDate(int32_t data);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN7CSeason11HaveCoachesEv) extern bool uvria_CSeason_HaveCoaches(void);
UVRIA_JOGO(_ZN8CContext6SwitchEibPvS0_) extern void uvria_CContext_Switch(void *ctx, int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_Z20GM_ManagerModeFEFlowv) extern void uvria_GM_ManagerModeFEFlow(void);
UVRIA_JOGO(_Z25GM_SingleTournamentFEFlowv) extern void uvria_GM_SingleTournamentFEFlow(void);
UVRIA_JOGO(_Z17GM_ShootoutFEFlowv) extern void uvria_GM_ShootoutFEFlow(void);
UVRIA_JOGO(_Z15TRAINING_FEFlowv) extern void uvria_TRAINING_FEFlow(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);

/* _Z17FE_ReturnToScreenib @001a0b08 : fecha as telas de cima até achar a pedida e traz a do topo para cima dela.
 * Com a tela pedida já no topo, a original copia o que está antes da lista: aqui só refaz a entrada.

 * efeito(uvria_CContext_DeleteTopScreen)=uvria_CContext_ms_pThis.total-1 estouro=uvria_CContext_ms_pThis.desconhecido_0 */
void uvria_FE_ReturnToScreen(int32_t tela, bool animar)
{
    int32_t aberta = -1;
    while (uvria_CContext_ms_pThis->total && uvria_CContext_ms_pThis->ids[uvria_CContext_ms_pThis->total - 1] != tela) {
        if (aberta == -1) aberta = --uvria_CContext_ms_pThis->total;        /* a tela atual não é destruída ainda */
        else uvria_CContext_DeleteTopScreen(uvria_CContext_ms_pThis);
    }
    uvria_CContext_ms_pThis->retorno = tela;
    if (aberta != -1) {
        uvria_CContext_ms_pThis->telas[uvria_CContext_ms_pThis->total] = uvria_CContext_ms_pThis->telas[aberta];
        ++uvria_CContext_ms_pThis->total;
    }
    uvria_CContext_Back(uvria_CContext_ms_pThis, animar, 0, 1);
    uvria_CFEScreen *nova = uvria_CContext_ms_pThis->telas[uvria_CContext_ms_pThis->total - 1];
    nova->vt->InitCompControl(nova);
}

static void registra(int32_t evento, int32_t numero)
{
    uvria_letra texto[32];
    uvria_xsnprintf(texto, 32, u"%i", numero);
    uvria_FootballAnalytics_LogEvent_valor(evento, 0, texto, uvria_aEvents[evento]);
}

/* gols da partida, no geral e pela dificuldade */
static void registra_gols(int32_t geral, int32_t facil, int32_t gols)
{
    uvria_letra texto[32];
    uvria_xsnprintf(texto, 32, u"%i", gols);
    uvria_FootballAnalytics_LogEvent_valor(geral, 0, texto, uvria_aEvents[geral]);
    const int32_t nivel = uvria_CMatchSetup_ms_tInfo.dificuldade, evento = facil + (nivel < 100 ? 0 : nivel < 300 ? 1 : 2);
    uvria_FootballAnalytics_LogEvent_valor(evento, 0, texto, uvria_aEvents[evento]);
}

/* _Z18FE_LogFlurryEventsv @0019f284
*/
void uvria_FE_LogFlurryEvents(void)
{
    if (!uvria_FE_bPlayedGame || uvria_tGame.resultado == 2) return;
    const int32_t lado = uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
    const uvria_TTeamStats_15 *meus = &uvria_STAT_tTeamStats[lado];
    registra_gols(0x17, 0x27, uvria_tGame.gols[lado]);
    registra_gols(0x18, 0x2a, uvria_tGame.gols[1 - lado]);
    registra(0x19, meus->numeros[3]);
    registra(0x1a, meus->numeros[2]);
    registra(0x1b, meus->numeros[9]);
    registra(0x1c, meus->numeros[0]);
    registra(0x1d, meus->numeros[1]);
    uvria_FE_iNumMultiplayerMatches = 0;
}

static void abre(int32_t tela)
{
    uvria_CContext_Forward(uvria_CContext_ms_pThis, tela, 1, NULL, NULL);
}

static void volta(void)
{
    if (uvria_XNET_bAreLinked && !uvria_tGame.volta_local) uvria_CXNetworkGameFlow_GameFlowStepBack();
    else uvria_CContext_Back(uvria_CContext_ms_pThis, 1, 0, 1);
}

static void prepara_partida(void)
{
    uvria_CMatchSetup_MatchReset();
    uvria_CMatchSetup_ms_tInfo.feitos = &uvria_MP_cMyProfile.feitos;
    uvria_MP_cMyProfile.feitos.ligado = true;
}

static void lados(int32_t do_jogador)
{
    uvria_CGameSetup_SetPlayerSide(0, do_jogador);
    for (int32_t i = 1; i < 4; ++i) uvria_CGameSetup_SetPlayerSide(i, 2);
}

static void poe_controle(int32_t lado, int32_t no_controle, int32_t qual)
{
    uvria_TControlSettings c = { 0 };
    c.lado = no_controle;
    __builtin_memcpy(c.opcoes, uvria_MP_cMyProfile.controles, 4);
    c.desconhecido_8 = uvria_MP_cMyProfile.controles[4];
    c.controle = qual;
    uvria_CMatchSetup_SetMatchControlsSinglePlayer(lado, &c);
}

static void poe_times(void)
{
    int32_t casa, fora;
    uvria_CGameSetup_GetTeams(&casa, &fora);
    uvria_CMatchSetup_SetMatchTeams(casa, fora, 0, 0, 1, 0, 0);
    lados(0);
    poe_controle(uvria_CGameSetup_GetPlayerSide(0), 0, -1);
}

static void poe_ambiente(const uvria_TMatchDateTime *data, int32_t clima)
{
    uvria_CMatchSetup_SetMatchEnvironment(data, &uvria_CDataBase_GetTeamByID(uvria_CMatchSetup_ms_tInfo.times[0])->ambiente, clima, -1);
    uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.ajustes, 1);
    uvria_CMatchSetup_RandomiseSettings();
}

static void regras_do_amistoso(void)
{
    uvria_TMatchDateTime agora;
    uvria_CMatchSetup_SetMatchProperties(0, 1, 1, 0, -1, -1, 0);
    uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
    uvria_XSYS_GetCurrentMatchDateTime(&agora);
    poe_ambiente(&agora, uvria_MP_cMyProfile.ajustes.clima);
}

/* troca a interface pela partida */
static void comeca_partida(void)
{
    if (uvria_CMatchSetup_ms_tInfo.retomada) {
        uvria_CM_LoadCurrentMatchState(0);
        uvria_CMatchSetup_SetMatchInitMatchCallBack(uvria_CM_ApplySavedMatchStateCallback);
        uvria_CMatchSetup_SetResumed(1);
    }
    if (uvria_CMatchSetup_ms_tInfo.modo == 7 || uvria_tGame.tipo_replay == 2 || uvria_MR_bReplayViewer || uvria_CMatchSetup_ms_tInfo.retomada || uvria_NISTEST_bActive)
        uvria_CLoadingScreen_Init(10.0f);
    uvria_g_bDeleteScreenStack = true;
    uvria_Context_NextContext = 1;
    uvria_FE_iFlowStep = -1;
}

/* fecha todas as telas menos a atual, que passa a ser a única */
static void fecha_as_de_baixo(void)
{
    int32_t aberta = -1;
    while (uvria_CContext_ms_pThis->total) {
        if (aberta == -1) aberta = --uvria_CContext_ms_pThis->total;
        else uvria_CContext_DeleteTopScreen(uvria_CContext_ms_pThis);
    }
    if (aberta == -1) return;                               /* guarda: sem tela nenhuma, a original copiava o que vem antes da lista */
    uvria_CContext_ms_pThis->telas[0] = uvria_CContext_ms_pThis->telas[aberta];
    ++uvria_CContext_ms_pThis->total;
}

void uvria_FE_AplicaPasso(void);

static void fluxo_amistoso(void)
{
    if (uvria_FE_iFlowStep < 0) volta();
    else if (uvria_FE_iFlowStep == 0) {
        prepara_partida();
        abre(TELA_TIMES);
    } else if (uvria_FE_iFlowStep == 1) {
        poe_times();
        uvria_CGameSetup_SetFixedPlayerControl(0, 0);
        uvria_CGameSetup_SetFixedPlayerControlID(0, -1);
        if (uvria_XNET_bAreLinked) {
            if (uvria_FE_iFlowDir == 1) uvria_CXNetworkGameFlow_GameFlowStepForward();
            else uvria_CXNetworkGameFlow_GameFlowStepBack();
            return;
        }
        const int32_t lado = uvria_FE_iFlowDir == 1 ? 1 : -1;       /* este passo não tem tela: segue no mesmo sentido */
        uvria_FE_iFlowStep += lado;
        uvria_FE_iFlowDir = lado;
        uvria_FE_AplicaPasso();
    } else if (uvria_FE_iFlowStep == 2) {
        regras_do_amistoso();
        abre(TELA_CONTROLE);
    } else if (uvria_FE_iFlowStep == 3) comeca_partida();
}

static void fluxo_desafio(void)
{
    const uvria_TDailyMatchChallengeInfo_15 *desafio = &uvria_DMC_tDailyMatchChallengeInfo;
    if (uvria_FE_iFlowStep < 0) volta();
    else if (uvria_FE_iFlowStep == 0) {
        int32_t casa, fora;
        prepara_partida();
        uvria_CGameSetup_GetTeams(&casa, &fora);            /* não usa: os times são os do desafio */
        uvria_CMatchSetup_SetMatchTeams(desafio->casa, desafio->fora, 0, 0, 1, 0, 0);
        lados(desafio->lado);
        const int32_t lado = uvria_CGameSetup_GetPlayerSide(0);
        poe_controle(lado, lado, uvria_CGameSetup_GetFixedPlayerControlID(0));
        uvria_CMatchSetup_SetMatchProperties(1, 0, 0, 0, -1, -1, 0);
        uvria_CMatchSetup_SetMatchEndOfMatchCallBack(uvria_FE_GenericEndOfMatchFlow);
        poe_ambiente(&desafio->data, desafio->clima);
        uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
        abre(TELA_CONTROLE);
    } else if (uvria_FE_iFlowStep == 1) {
        enum { UM_DIA = 86400 };
        uvria_CM_SetStartDate(uvria_CXGSServerTime_GetDateTime(0, 0) / UM_DIA * UM_DIA);
        comeca_partida();
    }
}

static void fluxo_rede(void)
{
    if (uvria_FE_iFlowStep < 0) volta();
    else if (uvria_FE_iFlowStep == 0) {
        prepara_partida();
        abre(TELA_TIMES);
    } else if (uvria_FE_iFlowStep == 1) {
        poe_times();
        const int32_t lado = uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
        if (uvria_FE_iFlowDir == 1) uvria_CContext_Forward(uvria_CContext_ms_pThis, TELA_ELENCO, 1, &uvria_tGame.times[lado], (void *)(intptr_t)2);
    } else if (uvria_FE_iFlowStep == 2) {
        const int32_t lado = uvria_CGameSetup_GetPlayerSide(0);
        poe_controle(lado, lado, uvria_CGameSetup_GetFixedPlayerControlID(0));
        regras_do_amistoso();
        uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
        abre(TELA_CONTROLE);
    } else if (uvria_FE_iFlowStep == 3) comeca_partida();
}

static void fluxo_fim_de_jogo(void)
{
    if (uvria_FE_iFlowStep < 0 || (uvria_FE_iFlowStep == 0 && uvria_FE_iFlowDir < 0)) {
        uvria_CFESMatchStats_ms_eMode = uvria_FE_iFlowStep < 0 ? 1 : 2;
        if (uvria_FE_iFlowStep == 0) uvria_FE_iFlowStep = -1;
        uvria_FE_ReturnToScreen(TELA_ESTATISTICAS, 1);
    } else if (uvria_FE_iFlowStep == 0) {
        while (uvria_CContext_ms_pThis->total > 0) uvria_CContext_DeleteTopScreen(uvria_CContext_ms_pThis);
        abre(TELA_PRINCIPAL);
        uvria_FE_iFlowStep = -1;
    } else if (uvria_FE_iFlowStep == 1) {
        fecha_as_de_baixo();
        abre(TELA_PRINCIPAL);
        uvria_FE_iFlowStep = -1;
    } else if (uvria_FE_iFlowStep == 2) {
        fecha_as_de_baixo();
        abre(TELA_PRINCIPAL);
    }
}

static void fluxo_treinador(void)
{
    if (uvria_FE_iFlowStep == 0) {
        uvria_CSeason_HaveCoaches();
        uvria_CFESCoachingHUB_modo = 0;
        uvria_CContext_Forward(uvria_CContext_ms_pThis, TELA_TREINADOR, 1, &uvria_CSeason_ms_cTeam, NULL);
    } else if (uvria_FE_iFlowStep == 1) abre(TELA_TREINOS);
    else if (uvria_FE_iFlowStep == 2) {
        uvria_FE_iFlowStep = 0;
        uvria_CContext_Switch(uvria_CContext_ms_pThis, TELA_TREINADOR, 1, NULL, NULL);
    }
}

/* FUN_001af990 @0019f990 : o passo atual do modo de jogo escolhido

 * uvria_CMatchSetup_ms_tInfo.modo=6,7 uvria_tGame.tipo_replay=1,2,3 ret(uvria_CGameSetup_GetPlayerSide)=0..1
 * efeito(uvria_CContext_DeleteTopScreen)=uvria_CContext_ms_pThis.total-1 estouro=uvria_CContext_ms_pThis.desconhecido_0 */
void uvria_FE_AplicaPasso(void)
{
    switch (uvria_FE_eMode) {
    case MODO_AMISTOSO: fluxo_amistoso(); break;
    case MODO_DESAFIO: fluxo_desafio(); break;
    case MODO_CARREIRA: case MODO_CARREIRA_2: uvria_GM_ManagerModeFEFlow(); break;
    case MODO_TORNEIO: case MODO_TORNEIO_2: uvria_GM_SingleTournamentFEFlow(); break;
    case MODO_PENALTIS: uvria_GM_ShootoutFEFlow(); break;
    case MODO_TREINO: uvria_TRAINING_FEFlow(); break;
    case MODO_REDE: fluxo_rede(); break;
    case MODO_FIM_DE_JOGO: fluxo_fim_de_jogo(); break;
    case MODO_TREINADOR: fluxo_treinador(); break;
    }
}
