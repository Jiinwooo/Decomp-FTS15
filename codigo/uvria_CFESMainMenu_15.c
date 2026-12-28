/* Menu principal: as opções, os quadros de cada painel e o andamento da tela. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_CFEStatsBox_15.h"
#include "uvria_CMyProfile_15.h"
#include "uvria_CXGSMusicPlayer.h"

enum { PAINEIS = 5, SEGUNDOS_DO_DIA = 86400 };
typedef struct { uvria_CFEPanel *itens[PAINEIS]; } uvria_Paineis_do_menu_15;
typedef struct { uvria_CFEStatsBox *itens[PAINEIS]; } uvria_Quadros_do_menu_15;
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t estado;
    float centro_y, centro_x, tempo;
    uvria_Quadros_do_menu_15 *quadros;      /* um por painel */
    uvria_CFEPanelMenu_15 *menu;
    uint8_t desconhecido_104[4];
    int32_t espera_musica;
    bool ocupado;
} uvria_CFESMainMenu_15;
UVRIA_LAYOUT32(uvria_CFESMainMenu_15, quadros, 0xfc);
UVRIA_LAYOUT32(uvria_CFESMainMenu_15, espera_musica, 0x108);
UVRIA_LAYOUT32(uvria_CFESMainMenu_15, ocupado, 0x10c);
typedef struct { uint8_t desconhecido_0[0x10]; int32_t mandante, visitante; uint8_t lado; } uvria_Desafio_diario_15;
UVRIA_LAYOUT_FIXO(uvria_Desafio_diario_15, lado, 0x18);
typedef struct { int32_t desconhecido_0, etapa, vaga; bool recarrega; } uvria_TCargaTemporada;
typedef struct uvria_JNI_do_menu_15 uvria_JNI_do_menu_15;
typedef struct {
    void *antes_do_metodo[113];
    void *(*GetStaticMethodID)(uvria_JNI_do_menu_15 *, void *, const char *, const char *);
    void *antes_do_texto[53];
    void *(*NewStringUTF)(uvria_JNI_do_menu_15 *, const char *);
} uvria_JNI_do_menu_vt_15;
UVRIA_LAYOUT32(uvria_JNI_do_menu_vt_15, NewStringUTF, 0x29c);
struct uvria_JNI_do_menu_15 { const uvria_JNI_do_menu_vt_15 *vt; };
static const struct { int32_t coluna, ordem; } PAINEL[PAINEIS] = { { 0, 0 }, { 0, 1 }, { 2, 0 }, { 2, 1 }, { 3, 1 } };

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(iMainMenuItems) extern const int32_t uvria_iMainMenuItems[PAINEIS];
UVRIA_JOGO(sMainMenuImages) extern const char *uvria_sMainMenuImages[PAINEIS];
UVRIA_JOGO(iGameModeSelectTextIDs) extern const int32_t uvria_iGameModeSelectTextIDs[4];
UVRIA_JOGO(_ZN13CFESMyProfile19iMyProfileMenuItemsE) extern const int32_t uvria_CFESMyProfile_rotulos[6];
UVRIA_JOGO(MC_tManagerModeFixtureInfo) extern uvria_Partida_do_quadro_15 uvria_MC_tManagerModeFixtureInfo;
UVRIA_JOGO(MC_bManagerModeFixtureSet) extern bool uvria_MC_bManagerModeFixtureSet;
UVRIA_JOGO(DMC_tDailyMatchChallengeInfo) extern uvria_Desafio_diario_15 uvria_DMC_tDailyMatchChallengeInfo;
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria_imagens(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel **paineis, const int32_t *textos, const char **imagens, int32_t total, int32_t largura, bool selecao_fixa, int32_t inicial);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este, uvria_TRect area, bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, const void *item);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, void *itens, int32_t direcao);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void *uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN13CFESSeasonHub14GetNextFixtureER5CStat) extern bool uvria_CFESSeasonHub_GetNextFixture(uvria_Item_partida_15 *item);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este, void *peca);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, void *peca, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(uvria_Perfil_15 *este, int32_t area);
UVRIA_JOGO(_ZN12CFESMainMenu16ms_bReinitPanelsE) extern bool uvria_CFESMainMenu_ms_bReinitPanels;
UVRIA_JOGO(_ZN12CFESMainMenu17ms_bApplyDBUpdateE) extern bool uvria_CFESMainMenu_ms_bApplyDBUpdate;
UVRIA_JOGO(_ZN10CDownloads26ms_bManagerModeInitialisedE) extern bool uvria_CDownloads_ms_bManagerModeInitialised;
UVRIA_JOGO(MC_bGeneratedTournInfo) extern bool uvria_MC_bGeneratedTournInfo;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(FE_bWasGameOnline) extern bool uvria_FE_bWasGameOnline;
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(FE_bRewardedVideoAwardTicket) extern bool uvria_FE_bRewardedVideoAwardTicket;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(SNDFE_Music_pSource) extern uvria_CXGSMusicPlayer *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN12CFESMainMenu12ReinitPanelsEv) extern void uvria_CFESMainMenu_ReinitPanels(uvria_CFESMainMenu_15 *este);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNI_do_menu_15 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNI_do_menu_15 *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN7CSeason16GetAsyncLoadInfoEv) extern uvria_TCargaTemporada *uvria_CSeason_GetAsyncLoadInfo(void);
UVRIA_JOGO(_ZN8CContext31LookAtDisplayingAdvertPostMatchEv) extern void uvria_CContext_LookAtDisplayingAdvertPostMatch(void);
UVRIA_JOGO(_ZN12CFESMainMenu19StartNewManagerModeEv) extern void uvria_CFESMainMenu_StartNewManagerMode(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern void *uvria_CFEPanelScreen_GetPanel(void *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(void *este);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_ZN7CSeason13AnySavesExistEb) extern bool uvria_CSeason_AnySavesExist(bool a);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int slot, bool nova);
UVRIA_JOGO(_ZN7CSeason7GetDateEi) extern uvria_CDateInfo uvria_CSeason_GetDate(int32_t turno);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida, const uvria_letra *origem);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int32_t valor, bool animar, bool salvar, bool avisar);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_ZN10CMyProfile5IncXPEi) extern void uvria_CMyProfile_IncXP(void *este, int32_t quanto);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(void *este);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int etapa);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN14CXGSServerTime16GetServerTimeSetEi) extern bool uvria_CXGSServerTime_GetServerTimeSet(int32_t minutos);
UVRIA_JOGO(_ZN10CGameSetup8SetTeamsEii) extern void uvria_CGameSetup_SetTeams(int32_t casa, int32_t fora);
UVRIA_JOGO(_ZN10CGameSetup13SetPlayerSideEii) extern void uvria_CGameSetup_SetPlayerSide(int jogador, int lado);
UVRIA_JOGO(_ZN10CGameSetup21SetFixedPlayerControlEib) extern void uvria_CGameSetup_SetFixedPlayerControl(int32_t lado, bool fixo);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(void *este, int32_t item);
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int tela, bool anima, void *a, void *b);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10AdOnScreenEv) extern bool uvria_CXGSRewardedVideos_AdOnScreen(void);
UVRIA_JOGO(_ZN13CXGSBannerAds17IsDisplayingModalEv) extern bool uvria_CXGSBannerAds_IsDisplayingModal(void);
UVRIA_JOGO(_ZN17CXGSInterstitials11IsDisplayedEv) extern bool uvria_CXGSInterstitials_IsDisplayed(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer8GetStateEv) extern int uvria_CXGSMusicPlayer_GetState(void *este);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(void *este);
UVRIA_JOGO(_ZN8CContext18CheckNewConfigFileEv) extern bool uvria_CContext_CheckNewConfigFile(void);
UVRIA_JOGO(_ZN8CContext18CheckNewDailyMatchEb) extern bool uvria_CContext_CheckNewDailyMatch(bool p0);
UVRIA_JOGO(_ZN16CSupportDownload14CheckDownloadsEv) extern void uvria_CSupportDownload_CheckDownloads(void);
UVRIA_JOGO(_ZN20CLeaderboardDownload15ProcessDownloadEv) extern void uvria_CLeaderboardDownload_ProcessDownload(void);
UVRIA_JOGO(_ZN10CDownloads32DataBaseFilesFinishedDownloadingEv) extern bool uvria_CDownloads_DataBaseFilesFinishedDownloading(void);
UVRIA_JOGO(_ZN10CDownloads15InitManagerModeEv) extern bool uvria_CDownloads_InitManagerMode(void);
UVRIA_JOGO(_Z26CM_DeleteCurrentMatchStatev) extern void uvria_CM_DeleteCurrentMatchState(void);
UVRIA_JOGO(_ZN7CSeason27InitGeneratedTournamentInfoEv) extern void uvria_CSeason_InitGeneratedTournamentInfo(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_Z29FE_UpdateSocialFlurryRateGameb) extern void uvria_FE_UpdateSocialFlurryRateGame(bool ignorar);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_ZN20CXGSSocialNetworking8LoggedInEi) extern bool uvria_CXGSSocialNetworking_LoggedIn(int32_t rede);
UVRIA_JOGO(_ZN20CXGSSocialNetworking17LogIntoGooglePlusEv) extern void uvria_CXGSSocialNetworking_LogIntoGooglePlus(void);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
extern int sprintf(char *, const char *, ...);

static uvria_CFEPanel *painel_de(uvria_CFESMainMenu_15 *este, int32_t i)
{
    return uvria_CFEPanelScreen_GetPanel(&este->tela, PAINEL[i].coluna, PAINEL[i].ordem);
}

static bool ja_jogou_hoje(void)
{
    return uvria_CXGSServerTime_GetDateTime(0, 0) / SEGUNDOS_DO_DIA * SEGUNDOS_DO_DIA == uvria_MP_cMyProfile.dia_do_desafio;
}

/* _ZN12CFESMainMenu8InitMenuEv @0022bafc : a partida diária fica bloqueada depois de jogada
 * trecho morto: o ramo do switch para painel maior que 4, que o laço de 0 a 4 nunca pede
*/
void uvria_CFESMainMenu_InitMenu(uvria_CFESMainMenu_15 *este)
{
    uvria_Paineis_do_menu_15 *paineis = uvria_novo_vetor(sizeof *paineis, 0, 0);
    *paineis = (uvria_Paineis_do_menu_15){ 0 };
    for (int32_t i = 0; i < PAINEIS; ++i) paineis->itens[i] = painel_de(este, i);
    este->menu = uvria_CFEPanelMenu_cria_imagens(uvria_novo(sizeof *este->menu, 0, 0), paineis->itens, uvria_iMainMenuItems, uvria_sMainMenuImages, PAINEIS, 90, 0, 0);
    if (ja_jogou_hoje()) {
        este->menu->opcoes[1].bloqueada = true;
        este->menu->paineis[1]->bloqueado = true;
    }
}

static uvria_CFEStatsBox *quadro_embaixo(uvria_CFEPanel *painel)
{
    const uvria_TRect area = uvria_CFEComponent_GetDrawRect(&painel->peca);
    const float imagem = area.altura * 0.46f;
    uvria_CFEStatsBox *quadro = uvria_novo(sizeof *quadro, 0, 0);
    return uvria_CFEStatsBox_cria(quadro, (uvria_TRect){ area.x, area.y + imagem, area.largura, area.altura - imagem }, 1);
}

static void escreve(uvria_letra *texto, int32_t id)
{
    uvria_xsnprintf(texto, 512, u"%s", uvria_FTSstring(id));
}

static void apaga_quadros(uvria_CFESMainMenu_15 *este)
{
    if (!este->quadros) return;
    for (int32_t i = 0; i < PAINEIS; ++i) {
        uvria_CFEStatsBox *quadro = este->quadros->itens[i];
        if (!quadro) continue;
        quadro->peca.vt->destroi_e_apaga(&quadro->peca);
        uvria_CFEPanel_NullComponent(painel_de(este, i), este->quadros->itens[i]);
    }
    if (este->quadros) uvria_apaga_vetor(este->quadros);
    este->quadros = 0;
}

/* carreira: o próximo jogo, guardado para não carregar a temporada de novo, ou o convite para começar */
static void quadro_da_carreira(uvria_CFESMainMenu_15 *este)
{
    uvria_CFEPanel *painel = painel_de(este, 0);
    este->quadros->itens[0] = quadro_embaixo(painel);
    uvria_CFEStatsBox_Setup(este->quadros->itens[0], 2, 0, 0, -1);
    if (uvria_CSeason_AnySavesExist(1) == 1) {
        uvria_Item_partida_15 item;
        uvria_CStat_cria_tipo(&item, 1);
        if (uvria_MC_bManagerModeFixtureSet) {
            item.jogo = uvria_MC_tManagerModeFixtureInfo;
            escreve(item.jogo.titulo, 0x8e2);
            uvria_CFEStatsBox_AddStat(este->quadros->itens[0], &item);
        } else {
            uvria_CSeason_Load(1, 0);
            if (uvria_CFESSeasonHub_GetNextFixture(&item) == 1) {
                const int32_t turno = item.jogo.turno;
                escreve(item.jogo.titulo, 0x8e2);
                item.jogo.data = uvria_CSeason_GetDate(turno);
                uvria_CFEStatsBox_AddStat(este->quadros->itens[0], &item);
                uvria_MC_tManagerModeFixtureInfo = item.jogo;
                uvria_MC_bManagerModeFixtureSet = true;
            }
        }
        uvria_CFEPanel_AddComponent(painel, este->quadros->itens[0], 0.0f, 0.0f, 7, 0, 0);
    } else {
        uvria_Item_texto_15 item;
        uvria_CFEComponent_GetDrawRect(&painel->peca);
        uvria_CFEStatsBox_Setup(este->quadros->itens[0], 1, 0, 0, 0);
        uvria_CStat_cria_tipo(&item, 0);
        escreve(item.textos[0], 0x39);
        escreve(item.textos[1], 0x8d4);
        item.total = 2;
        uvria_CFEStatsBox_AddStat(este->quadros->itens[0], &item);
        uvria_CFEPanel_AddComponent(painel, este->quadros->itens[0], 0.0f, 32.0f, 7, 0, 0);
    }
}

/* partida diária: o resultado de hoje, se já jogou, ou os times do desafio */
static void quadro_do_desafio(uvria_CFESMainMenu_15 *este)
{
    uvria_CFEPanel *painel = painel_de(este, 1);
    este->quadros->itens[1] = quadro_embaixo(painel);
    uvria_CFEStatsBox_Setup(este->quadros->itens[1], 2, 0, 0, -1);
    if (!ja_jogou_hoje()) {
        uvria_Item_partida_15 item;
        uvria_CStat_cria_tipo(&item, 1);
        escreve(item.jogo.titulo, 0xa85);
        item.jogo.mandante = uvria_DMC_tDailyMatchChallengeInfo.mandante;
        item.jogo.visitante = uvria_DMC_tDailyMatchChallengeInfo.visitante;
        item.jogo.da_pessoa = true;
        uvria_CFEStatsBox_AddStat(este->quadros->itens[1], &item);
    } else if (uvria_MP_cMyProfile.estatisticas.total[3].jogos >= 1) {
        uvria_Item_resultado_15 item;
        uvria_CStat_cria_tipo(&item, 2);
        uvria_xstrcpy(item.titulo, uvria_FTSstring(0x8e1));
        const uvria_TMatchInfo *ultimo = &uvria_MP_cMyProfile.estatisticas.total[3].ultimo;
        item.mandante = ultimo->time_casa;
        item.visitante = ultimo->time_fora;
        item.gols_mandante = ultimo->casa;
        item.gols_visitante = ultimo->fora;
        item.marca_mandante = ultimo->penaltis_casa > ultimo->penaltis_fora ? 2 : 0;
        item.marca_visitante = ultimo->penaltis_fora > ultimo->penaltis_casa ? 2 : 0;
        uvria_CFEStatsBox_AddStat(este->quadros->itens[1], &item);
    }
    uvria_CFEPanel_AddComponent(painel, este->quadros->itens[1], 0.0f, 0.0f, 7, 0, 0);
}

/* outros modos: os três da área VIP levam o aviso quando estão fechados */
static void quadro_dos_modos(uvria_CFESMainMenu_15 *este)
{
    uvria_Item_texto_15 item;
    uvria_CFEPanel *painel = painel_de(este, 2);
    este->quadros->itens[2] = quadro_embaixo(painel);
    uvria_CStat_cria_tipo(&item, 0);
    escreve(item.textos[0], 0x137);
    for (int32_t i = 0; i < 3; ++i) {
        const bool aberto = uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, i);
        const uvria_letra *modo = uvria_FTSstring(uvria_iGameModeSelectTextIDs[i]);
        if (aberto) uvria_xsnprintf(item.textos[i + 1], 512, u"%s", modo);
        else uvria_xsprintf_c(item.textos[i + 1], "%s %s", modo, uvria_FTSstring(0x9df));
    }
    escreve(item.textos[4], uvria_iGameModeSelectTextIDs[3]);
    item.total = 5;
    uvria_CFEStatsBox_AddStat(este->quadros->itens[2], &item);
    uvria_CFEPanel_AddComponent(painel, este->quadros->itens[2], 0.0f, 0.0f, 7, 0, 0);
}

static uvria_CFEStatsBox *quadro_inteiro(uvria_CFESMainMenu_15 *este, int32_t i)
{
    uvria_CFEPanel *painel = painel_de(este, i);
    uvria_CFEStatsBox *quadro = uvria_novo(sizeof *quadro, 0, 0);
    const uvria_TRect area = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFEStatsBox_cria(quadro, area, 1);
    este->quadros->itens[i] = quadro;
    return quadro;
}

static void quadro_do_treino(uvria_CFESMainMenu_15 *este)
{
    uvria_Item_texto_15 item;
    quadro_inteiro(este, 3);
    uvria_CStat_cria_tipo(&item, 0);
    escreve(item.textos[0], 0x8db);
    escreve(item.textos[1], 0x8d9);
    item.total = 2;
    uvria_CFEStatsBox_AddStat(este->quadros->itens[3], &item);
    uvria_CFEPanel_AddComponent(painel_de(este, 3), este->quadros->itens[3], 0.0f, 0.0f, 0, 0, 0);
}

static void quadro_do_perfil(uvria_CFESMainMenu_15 *este)
{
    uvria_Item_texto_15 item;
    quadro_inteiro(este, 4);
    uvria_CStat_cria_tipo(&item, 0);
    escreve(item.textos[0], 0x157);
    for (int32_t i = 0; i < 5; ++i) escreve(item.textos[i + 1], uvria_CFESMyProfile_rotulos[i]);
    uvria_xsprintf_c(item.textos[5], "%s / %s", item.textos[5], uvria_FTSstring(uvria_CFESMyProfile_rotulos[5]));
    item.total = 7;
    uvria_CFEStatsBox_AddStat(este->quadros->itens[4], &item);
    uvria_CFEPanel_AddComponent(painel_de(este, 4), este->quadros->itens[4], 0.0f, 0.0f, 0, 0, 0);
}

/* _ZN12CFESMainMenu9InitStatsEv @0022bcc4
*/
void uvria_CFESMainMenu_InitStats(uvria_CFESMainMenu_15 *este)
{
    apaga_quadros(este);
    este->quadros = uvria_novo_vetor(sizeof *este->quadros, 0, 0);
    *este->quadros = (uvria_Quadros_do_menu_15){ 0 };
    quadro_da_carreira(este);
    quadro_do_desafio(este);
    quadro_dos_modos(este);
    quadro_do_treino(este);
    quadro_do_perfil(este);
}

static void avisa(int32_t titulo, int32_t texto)
{
    const uvria_letra *t = uvria_FTSstring(titulo);
    uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, t, uvria_FTSstring(texto), 0, 0, 0, 128, 0);
}

/* créditos e XP guardados para aparecer na volta ao menu */
static void entrega_premios(void)
{
    if (!uvria_MP_cMyProfile.creditos_a_dar && !uvria_MP_cMyProfile.xp_a_dar && !uvria_MP_cMyProfile.boas_vindas && !uvria_MP_cMyProfile.credito_gratis_na_tela) return;
    const bool boas_vindas = uvria_MP_cMyProfile.boas_vindas;
    bool gratis = uvria_MP_cMyProfile.credito_gratis_na_tela;
    uvria_CCredits_AddCredits(uvria_MP_cMyProfile.creditos_a_dar, 0, 0, 1);
    if (boas_vindas) {
        uvria_CCredits_AddCredits(uvria_CConfig_GetVar(0xd), 0, 0, 1);
        uvria_MP_cMyProfile.boas_vindas = false;
        gratis = uvria_MP_cMyProfile.credito_gratis_na_tela;
    }
    if (gratis) {
        uvria_CCredits_AddCredits(uvria_CConfig_GetVar(0xe), 0, 0, 1);
        uvria_MP_cMyProfile.credito_gratis_na_tela = false;
    }
    uvria_CMyProfile_IncXP(&uvria_MP_cMyProfile, uvria_MP_cMyProfile.xp_a_dar);
    uvria_MP_cMyProfile.creditos_a_dar = 0;
    uvria_MP_cMyProfile.xp_a_dar = 0;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

static void abre_carreira(uvria_CFESMainMenu_15 *este)
{
    uvria_FE_eMode = 3;
    if (uvria_CSeason_AnySavesExist(1)) {
        uvria_FE_eMode = 3;
        uvria_CSeason_Load(1, 0);
        uvria_CSeason_SetActive(1);
        uvria_FE_SetFlowStep(9);
        uvria_FE_FlowForward();
    } else uvria_CFESMainMenu_StartNewManagerMode();
    este->ocupado = true;
}

static void abre_desafio(void)
{
    if (uvria_CXGSServerTime_GetServerTimeSet(0) != 1) { avisa(0x93b, 0xa9a); return; }
    uvria_FE_eMode = 2;
    uvria_CGameSetup_SetTeams(uvria_DMC_tDailyMatchChallengeInfo.mandante, uvria_DMC_tDailyMatchChallengeInfo.visitante);
    uvria_CGameSetup_SetPlayerSide(0, uvria_DMC_tDailyMatchChallengeInfo.lado);
    uvria_CGameSetup_SetFixedPlayerControl(0, 0);
    uvria_FE_ResetFlow();
    uvria_FE_FlowForward();
}

static void abre_treino(uvria_CFESMainMenu_15 *este)
{
    if (!uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, 4) && uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, 0) != 1) {
        uvria_letra texto[512];
        const uvria_letra *area = uvria_FTSstring(0x8d9);
        uvria_xsprintf_c(texto, "%s\n\n%s", area, uvria_FTSstring(0x994));
        uvria_UNLOCKABLES_eVIPUnlockTrigger = 4;
        uvria_CContext_PurchaseVIPPassMessage(texto);
        return;
    }
    uvria_FE_ForwardToScreen(0x1f, 1, 0, 0);
    este->ocupado = true;
}

/* página de uma rede social; a primeira visita rende créditos */
static void abre_rede(int32_t evento, const char *pagina, bool *ja_viu, int32_t premio)
{
    char endereco[256];
    uvria_SNDFE_PlaySFX(1, 1.0f);
    uvria_FootballAnalytics_LogEvent(evento, 0);
    sprintf(endereco, pagina, "http://s3.ftpub.net/fts15a");
    uvria_JNI_do_menu_15 *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("URLManager");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "OpenWebpage", "(Ljava/lang/String;Z)V");
    void *texto = jni->vt->NewStringUTF(jni, endereco);
    uvria__JNIEnv_CallStaticVoidMethod(jni, classe, metodo, texto, 1);
    if (*ja_viu) return;
    uvria_CCredits_AddCredits(uvria_CConfig_GetVar(premio), 0, 0, 1);
    *ja_viu = true;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}

static void retoma_musica(uvria_CFESMainMenu_15 *este)
{
    if (!uvria_SNDFE_Music_pSource || uvria_CXGSRewardedVideos_AdOnScreen() || uvria_CXGSBannerAds_IsDisplayingModal() || uvria_CXGSInterstitials_IsDisplayed()) return;
    if (uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource) != 2) return;
    if (este->espera_musica >= 10) uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
    else ++este->espera_musica;
}

/* _ZN12CFESMainMenu7ProcessEv @0022cae0
*/
void uvria_CFESMainMenu_Process(uvria_CFESMainMenu_15 *este)
{
    if (uvria_CFESMainMenu_ms_bReinitPanels) {
        uvria_CFESMainMenu_ReinitPanels(este);
        uvria_CFESMainMenu_ms_bReinitPanels = false;
        return;
    }
    uvria_CContext_CheckNewConfigFile();
    if (uvria_CContext_CheckNewDailyMatch(1) == 1) uvria_CFESMainMenu_ms_bReinitPanels = true;
    uvria_CSupportDownload_CheckDownloads();
    uvria_CLeaderboardDownload_ProcessDownload();
    if (uvria_CFESMainMenu_ms_bApplyDBUpdate && uvria_CDownloads_DataBaseFilesFinishedDownloading() == 1) {
        uvria_CDownloads_ms_bManagerModeInitialised = false;
        uvria_CDownloads_InitManagerMode();
        uvria_CFESMainMenu_ms_bApplyDBUpdate = false;
        uvria_CM_DeleteCurrentMatchState();
        uvria_MC_bGeneratedTournInfo = false;
        uvria_CSeason_InitGeneratedTournamentInfo();
    }
    este->ocupado = false;
    const uvria_TCargaTemporada *carga = uvria_CSeason_GetAsyncLoadInfo();
    if (carga && carga->etapa == 1) return;
    entrega_premios();

    uvria_CFEPanelScreen_Process(&este->tela);
    if (este->menu->peca.vt->Process(&este->menu->peca)) switch (este->menu->apertada) {
    case 0: abre_carreira(este); break;
    case 1: abre_desafio(); break;
    case 2:
        uvria_FE_ForwardToScreen(0x12, 1, 0, 0);
        este->ocupado = true;
        break;
    case 3: abre_treino(este); break;
    case 4:
        uvria_FE_ForwardToScreen(0x1e, 1, 0, 0);
        este->ocupado = true;
        return;
    }
    for (int32_t i = 0; i < 4; ++i) {
        uvria_CFEStatsBox *quadro = este->quadros->itens[i];
        if (quadro) quadro->peca.vt->Process(&quadro->peca);
    }
    if (este->tela.tela.desconhecido_c == 2 && uvria_FE_bWasGameOnline) uvria_FE_UpdateSocialFlurryRateGame(0);

    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case 6: avisa(0x2bf, 0x305); break;
    case 7: abre_rede(0x10, "%s/facebook.html", &uvria_MP_cMyProfile.viu_facebook, 0xad); break;
    case 8: abre_rede(0x11, "%s/twitter.html", &uvria_MP_cMyProfile.viu_twitter, 0xae); break;
    case 9:
        if (uvria_CXGSSocialNetworking_LoggedIn(8)) break;
        uvria_SNDFE_PlaySFX(1, 1.0f);
        uvria_FootballAnalytics_LogEvent(0x72, 0);
        uvria_CXGSSocialNetworking_LogIntoGooglePlus();
        break;
    case 21:
        if (uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 0) != 1) { avisa(0x93b, 0x701); return; }
        if (uvria_SNDFE_Music_pSource) {
            uvria_SNDFE_Music_Pause();
            este->espera_musica = 0;
        }
        uvria_SNDFE_PlaySFX(0x28, 1.0f);
        uvria_FE_bRewardedVideoTriggered = true;
        uvria_FE_bRewardedVideoAwardTicket = false;
        uvria_CContext_DisplayVideoAd(0, 0);
        return;
    }
    retoma_musica(este);
    uvria_CContext_LookAtDisplayingAdvertPostMatch();
}
