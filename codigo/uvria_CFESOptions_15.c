/* Tela de opções: monta o menu de cada aba, acompanha as mudanças e conta ao serviço de estatísticas o que mudou. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_CFEMenu_15.h"
#include "uvria_CMyProfile_15.h"

enum { ABA_JOGO, ABA_TELA, ABA_SOM, ABA_AVANCADO, VERSAO_DO_JOGO = 0x82a };
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEPanelMenu_15 *abas;
    uvria_CFEMenu_15 *menu;
    int32_t aba;
    bool em_partida;
    uvria_Ajustes_do_perfil_15 ajustes;         /* como estavam ao abrir a tela */
    uint8_t desconhecido_798[0x7bc - 0x798];
    int32_t opcao_unica;                        /* valor das opções travadas no modo de um jogador só */
} uvria_CFESOptions_15;
UVRIA_LAYOUT32(uvria_CFESOptions_15, ajustes, 0xfc);
UVRIA_LAYOUT32(uvria_CFESOptions_15, opcao_unica, 0x7bc);
typedef struct { uint8_t desconhecido_0[0x12 + UVRIA_PONTEIROS(1)]; int8_t jogador_fixo; } uvria_Controle_das_opcoes_15;
typedef struct { uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)]; uvria_Controle_das_opcoes_15 *controle; uint8_t desconhecido_8644[0x8abe - 0x8644 + UVRIA_PONTEIROS(18)]; bool em_partida; } uvria_Jogo_das_opcoes_15;
UVRIA_LAYOUT32(uvria_Jogo_das_opcoes_15, em_partida, 0x8abe);
typedef struct uvria_JNI_das_opcoes_15 uvria_JNI_das_opcoes_15;
typedef struct {
    void *antes_de_excluir[23];
    void (*DeleteLocalRef)(uvria_JNI_das_opcoes_15 *, void *);
    void *antes_do_metodo[89];
    void *(*GetStaticMethodID)(uvria_JNI_das_opcoes_15 *, void *, const char *, const char *);
    void *antes_do_texto[55];
    const char *(*GetStringUTFChars)(uvria_JNI_das_opcoes_15 *, void *, uint8_t *);
} uvria_JNI_das_opcoes_vt_15;
UVRIA_LAYOUT32(uvria_JNI_das_opcoes_vt_15, GetStaticMethodID, 0x1c4);
UVRIA_LAYOUT32(uvria_JNI_das_opcoes_vt_15, GetStringUTFChars, 0x2a4);
struct uvria_JNI_das_opcoes_15 { const uvria_JNI_das_opcoes_vt_15 *vt; };

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(tGame) extern uvria_Jogo_das_opcoes_15 uvria_tGame;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(iSettings) extern const int32_t uvria_iSettings[5];
UVRIA_JOGO(iDisplay) extern const int32_t uvria_iDisplay[8];
UVRIA_JOGO(iAudio) extern const int32_t uvria_iAudio[3];
UVRIA_JOGO(iOnOffOps) extern const int32_t uvria_iOnOffOps[2];
UVRIA_JOGO(iNamesOps) extern const int32_t uvria_iNamesOps[3];
UVRIA_JOGO(iDifficultyOps) extern const int32_t uvria_iDifficultyOps[3];
UVRIA_JOGO(iHalfLengthOps) extern const int32_t uvria_iHalfLengthOps[5];
UVRIA_JOGO(iCameraOpSP) extern const int32_t uvria_iCameraOpSP[1];
UVRIA_JOGO(iCameraOps) extern const int32_t uvria_iCameraOps[4];
UVRIA_JOGO(iPercentOptionsSP) extern const int32_t uvria_iPercentOptionsSP[1];
UVRIA_JOGO(iPercentOptionsA) extern const int32_t uvria_iPercentOptionsA[11];
UVRIA_JOGO(iPercentOptions) extern const int32_t uvria_iPercentOptions[11];
UVRIA_JOGO(iWeatherOps) extern const int32_t uvria_iWeatherOps[4];
UVRIA_JOGO(dado_00732330) extern uvria_letra uvria_texto_clipboard_opcoes[64];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(MC_bManagerModeFixtureSet) extern bool uvria_MC_bManagerModeFixtureSet;
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu_15 *uvria_CFEMenu_cria(uvria_CFEMenu_15 *este, int32_t total, const int32_t *itens, int32_t colunas, int32_t linhas, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu_15 *este, int32_t indice, int32_t botao, bool linha_inteira, const int32_t *valores, int32_t inicio, int32_t total, int32_t *valor, float escala, uvria_letra **textos, int32_t alinhamento);
UVRIA_JOGO(_ZN20CProfileGameSettings23UpdateDynamicDifficultyEi) extern void uvria_CProfileGameSettings_UpdateDynamicDifficulty(uvria_Ajustes_do_perfil_15 *este, int32_t mudanca);
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNI_das_opcoes_15 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_JNI_das_opcoes_15 *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN9CDataBase14GetFileVersionE9EDataFile9ESaveSlot) extern int32_t uvria_CDataBase_GetFileVersion(int32_t arquivo, int32_t vaga);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, void *peca, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN11CFESOptions18SetAdvancedOptionsEv) extern void uvria_CFESOptions_SetAdvancedOptions(uvria_CFESOptions_15 *este);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *destino, const char *origem, uint32_t cabe);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int tela, bool anima, void *a, void *b);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(void *este, float x, float y, int32_t ancora, void *painel);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern void *uvria_CFEPanelScreen_GetPanel(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFEPanel17NullAllComponentsEv) extern void uvria_CFEPanel_NullAllComponents(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento, bool final, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN10CXGSDevice11GetDeviceIDEPwjb) extern bool uvria_CXGSDevice_GetDeviceID(uvria_letra *destino, unsigned tamanho, bool opcao);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN11CFESOptions13InformationCBEiPv) extern bool uvria_CFESOptions_InformationCB(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN16CSupportDownload15DownloadSupportEv) extern void uvria_CSupportDownload_DownloadSupport(void);
UVRIA_JOGO(_ZN13CTextDatabase18UnloadLanguageTextEv) extern void uvria_CTextDatabase_UnloadLanguageText(void);
UVRIA_JOGO(_ZN13CTextDatabase16LoadLanguageTextEib) extern void uvria_CTextDatabase_LoadLanguageText(int32_t idioma, bool de_novo);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(void *este, int32_t tipo, const uvria_letra *texto);
UVRIA_JOGO(_ZN20CXGSSocialNetworking17LogIntoGooglePlusEv) extern void uvria_CXGSSocialNetworking_LogIntoGooglePlus(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_ZN20CXGSSocialNetworking16LogoutGooglePlusEv) extern void uvria_CXGSSocialNetworking_LogoutGooglePlus(void);
UVRIA_JOGO(_ZN16CSupportDownload14CheckDownloadsEv) extern void uvria_CSupportDownload_CheckDownloads(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_Z19SYS_GetHardwareTypev) extern int uvria_SYS_GetHardwareType(void);
UVRIA_JOGO(_ZN8CContext42UpdateScreenDimenionsFromProfileResolutionEv) extern void uvria_CContext_UpdateScreenDimenionsFromProfileResolution(void);
UVRIA_JOGO(_Z17FE_ReturnToScreenib) extern void uvria_FE_ReturnToScreen(int32_t tela, bool animar);
UVRIA_JOGO(_Z16SNDGEN_SetVolume12eAUDIO_TYPESf) extern void uvria_SNDGEN_SetVolume(int tipo, float volume);
UVRIA_JOGO(_Z24SNDGEN_SetOptionsVolumesv) extern void uvria_SNDGEN_SetOptionsVolumes(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_ZN20CXGSSocialNetworking8LoggedInEi) extern bool uvria_CXGSSocialNetworking_LoggedIn(int32_t rede);

static void opcao(uvria_CFESOptions_15 *este, int32_t i, const int32_t *valores, int32_t total, int32_t *valor)
{
    uvria_CFEMenu_SetOption(este->menu, i, 1, 0, valores, 0, total, valor, 1.0f, 0, 0);
}

static void cria_menu(uvria_CFESOptions_15 *este, int32_t total, const int32_t *itens)
{
    este->menu = uvria_CFEMenu_cria(uvria_novo(sizeof *este->menu, 0, 0), total, itens, 1, total, 1);
}

static void menu_do_jogo(uvria_CFESOptions_15 *este, bool jogador_fixo)
{
    uvria_Ajustes_do_perfil_15 *o = &uvria_MP_cMyProfile.opcoes;
    cria_menu(este, 5, uvria_iSettings);
    opcao(este, 0, uvria_iDifficultyOps, 3, &o->modo_dificuldade);
    opcao(este, 1, uvria_iHalfLengthOps, 5, &o->duracao);
    if (jogador_fixo) {
        opcao(este, 2, uvria_iCameraOpSP, 1, &este->opcao_unica);
        opcao(este, 3, uvria_iPercentOptionsSP, 1, &este->opcao_unica);
    } else {
        opcao(este, 2, uvria_iCameraOps, 4, &o->camera);
        opcao(este, 3, uvria_iPercentOptionsA, 11, &o->zoom);
    }
    opcao(este, 4, uvria_iWeatherOps, 4, &o->clima);
    if (!uvria_CConfig_GetVar(0xaa)) este->menu->opcoes[1].vip = true;
    if (este->em_partida) {
        este->menu->opcoes[0].bloqueada = true;
        este->menu->opcoes[1].bloqueada = true;
        este->menu->opcoes[4].bloqueada = true;
        if (jogador_fixo) {
            este->menu->opcoes[2].bloqueada = true;
            este->menu->opcoes[3].bloqueada = true;
        }
    }
}

static void menu_da_tela(uvria_CFESOptions_15 *este)
{
    uvria_Ajustes_do_perfil_15 *o = &uvria_MP_cMyProfile.opcoes;
    cria_menu(este, 8, uvria_iDisplay);
    opcao(este, 0, uvria_iOnOffOps, 2, &o->placar);
    opcao(este, 1, uvria_iNamesOps, 3, &o->nomes_dos_jogadores);
    opcao(este, 2, uvria_iOnOffOps, 2, &o->desconhecido_2c);
    opcao(este, 3, uvria_iOnOffOps, 2, &o->desconhecido_30);
    opcao(este, 4, uvria_iOnOffOps, 2, &o->desconhecido_40);
    opcao(este, 5, uvria_iOnOffOps, 2, &o->radar);
    opcao(este, 6, uvria_iOnOffOps, 2, &o->replay_chutes);
    opcao(este, 7, uvria_iOnOffOps, 2, &o->replay_faltas);
    if (este->em_partida) {
        este->menu->opcoes[6].bloqueada = true;
        este->menu->opcoes[7].bloqueada = true;
    }
}

/* _ZN11CFESOptions8InitMenuEi @00234818 : no meio da partida, a aba avançada é outra tela
*/
void uvria_CFESOptions_InitMenu(uvria_CFESOptions_15 *este, int32_t aba)
{
    if (aba == ABA_AVANCADO && este->em_partida) {
        uvria_FE_ForwardToScreen(9, 1, 0, 0);
        return;
    }
    if (este->menu) {
        este->menu->peca.vt->destroi_e_apaga(&este->menu->peca);
        este->menu = 0;
    }
    const bool jogador_fixo = este->em_partida && uvria_tGame.controle->jogador_fixo >= 0;
    este->aba = aba;
    switch (aba) {
    case ABA_JOGO: menu_do_jogo(este, jogador_fixo); break;
    case ABA_TELA: menu_da_tela(este); break;
    case ABA_SOM:
        cria_menu(este, 3, uvria_iAudio);
        for (int32_t i = 0; i < 3; ++i) opcao(este, i, uvria_iPercentOptions, 11, &uvria_MP_cMyProfile.opcoes.volumes[i]);
        break;
    case ABA_AVANCADO: uvria_CFESOptions_SetAdvancedOptions(este); break;
    }
    if (este->em_partida) uvria_CFEComponent_SetPosition(&este->menu->peca, 0.0f, 22.0f, 0, 0);
    else {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
        uvria_CFEPanel_NullAllComponents(painel);
        const float w = uvria_CFEComponent_GetDrawW(&painel->peca), w_menu = uvria_CFEComponent_GetDrawW(&este->menu->peca);
        const float h = uvria_CFEComponent_GetDrawH(&painel->peca), h_menu = uvria_CFEComponent_GetDrawH(&este->menu->peca);
        uvria_CFEPanel_AddComponent(painel, este->menu, w * 0.5f - w_menu * 0.5f, h * 0.5f - h_menu * 0.5f, 0, 0, 0);
    }
    este->menu->largura = uvria_CContext_s_fViewportWidth + uvria_CContext_s_fViewportWidth * -0.25f;
}

static const uvria_letra *const LIGA[2] = { u"OFF", u"ON" };
static const uvria_letra *const CAMERAS[4] = { u"SIDELINE", u"GOALTOGOAL", u"TV", u"BALL" };
static const uvria_letra *const PORCENTOS[11] = { u"0%", u"10%", u"20%", u"30%", u"40%", u"50%", u"60%", u"70%", u"80%", u"90%", u"100%" };
static const uvria_letra *const NOMES[3] = { u"OFF", u"UNDER RADAR", u"ABOVE HEAD" };
static const uvria_letra *const IDIOMAS[9] = { u"ENGLISH", u"FRENCH", u"GERMAN", u"ITALIAN", u"SPANISH", u"JAPANESE", u"DUTCH", u"PORTUGUESE", u"KOREAN" };
static const uvria_letra *const DIFICULDADES[3] = { u"Normal", u"Expert", u"Easy" };
static const uvria_letra *const DURACOES[5] = { u"1 min", u"2 mins", u"3 mins", u"4 mins", u"8 mins" };

static void conta(int32_t evento, const uvria_letra *valor)
{
    uvria_FootballAnalytics_LogEvent_valor(evento, 0, valor, uvria_aEvents[evento]);
}

static void conta_liga(int32_t evento, int32_t antes, int32_t agora)
{
    if ((antes != 0) != (agora != 0)) conta(evento, LIGA[agora != 0]);
}

/* _ZN11CFESOptions34LogFlurryEventsGameSettingsChangedEv @00235ad4
*/
void uvria_CFESOptions_LogFlurryEventsGameSettingsChanged(uvria_CFESOptions_15 *este)
{
    const uvria_Ajustes_do_perfil_15 *antes = &este->ajustes, *agora = &uvria_MP_cMyProfile.opcoes;
    if (antes->modo_dificuldade != agora->modo_dificuldade) conta(0, DIFICULDADES[agora->modo_dificuldade]);
    /* defeito da original: compara a duração antiga com a dificuldade nova */
    if (antes->duracao != agora->modo_dificuldade) conta(1, DURACOES[agora->duracao]);
    if (antes->idioma != agora->idioma) conta(2, IDIOMAS[agora->idioma]);
    conta_liga(3, antes->replay_chutes, agora->replay_chutes);
    conta_liga(4, antes->replay_faltas, agora->replay_faltas);
    conta_liga(5, antes->radar, agora->radar);
    /* defeito da original: os três valores dos nomes viram dois, e o evento 7 conta a opção do 6 */
    if ((antes->nomes_dos_jogadores != 0) != (agora->nomes_dos_jogadores != 0)) conta(6, NOMES[agora->nomes_dos_jogadores != 0]);
    if ((antes->desconhecido_2c != 0) != (agora->desconhecido_2c != 0)) conta(7, NOMES[agora->nomes_dos_jogadores != 0]);
    conta_liga(8, antes->desconhecido_30, agora->desconhecido_30);
    conta_liga(9, antes->placar, agora->placar);
    if (antes->camera != agora->camera) conta(10, CAMERAS[agora->camera]);
    if (antes->zoom != agora->zoom) conta(11, PORCENTOS[agora->zoom]);
    conta_liga(12, antes->desconhecido_40, agora->desconhecido_40);
    for (int32_t i = 0; i < 3; ++i) {
        uvria_letra texto[16];
        if (antes->volumes[i] == agora->volumes[i]) continue;
        uvria_xsprintf_c(texto, "%d%%", agora->volumes[i] * 10);
        conta(13 + i, texto);
    }
}

/* versão do jogo, aparelho e banco de dados; com o número do aparelho, dá para copiar */
static void mostra_informacoes(void)
{
    uvria_letra aparelho[256] = { 0 }, modelo[128], mensagem[512], botoes[2][256];
    const bool tem_numero = uvria_CXGSDevice_GetDeviceID(uvria_texto_clipboard_opcoes, 64, 0) == 1;
    uvria_JNI_das_opcoes_15 *jni = uvria_AndroidApp_GetJNI();
    void *classe = uvria_AndroidApp_FindJavaClass("DeviceManager");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "GetDeviceTypeAndOS", "()Ljava/lang/String;");
    void *texto = uvria__JNIEnv_CallStaticObjectMethod(jni, classe, metodo);
    const char *letras = jni->vt->GetStringUTFChars(jni, texto, 0);
    jni->vt->DeleteLocalRef(jni, classe);
    uvria_UTF8ToUnicode(modelo, letras, 128);
    uvria_xsnprintf(aparelho, 256, u"\nDevice: %s", modelo);
    const int32_t dados = uvria_CDataBase_GetFileVersion(3, 0);
    if (tem_numero) {
        uvria_xsnprintf(mensagem, 512, u"FTS 15 Version: %i\nDevice ID: %s\nData Version:%i%s", VERSAO_DO_JOGO, uvria_texto_clipboard_opcoes, dados, aparelho);
        uvria_xsnprintf(botoes[0], 256, u"%s", uvria_FTSstring(0xa16));
        uvria_xsnprintf(botoes[1], 256, u"%s", uvria_FTSstring(0xe6));
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESOptions_InformationCB, 0, 2, uvria_FTSstring(0x505), mensagem, 1, botoes[0], 2, 256, 0);
    } else {
        uvria_xsnprintf(mensagem, 512, u"FTS 15 Version: %i\nData Version:%i%s", VERSAO_DO_JOGO, dados, aparelho);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, uvria_FTSstring(0x505), mensagem, 0, 0, 0, 128, 0);
    }
    uvria_CSupportDownload_DownloadSupport();
}

static void acompanha_avancado(uvria_CFESOptions_15 *este)
{
    switch (este->menu->selecao) {
    case 0:
        uvria_CTextDatabase_UnloadLanguageText();
        uvria_CTextDatabase_LoadLanguageText(uvria_MP_cMyProfile.opcoes.idioma, 0);
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda, 1, uvria_FTSstring(0x34));
        uvria_CFEHelpTextManager_UpdateText(este->tela.tela.ajuda, 6, uvria_FTSstring(0x3d5));
        uvria_MC_bManagerModeFixtureSet = false;
        break;
    case 1:
        if (uvria_MP_cMyProfile.opcoes.google_plus) {
            uvria_CXGSSocialNetworking_LogIntoGooglePlus();
            uvria_FootballAnalytics_LogEvent(0x72, 0);
        } else uvria_CXGSSocialNetworking_LogoutGooglePlus();
        break;
    case 3: mostra_informacoes(); break;
    }
}

/* _ZN11CFESOptions7ProcessEv @002354c8
*/
void uvria_CFESOptions_Process(uvria_CFESOptions_15 *este)
{
    uvria_CSupportDownload_CheckDownloads();
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_XNET_bAreLinked && !uvria_IGM_MPPauseUpdateLink()) uvria_FE_BackToScreen(1, 0, 1);
    if (este->abas->peca.vt->Process(&este->abas->peca)) uvria_CFESOptions_InitMenu(este, este->abas->apertada);

    const int32_t ajuda = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (ajuda == 6) {
        const uvria_letra *titulo = uvria_FTSstring(0x149);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, titulo, uvria_FTSstring(0x312), 0, 0, 0, 128, 0);
    } else if (ajuda == 1) {
        if (!uvria_XNET_bAreLinked) uvria_CFESOptions_LogFlurryEventsGameSettingsChanged(este);
        if (este->ajustes.modo_dificuldade != uvria_MP_cMyProfile.opcoes.modo_dificuldade) uvria_CProfileGameSettings_UpdateDynamicDifficulty(&uvria_MP_cMyProfile.opcoes, 0);
        if (uvria_SYS_GetHardwareType() == 0x14) uvria_CContext_UpdateScreenDimenionsFromProfileResolution();
        if (uvria_XNET_bAreLinked && !uvria_tGame.em_partida) uvria_FE_ReturnToScreen(0x22, 1);
        else uvria_FE_BackToScreen(1, 0, 1);
        return;
    }

    if (este->aba == ABA_SOM) {
        uvria_SNDGEN_SetVolume(2, 0.0f);
        este->menu->peca.vt->Process(&este->menu->peca);
        uvria_SNDGEN_SetVolume(2, (float)uvria_MP_cMyProfile.opcoes.volumes[0] * 0.1f);
    } else este->menu->peca.vt->Process(&este->menu->peca);
    if (este->aba == ABA_AVANCADO) acompanha_avancado(este);
    else if (este->aba == ABA_SOM && este->menu->selecao >= 0 && este->menu->selecao <= 2) {
        uvria_SNDGEN_SetOptionsVolumes();
        if (este->menu->selecao && uvria_MP_cMyProfile.opcoes.volumes[0] == 10) uvria_SNDGEN_SetOptionsVolumes();
        uvria_SNDFE_PlaySFX(1, 1.0f);
    }
    uvria_MP_cMyProfile.opcoes.google_plus = uvria_CXGSSocialNetworking_LoggedIn(8) == 1;
}
