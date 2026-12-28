/* Pré-jogo: menus da tela, partida simulada e o acerto com o outro aparelho no jogo em rede. */
#include "uvria_CFEScreen.h"
#include "uvria_CFEPanelMenu_3.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CFEKitSelector.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CSeasonSchedule.h"

enum { UVRIA_AMISTOSO = 10, UVRIA_PRECO_SIMULACAO = 0x92, UVRIA_AREA_VIP_CRAQUE = 3, UVRIA_JOGO_DE_VOLTA = 2, UVRIA_LARGURA_OPCAO = 90 };
typedef struct {                        /* CFEPanelMenu */
    uvria_CFEComponent peca;
    uint32_t desconhecido_a4[(0xc8 - 0xa4) / 4 + UVRIA_PONTEIROS(1) / 4];
    uvria_Opcao_painel_3 *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecionada;                /* 0xd0 */
    bool selecao_fixa;
} uvria_MenuPreJogo_14;
UVRIA_LAYOUT32(uvria_MenuPreJogo_14, opcoes, 0xc8);
UVRIA_TAMANHO32(uvria_MenuPreJogo_14, 0xd8);
typedef struct { uvria_CFEPanel *painel; } uvria_UmPainel_14;
typedef struct { uvria_letra *texto; } uvria_UmTexto_14;
typedef struct { uvria_letra letras[256]; } uvria_TextoPreJogo_14;
typedef struct {
    uvria_CFEScreen tela;
    uvria_MenuPreJogo_14 *time, *simula, *craque;           /* 0x2c */
    bool saindo;                        /* 0x38 */
    uint8_t desconhecido_39[3];
    uvria_UmTexto_14 *textos;           /* 0x3c */
} uvria_CFESPreGame_14;
UVRIA_LAYOUT32(uvria_CFESPreGame_14, time, 0x2c);
UVRIA_LAYOUT32(uvria_CFESPreGame_14, saindo, 0x38);
UVRIA_LAYOUT32(uvria_CFESPreGame_14, textos, 0x3c);
typedef struct {                        /* CXSyncPacket e o que cada lado conta ao outro */
    bool voltar[2], avancar[2];
    uint8_t desconhecido_4[4];
    int32_t uniforme;                   /* 8 */
    uvria_CTeamManagement tecnico;      /* 0xc */
    int32_t camera, distancia;          /* 0x878 */
    bool recebido;                      /* 0x880 */
    uint8_t desconhecido_881[3];
} uvria_PacotePreGame_14;
UVRIA_LAYOUT32(uvria_PacotePreGame_14, tecnico, 0xc);
UVRIA_LAYOUT32(uvria_PacotePreGame_14, camera, 0x878);
UVRIA_LAYOUT32(uvria_PacotePreGame_14, recebido, 0x880);
UVRIA_TAMANHO32(uvria_PacotePreGame_14, 0x884);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[0x8ab4 - 0x863d + UVRIA_PONTEIROS(19)];
    uint8_t gols[2];                    /* 0x8ab4 */
    uint8_t desconhecido_8ab6[0x9350 - 0x8ab6 + UVRIA_PONTEIROS(12)];
    uint8_t gols_penaltis[2];           /* 0x9350 */
} uvria_TGame_prejogo_14;
UVRIA_LAYOUT32(uvria_TGame_prejogo_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_prejogo_14, lado_local, 0x863c);
UVRIA_LAYOUT32(uvria_TGame_prejogo_14, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_prejogo_14, gols_penaltis, 0x9350);
typedef struct {                        /* TSeasonMatchScoreInfo */
    bool jogado;
    uint8_t desconhecido_1;
    uint16_t times[2];
    uint8_t gols[2], desempate[2];      /* 6; no desempate, 1 = no placar somado, 2 = nos pênaltis */
    uint8_t desconhecido_a[240];
} uvria_PlacarSimulado_14;
UVRIA_LAYOUT_FIXO(uvria_PlacarSimulado_14, gols, 6);
UVRIA_TAMANHO_FIXO(uvria_PlacarSimulado_14, 250);
typedef struct { uint8_t desconhecido_0[2], total, grupos; uint16_t *times; uint8_t *gols; } uvria_RodadaAnterior_14;

typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_prejogo_14;     /* 2 = voltando a uma tela já montada */
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_prejogo_14 *uvria_CContext_ms_pThis;
void uvria_CFESPreGame_InitMenu(uvria_CFESPreGame_14 *este);
UVRIA_JOGO(tGame) extern uvria_TGame_prejogo_14 uvria_tGame;
UVRIA_JOGO(g_cPreGameLink) extern uvria_PacotePreGame_14 uvria_g_cPreGameLink[2];
UVRIA_JOGO(_ZN11CFESPreGame14m_iTHScoreAwayE) extern int32_t uvria_CFESPreGame_m_iTHScoreAway;
UVRIA_JOGO(_ZN11CFESPreGame14m_iTHScoreHomeE) extern int32_t uvria_CFESPreGame_m_iTHScoreHome;
UVRIA_JOGO(sPreGameTeamManMenuImages) extern const char *uvria_sPreGameTeamManMenuImages[];
UVRIA_JOGO(sPreGameSimMatchMenuImages) extern const char *uvria_sPreGameSimMatchMenuImages[];
UVRIA_JOGO(sPreGameStarPlayerMenuImages) extern const char *uvria_sPreGameStarPlayerMenuImages[];
UVRIA_JOGO(MC_sTournamentIndexFlurryStrings) extern const uvria_letra *uvria_MC_sTournamentIndexFlurryStrings[14];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_PacotePreGame_14 *este);
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_MenuPreJogo_14 *uvria_CFEPanelMenu_cria_imagens(uvria_MenuPreJogo_14 *este, uvria_UmPainel_14 *paineis, const int32_t *textos, const char **imagens, int32_t total, int32_t largura, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPPKwiibi) extern uvria_MenuPreJogo_14 *uvria_CFEPanelMenu_cria_textos(uvria_MenuPreJogo_14 *este, uvria_UmPainel_14 *paineis, uvria_UmTexto_14 *textos, int32_t total, int32_t largura, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenu9SetImagesEPPKc) extern void uvria_CFEPanelMenu_SetImages(uvria_MenuPreJogo_14 *este, const char **imagens);
UVRIA_JOGO(_ZN7CSeason23GetCurrentTurnMatchInfoER17TScheduleTurnInfo) extern void uvria_CSeason_GetCurrentTurnMatchInfo(uvria_TTurnInfo *info);
UVRIA_JOGO(_ZN11CTournament16GetPrevRoundInfoEv) extern uvria_RodadaAnterior_14 *uvria_CTournament_GetPrevRoundInfo(void *este);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo24SetCurUserMatchScoreInfoE21TSeasonMatchScoreInfo) extern void uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(uvria_CSeasonPerTurnInfo *este, uvria_PlacarSimulado_14 placar);
UVRIA_JOGO(_ZN7CSeason25GenerateCurrentTurnScoresEP21TSeasonMatchScoreInfo) extern void uvria_CSeason_GenerateCurrentTurnScores(uvria_PlacarSimulado_14 *placar);
UVRIA_JOGO(_ZN15CTeamManagement12SetKitValuesEP5CTeam) extern void uvria_CTeamManagement_SetKitValues(uvria_CTeamManagement *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN11CFESPreGame11SetLoadGameEv) extern void uvria_CFESPreGame_SetLoadGame(uvria_CFESPreGame_14 *este);
UVRIA_JOGO(_Z20XGSNet_GetHostStatusv) extern int32_t uvria_XGSNet_GetHostStatus(void);
UVRIA_JOGO(_ZN13CXNetworkGame21GameSetupHostSettingsEv) extern void uvria_CXNetworkGame_GameSetupHostSettings(void);
UVRIA_JOGO(_ZN13CXNetworkGame20GameSendHostSettingsEv) extern void uvria_CXNetworkGame_GameSendHostSettings(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket12SetReadyBackEib) extern void uvria_CXSyncPacket_SetReadyBack(uvria_PacotePreGame_14 *pacote, int32_t jogador, bool pronto);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket15SetReadyForwardEib) extern void uvria_CXSyncPacket_SetReadyForward(uvria_PacotePreGame_14 *pacote, int32_t jogador, bool pronto);
UVRIA_JOGO(_ZN17CXNetworkGameFlow21GameFlowSyncCheckBackEPKvi) extern bool uvria_CXNetworkGameFlow_GameFlowSyncCheckBack(const void *pacotes, int32_t tamanho);

UVRIA_JOGO(_ZN11CFESPreGame11s_bLoadGameE) extern bool uvria_CFESPreGame_s_bLoadGame;
UVRIA_JOGO(_ZN14CLoadingScreen4InitEf) extern void uvria_CLoadingScreen_Init(float tempo);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
/* _ZN11CFESPreGame4InitEPvS0_ @0023986c
*/
void uvria_CFESPreGame_Init(uvria_CFESPreGame_14 *este, void *a, void *b)
{
    (void)a;
    (void)b;
    uvria_CFESPreGame_s_bLoadGame = false;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    for (int32_t i = 0; i < 2; ++i) {
        uvria_g_cPreGameLink[i].recebido = false;
        uvria_CXSyncPacket_Clear(&uvria_g_cPreGameLink[i]);
    }
    uvria_CLoadingScreen_Init(10.0f);
    uvria_CFESPreGame_InitMenu(este);
    uvria_CFETitle_Setup_texto(este->tela.titulo, uvria_FTSstring(0x2a3), -1);
    este->saindo = false;
    uvria_CFESPreGame_m_iTHScoreAway = -1;
    uvria_CFESPreGame_m_iTHScoreHome = -1;
}

UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int32_t uvria_CGameSetup_GetPlayerSide(int32_t jogador);
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN11CMatchSetup24GetPreGameTeamManagementEi) extern uvria_CTeamManagement *uvria_CMatchSetup_GetPreGameTeamManagement(int32_t lado);
UVRIA_JOGO(_ZN15CTeamManagement8CopyDataEPKS_) extern void uvria_CTeamManagement_CopyData(uvria_CTeamManagement *este, const uvria_CTeamManagement *outro);
UVRIA_JOGO(_ZN13CXNetworkGame14ms_iCameraTypeE) extern int16_t uvria_CXNetworkGame_ms_iCameraType[2];
UVRIA_JOGO(_ZN13CXNetworkGame14ms_iCameraDistE) extern int16_t uvria_CXNetworkGame_ms_iCameraDist[2];
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora);
/* _ZN11CFESPreGame13ApplySyncDataEv @0023a82c
 * guarda: em rede há sempre os lados 0 e 1.
*/
void uvria_CFESPreGame_ApplySyncData(void)
{
    if (!uvria_XNET_bAreLinked) return;
    int32_t outro = 1 - uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
    uvria_CTeamManagement *tecnico = uvria_CMatchSetup_GetPreGameTeamManagement(outro);
    uvria_CTeamManagement_CopyData(tecnico, &uvria_g_cPreGameLink[outro].tecnico);
    for (int32_t i = 0; i < 2; ++i) {
        uvria_CXNetworkGame_ms_iCameraType[i] = (int16_t)uvria_g_cPreGameLink[i].camera;
        uvria_CXNetworkGame_ms_iCameraDist[i] = (int16_t)uvria_g_cPreGameLink[i].distancia;
    }
    uvria_CTeamManagement_SetKitValues(tecnico, uvria_CDataBase_GetTeamByID(uvria_tGame.times[outro].id));
    uvria_CGameSetup_SetTeams(uvria_tGame.times[0].id, uvria_tGame.times[1].id);
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CLoadingScreen8GetPanelEi) extern uvria_CFEPanel *uvria_CLoadingScreen_GetPanel(int32_t indice);
static uvria_UmPainel_14 *lista_de_um(int32_t indice)
{
    uvria_UmPainel_14 *lista = uvria_novo_vetor(sizeof(uvria_UmPainel_14), 0, 0);
    lista->painel = NULL;
    lista->painel = uvria_CLoadingScreen_GetPanel(indice);
    return lista;
}

static void remove_menu(uvria_MenuPreJogo_14 **menu)
{
    if (!*menu) return;
    (*menu)->peca.vt->destroi_e_apaga(&(*menu)->peca);
    *menu = NULL;
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
/* Cada menu daqui tem uma opção só. */
static uvria_MenuPreJogo_14 *cria_menu(uvria_UmPainel_14 *lista, const int32_t *texto, const char **imagens)
{
    return uvria_CFEPanelMenu_cria_imagens(uvria_novo(sizeof(uvria_MenuPreJogo_14), 0, 0), lista, texto, imagens, 1, UVRIA_LARGURA_OPCAO, false, -1);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN7CSeason24GetActiveTournamentIndexEv) extern int32_t uvria_CSeason_GetActiveTournamentIndex(void);
/* Simular custa moedas, e o preço vai no texto. No amistoso é de graça. */
static void monta_simulacao(uvria_CFESPreGame_14 *este)
{
    static const int32_t so_simular[1] = { 0x14d };
    uvria_letra preco[256];
    uvria_UmPainel_14 *lista = lista_de_um(5);
    remove_menu(&este->simula);
    const uvria_letra *formato = uvria_FTSstring(0x75d);
    uvria_xsnprintf(preco, 256, formato, uvria_CConfig_GetVar(UVRIA_PRECO_SIMULACAO));
    este->textos = uvria_novo_vetor(sizeof(uvria_UmTexto_14), 0, 0);
    este->textos->texto = NULL;
    uvria_TextoPreJogo_14 *texto = uvria_novo_vetor(sizeof(uvria_TextoPreJogo_14), 0, 0);
    memset(texto, 0, sizeof(uvria_TextoPreJogo_14));
    uvria_xsnprintf(texto->letras, 256, u"%s - %s", uvria_FTSstring(0x14d), preco);
    este->textos->texto = texto->letras;
    if (uvria_CSeason_GetActiveTournamentIndex() == UVRIA_AMISTOSO) {
        este->simula = cria_menu(lista, so_simular, uvria_sPreGameSimMatchMenuImages);
        return;
    }
    este->simula = uvria_CFEPanelMenu_cria_textos(uvria_novo(sizeof(uvria_MenuPreJogo_14), 0, 0), lista, este->textos, 1, UVRIA_LARGURA_OPCAO, false, -1);
    uvria_CFEPanelMenu_SetImages(este->simula, uvria_sPreGameSimMatchMenuImages);
}

UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_ZN14CLoadingScreen18m_bStarPlayerPanelE) extern bool uvria_CLoadingScreen_m_bStarPlayerPanel;
UVRIA_JOGO(_ZN14CLoadingScreen16m_bSimulatePanelE) extern bool uvria_CLoadingScreen_m_bSimulatePanel;
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(void *perfil,int32_t area);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
/* _ZN11CFESPreGame8InitMenuEv @00239944
 * versão segura: o preço tem limite de 256 letras.

 *        ret(uvria_CSeason_GetActiveTournamentIndex)=0,3,10 ret(uvria_CMyProfile_IsVIPAreaUnlocked)=0,1 ret(uvria_FTSstring)=texto:Simular ret(uvria_FTSstring)@0x75d=texto:%d~moedas */
void uvria_CFESPreGame_InitMenu(uvria_CFESPreGame_14 *este)
{
    static const int32_t gerenciar[1] = { 0x7d }, craque_liberado[1] = { 0xa0e }, craque_fechado[1] = { 0x9e2 };
    uvria_UmPainel_14 *lista = uvria_novo_vetor(sizeof(uvria_UmPainel_14), 0, 0);
    lista->painel = NULL;
    lista->painel = uvria_CLoadingScreen_GetPanel(uvria_CMatchSetup_GetUserSide(uvria_XNET_iLinkNumber) ? 4 : 0);
    remove_menu(&este->time);
    este->time = cria_menu(lista, gerenciar, uvria_sPreGameTeamManMenuImages);
    bool com_craque = uvria_CLoadingScreen_m_bStarPlayerPanel, com_simulacao = uvria_CLoadingScreen_m_bSimulatePanel;
    este->textos = NULL;
    if (com_simulacao) monta_simulacao(este);
    if (!com_craque) return;
    lista = lista_de_um(com_simulacao ? 6 : 5);
    remove_menu(&este->craque);
    bool liberado = uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, UVRIA_AREA_VIP_CRAQUE);
    este->craque = cria_menu(lista, liberado ? craque_liberado : craque_fechado, uvria_sPreGameStarPlayerMenuImages);
}

UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void *uvria_CSeason_GetActiveTournament(void);
/* Quem passa de fase: 1 = o da casa, 2 = o de fora, 0 = ninguém, ou não é jogo de volta. */
static int32_t vencedor_no_somado(const uvria_PlacarSimulado_14 *placar)
{
    uvria_TTurnInfo jogo;
    uvria_CSeason_GetCurrentTurnMatchInfo(&jogo);
    uint8_t casa = placar->gols[0], fora = placar->gols[1];
    uvria_tGame.gols[0] = casa;
    uvria_tGame.gols[1] = fora;
    uvria_tGame.gols_penaltis[1] = 0;
    uvria_tGame.gols_penaltis[0] = 0;
    if (jogo.desconhecido_4 != UVRIA_JOGO_DE_VOLTA) return 0;
    const uvria_RodadaAnterior_14 *ida = uvria_CTournament_GetPrevRoundInfo(uvria_CSeason_GetActiveTournament());
    int32_t ida_casa = -1, ida_fora = -1;
    for (int32_t i = 0; i < ida->total; ++i) {
        if (ida->times[i] == placar->times[0]) ida_casa = ida->gols[i];
        else if (ida->times[i] == placar->times[1]) ida_fora = ida->gols[i];
    }
    if (ida_casa + casa != ida_fora + fora || fora == ida_casa) return 0;
    return fora > ida_casa ? 2 : 1;     /* empate no somado: valem os gols fora de casa */
}

UVRIA_JOGO(_Z31MCU_ShouldCurMatchGoToPenaltiesv) extern bool uvria_MCU_ShouldCurMatchGoToPenalties(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
static void desempata(uvria_PlacarSimulado_14 *placar)
{
    placar->desempate[0] = placar->desempate[1] = 0;
    int32_t vencedor = vencedor_no_somado(placar);
    if (vencedor) {
        placar->desempate[vencedor - 1] = 1;
    } else if (uvria_MCU_ShouldCurMatchGoToPenalties()) {
        int32_t lado = uvria_XSYS_Random(2) ? 1 : 0;
        placar->desempate[lado] = 2;
        uvria_tGame.gols_penaltis[lado] = 1;
    }
}

UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
static bool modo_carreira(void)
{
    int32_t modo = uvria_FE_eMode;
    return modo == 3 || modo == 4 || modo == 5 || modo == 12;
}

UVRIA_JOGO(_ZN7CSeason17SetTeamManagementEP15CTeamManagement) extern void uvria_CSeason_SetTeamManagement(uvria_CTeamManagement *gerencia);
static void guarda_tecnico(void)
{
    uvria_CSeason_SetTeamManagement(uvria_CMatchSetup_GetPreGameTeamManagement(uvria_CMatchSetup_GetUserSide(0)));
}

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
static void paga_simulacao(uvria_letra texto[256], int32_t torneio, int32_t preco)
{
    uvria_xsprintf_c(texto, "%s", uvria_MC_sTournamentIndexFlurryStrings[torneio]);
    uvria_FootballAnalytics_LogEvent_valor(0x59, false, texto, uvria_aEvents[0x59]);
    if (torneio == UVRIA_AMISTOSO) return;
    uvria_CREDITS_eSpendTrigger = 10;
    uvria_CCredits_SubtractCredits(preco);
}

UVRIA_JOGO(_ZN7CSeason21GetCurTurnTeamFixtureEiRiS0_) extern bool uvria_CSeason_GetCurTurnTeamFixture(int32_t time,int32_t *casa,int32_t *fora);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN7CSeason13GenerateScoreEiiiRhS0_) extern void uvria_CSeason_GenerateScore(int32_t rodada,int32_t casa,int32_t fora,uint8_t *gols_casa,uint8_t *gols_fora);
UVRIA_JOGO(_ZN7CSeason12IncHomeGamesEv) extern void uvria_CSeason_IncHomeGames(void);
static void simula_partida(uvria_PlacarSimulado_14 *placar)
{
    int32_t casa = -2, fora = -2;
    uvria_CSeason_GetCurTurnTeamFixture(uvria_CSeason_GetUserTeamID(), &casa, &fora);
    placar->jogado = true;
    placar->times[0] = (uint16_t)casa;
    placar->times[1] = (uint16_t)fora;
    int32_t rodada = uvria_CTournament_GetCurRound(uvria_CSeason_GetActiveTournament());
    uvria_CSeason_GenerateScore(rodada, placar->times[0], placar->times[1], &placar->gols[0], &placar->gols[1]);
    desempata(placar);
    if (placar->times[0] == uvria_CSeason_GetUserTeamID()) uvria_CSeason_IncHomeGames();
}

UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN18CSeasonPerTurnInfo18SetSimmedLastMatchEb) extern void uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(uvria_CSeasonPerTurnInfo *este,bool simulado);
UVRIA_JOGO(MC_tPerTurnInfo) extern uvria_CSeasonPerTurnInfo uvria_MC_tPerTurnInfo;
UVRIA_JOGO(_ZN11CMatchSetup8MatchEndEhh) extern void uvria_CMatchSetup_MatchEnd(uint8_t casa,uint8_t fora);
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t etapa);
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
/* _ZN11CFESPreGame21SimulateMatchCallbackEiPv @00239408
 * guarda: sempre há um torneio ativo, de 0 a 13.

 *        ret(uvria_CSeason_GetUserTeamID)=5,8 uvria_CSeason_GenerateScore.gols_casa=0,1,2 uvria_CSeason_GenerateScore.gols_fora=0,1,2 uvria_CSeason_GetCurrentTurnMatchInfo.info.desconhecido_4=1,2,2,2,2,2 ret(uvria_CTournament_GetPrevRoundInfo)=!
 *        ret(uvria_CTournament_GetPrevRoundInfo.total)=0,4,8 ret(uvria_CTournament_GetPrevRoundInfo.times)=5,6,7,8 ret(uvria_CTournament_GetPrevRoundInfo.gols)=0,1,2
 *        ret(uvria_MCU_ShouldCurMatchGoToPenalties)=0,1 ret(uvria_XSYS_Random)=0,1 uvria_FE_eMode=2,3,4,5,6,12,13 ret(uvria_CSeason_GetIsManagerMode)=0,1 */
bool uvria_CFESPreGame_SimulateMatchCallback(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    int32_t torneio = uvria_CSeason_GetActiveTournamentIndex();
    int32_t preco = torneio == UVRIA_AMISTOSO ? 0 : uvria_CConfig_GetVar(UVRIA_PRECO_SIMULACAO);
    if (uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) < preco) {
        const uvria_letra *titulo = uvria_FTSstring(0x5d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, uvria_FTSstring(0x63d), 0, NULL, 0, 128, false);
        return false;
    }
    uvria_letra texto[256];
    uvria_PlacarSimulado_14 placar;     /* defeito da original: só os campos com nome são preenchidos, e vai tudo para a temporada */
    paga_simulacao(texto, torneio, preco);
    simula_partida(&placar);
    uvria_CSeasonPerTurnInfo_SetSimmedLastMatch(&uvria_MC_tPerTurnInfo, true);
    uvria_CSeasonPerTurnInfo_SetCurUserMatchScoreInfo(&uvria_MC_tPerTurnInfo, placar);
    uvria_CSeason_GenerateCurrentTurnScores(&placar);
    if (modo_carreira()) guarda_tecnico();
    uvria_CMatchSetup_MatchEnd(placar.gols[0], placar.gols[1]);
    uvria_CFESMatchStats_ms_eMode = 3;
    uvria_FE_SetFlowStep(uvria_CSeason_GetIsManagerMode() ? 6 : 5);
    uvria_FE_ForwardToScreen(16, true, NULL, NULL);
    return false;
}

static bool acionado(uvria_MenuPreJogo_14 *menu)
{
    return menu && menu->peca.vt->Process(&menu->peca);
}

static void pergunta(bool (*resposta)(int32_t, void *), int32_t tipo, const uvria_letra *titulo, const uvria_letra *texto)
{
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, tipo, titulo, texto, 0, NULL, 0, 128, false);
}

UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
static void abre_escalacao(uvria_CTeam *time)
{
    uvria_CFESLineup_modo = 1;
    uvria_CFESLineup_modo_tecnico = 0;
    uvria_FE_ForwardToScreen(4, true, time, NULL);
}

static void pergunta_se_simula(void)
{
    if (uvria_CSeason_GetActiveTournamentIndex() == UVRIA_AMISTOSO) {
        const uvria_letra *titulo = uvria_FTSstring(0x14d);
        pergunta(uvria_CFESPreGame_SimulateMatchCallback, 1, titulo, uvria_FTSstring(0x9e1));
        return;
    }
    uvria_letra preco[256], texto[256];
    int32_t valor = uvria_CConfig_GetVar(UVRIA_PRECO_SIMULACAO);
    uvria_xsnprintf(preco, 256, uvria_FTSstring(0x75d), valor);
    uvria_xsnprintf(texto, 256, uvria_FTSstring(0x9eb), preco);
    pergunta(uvria_CFESPreGame_SimulateMatchCallback, 1, uvria_FTSstring(0x14d), texto);
}

UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(uvria_CMyProfile *perfil,int32_t item);
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pKitSelectorE) extern uvria_CFEKitSelector *uvria_CLoadingScreen_ms_pKitSelector;
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN16CFESSelectPlayer16SetPlayerKitTeamEb) extern void uvria_CFESSelectPlayer_SetPlayerKitTeam(bool mandante);
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
/* Jogar só com o craque é da área VIP; quem não tem recebe a oferta. */
static void escolhe_craque(void)
{
    if (uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, UVRIA_AREA_VIP_CRAQUE) || uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0)) {
        int32_t lado = uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
        bool uniforme_de_casa = uvria_CLoadingScreen_ms_pKitSelector->uniformes[lado == 0 ? 0 : 1] == 0;
        uvria_CGfxPlayer_FreeKits();
        uvria_CFESSelectPlayer_SetPlayerKitTeam(uniforme_de_casa);
        uvria_FE_ForwardToScreen(39, true, &uvria_tGame.times[lado], (void *)3);
        return;
    }
    uvria_letra texto[256];
    const uvria_letra *oferta = uvria_FTSstring(0x5cd);
    uvria_xsnprintf(texto, 256, u"%s\n\n%s", oferta, uvria_FTSstring(0x994));
    uvria_UNLOCKABLES_eVIPUnlockTrigger = 3;
    uvria_CContext_PurchaseVIPPassMessage(texto);
}

UVRIA_JOGO(_ZN10CGameSetup23SetFixedPlayerControlIDEii) extern void uvria_CGameSetup_SetFixedPlayerControlID(int32_t lado, int32_t id);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
static void volta(uvria_CFESPreGame_14 *este)
{
    int32_t etapa = -1;
    este->saindo = true;
    if (modo_carreira()) guarda_tecnico();
    switch (uvria_FE_eMode) {
        case 1: etapa = 0; break;
        case 3: case 12: etapa = 4; break;
        case 5: etapa = 3; break;
        case 8:
            uvria_CGameSetup_SetFixedPlayerControlID(uvria_CGameSetup_GetPlayerSide(0), -1);
            etapa = 1;
            break;
        default: break;
    }
    if (etapa < 0) {
        uvria_FE_FlowBack();
        return;
    }
    uvria_FE_SetFlowStep(etapa);
    uvria_FE_BackToScreen(true, false, true);
}

UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
/* Sem rede. Diz se a tela foi deixada para trás. */
static bool cuida_dos_menus(uvria_CFESPreGame_14 *este)
{
    if (acionado(este->time)) abre_escalacao(&uvria_tGame.times[uvria_CGameSetup_GetPlayerSide(0)]);
    if (acionado(este->simula)) pergunta_se_simula();
    if (acionado(este->craque)) escolhe_craque();
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.ajuda);
    if (botao == 1) {
        volta(este);
        return true;
    }
    if (botao == 6) {
        const uvria_letra *titulo = uvria_FTSstring(0x2a3);
        pergunta(NULL, 0, titulo, uvria_FTSstring(0x73a));
    } else if (botao == 0) {
        uvria_CMatchSetup_IsAnyTournMode();
        uvria_CFESPreGame_SetLoadGame(este);
    }
    return false;
}

UVRIA_JOGO(_ZN14CLoadingScreen13GetKitForSideEi) extern int32_t uvria_CLoadingScreen_GetKitForSide(int32_t lado);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket7s_uTickE) extern uint32_t uvria_CXSyncPacket_tick;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager14s_bDataSharingE) extern bool uvria_CXNetworkDataShareManager_compartilhando;
UVRIA_JOGO(_ZN25CXNetworkDataShareManager21DataShareCheckTimeoutEi) extern void uvria_CXNetworkDataShareManager_DataShareCheckTimeout(int32_t limite);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_ZN17CXNetworkGameFlow23GameFlowGetHashIteratorEv) extern uint32_t uvria_CXNetworkGameFlow_GameFlowGetHashIterator(void);
UVRIA_JOGO(_ZN25CXNetworkDataShareManager13DataShareInitEPvS0_jjbPFvvE) extern void uvria_CXNetworkDataShareManager_DataShareInit(void *local,void *outro,uint32_t bytes,uint32_t id,bool espera,void (*fim)(void));
UVRIA_JOGO(_ZN11CFESPreGame20PreGamePacketReceiveEv) extern void uvria_CFESPreGame_PreGamePacketReceive(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowDataShareSentUpdateEv) extern void uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate(void);
/* A cada 16 passos o pacote deste lado vai para o outro. */
static void envia_pacote(void)
{
    int32_t eu = uvria_XNET_iLinkNumber, uniforme = uvria_CLoadingScreen_GetKitForSide(eu);
    eu = uvria_XNET_iLinkNumber;
    uvria_PacotePreGame_14 *pacote = &uvria_g_cPreGameLink[eu];
    pacote->uniforme = uniforme;
    pacote->camera = uvria_MP_cMyProfile.opcoes.desconhecido_38;
    pacote->distancia = uvria_MP_cMyProfile.opcoes.desconhecido_3c;
    pacote->tecnico = *uvria_CMatchSetup_GetPreGameTeamManagement(uvria_CMatchSetup_GetUserSide(eu));
    if (uvria_CXSyncPacket_tick++ & 15) return;
    if (uvria_CXNetworkDataShareManager_compartilhando) {
        uvria_CXNetworkDataShareManager_DataShareCheckTimeout(5);
        return;
    }
    eu = uvria_XNET_iLinkNumber;
    uint32_t nome = uvria_XGSHash("CPreGameLink"), vez = uvria_CXNetworkGameFlow_GameFlowGetHashIterator();
    uvria_CXNetworkDataShareManager_DataShareInit(&uvria_g_cPreGameLink[eu], &uvria_g_cPreGameLink[1 - eu], sizeof(uvria_PacotePreGame_14), vez + nome, false, uvria_CFESPreGame_PreGamePacketReceive);
    uvria_CXNetworkGameFlow_GameFlowDataShareSentUpdate();
}

UVRIA_JOGO(_ZN13CXNetworkGame21GameSetWaitingMessageEb) extern void uvria_CXNetworkGame_GameSetWaitingMessage(bool ativo);
static void cuida_dos_botoes_em_rede(uvria_CFESPreGame_14 *este)
{
    int32_t eu = uvria_XNET_iLinkNumber;
    uvria_PacotePreGame_14 *pacote = &uvria_g_cPreGameLink[eu];
    if (pacote->voltar[eu] || pacote->avancar[eu]) return;
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.ajuda);
    if (botao == 1) {
        este->saindo = true;
        uvria_CXSyncPacket_SetReadyBack(pacote, eu, true);
    } else if (botao == 0) {
        if (uvria_XGSNet_GetHostStatus() == 1) {
            uvria_CXNetworkGame_GameSetupHostSettings();
            uvria_CXNetworkGame_GameSendHostSettings();
        }
        uvria_CXNetworkGame_GameSetWaitingMessage(true);
        uvria_CXSyncPacket_SetReadyForward(&uvria_g_cPreGameLink[uvria_XNET_iLinkNumber], uvria_XNET_iLinkNumber, true);
    }
}

UVRIA_JOGO(_ZN14CLoadingScreen13SetKitForSideEii) extern void uvria_CLoadingScreen_SetKitForSide(int32_t lado, int32_t uniforme);
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowSyncCheckAllForwardEPKvi) extern bool uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(const void *pacotes, int32_t tamanho);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
static void cuida_da_rede(uvria_CFESPreGame_14 *este)
{
    envia_pacote();
    int32_t outro = 1 - uvria_XNET_iLinkNumber;
    uvria_CLoadingScreen_SetKitForSide(outro, uvria_g_cPreGameLink[outro].uniforme);
    if (acionado(este->time)) {
        uint8_t lado = (uint8_t)uvria_CGameSetup_GetPlayerSide(uvria_XNET_iLinkNumber);
        uvria_tGame.lado_local = lado;
        abre_escalacao(&uvria_tGame.times[lado]);
    }
    cuida_dos_botoes_em_rede(este);
    if (uvria_CXNetworkGameFlow_GameFlowSyncCheckBack(uvria_g_cPreGameLink, sizeof(uvria_PacotePreGame_14))) {
        este->saindo = true;
        uvria_FE_FlowBack();
    } else if (uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(uvria_g_cPreGameLink, sizeof(uvria_PacotePreGame_14))) {
        uvria_CFESPreGame_ApplySyncData();
        uvria_FE_FlowForward();
    }
}

UVRIA_JOGO(_ZN14CLoadingScreen7ProcessEf) extern bool uvria_CLoadingScreen_Process(float tempo);
UVRIA_JOGO(_ZN10CFEEffects19StopTicketAnimationEv) extern void uvria_CFEEffects_StopTicketAnimation(void);
/* _ZN11CFESPreGame7ProcessEv @00239e20
 * versão segura: textos com limite de 256 letras.
 * O aviso de espera ao voltar (0x23a4a0) não é alcançável: o botão só é lido com a volta ainda não pedida.

 *        ret(uvria_CMyProfile_IsItemUnlocked)=0,1 uvria_CLoadingScreen_ms_pKitSelector=! uniformes=0,1 ret(uvria_CFEHelpTextManager_Process)=0,1,1,1,1,2,6 uvria_FE_eMode=0,1,1,1,2,3,4,5,8,8,8,12,13 uvria_CFESPreGame_s_bLoadGame=0,1
 *        uvria_CXSyncPacket_tick=0,1,15,16,32 ret(uvria_XGSNet_GetHostStatus)=0,1,2 voltar=0,0,0,1 avancar=0,0,0,1 ret(uvria_CXNetworkGameFlow_GameFlowSyncCheckBack)=0,1 ret(uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward)=0,1
 *        ret(uvria_CMatchSetup_GetPreGameTeamManagement)=! ret(uvria_FTSstring)=texto:Simula ret(uvria_FTSstring)@0x75d=texto:%d~moedas ret(uvria_FTSstring)@0x9eb=texto:Por~%s tam=uvria_PacotePreGame_14 trecho_morto=0x23a4a0..0x23a4a8 */
void uvria_CFESPreGame_Process(uvria_CFESPreGame_14 *este)
{
    uvria_CLoadingScreen_Process(0.0f);
    if (!uvria_XNET_bAreLinked && cuida_dos_menus(este)) return;
    if (uvria_CFESPreGame_s_bLoadGame) {
        uvria_CFEEffects_StopTicketAnimation();
        uvria_FE_FlowForward();
    }
    if (uvria_XNET_bAreLinked) cuida_da_rede(este);
}
