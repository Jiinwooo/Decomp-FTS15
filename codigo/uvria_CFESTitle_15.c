/* Tela de título: carga em etapas, avisos do Android e o download dos dados. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_FTS2D.h"
#include "uvria_CMyProfile_15.h"

enum { MODO_AVISO_LEGAL, MODO_AVISO_LEGAL_2, MODO_TITULO, MODO_DOWNLOAD };
enum { ESPERA_DA_REDE = 5000, TECLA_ENTRAR = 0x113 };
typedef struct {
    uvria_CFEPanelScreen tela;
    float tempo;
    float largura_da_tela, largura_legal, escala_legal, desconhecido_fc;
    int32_t desconhecido_100;
    int32_t quadros;
    bool legal_pronto;
    uint8_t etapa;
    uint32_t inicio;
} uvria_CFESTitle_15;
UVRIA_LAYOUT32(uvria_CFESTitle_15, tempo, 0xec);
UVRIA_LAYOUT32(uvria_CFESTitle_15, quadros, 0x104);
UVRIA_LAYOUT32(uvria_CFESTitle_15, etapa, 0x109);
UVRIA_LAYOUT32(uvria_CFESTitle_15, inicio, 0x10c);
typedef struct { int32_t desconhecido_0, etapa, vaga; bool recarrega; } uvria_TCargaTemporada;
typedef struct uvria_JNI_do_titulo_15 uvria_JNI_do_titulo_15;
typedef struct {
    void *antes_de_excluir[23];
    void (*DeleteLocalRef)(uvria_JNI_do_titulo_15 *, void *);
    void *antes_do_metodo[89];
    void *(*GetStaticMethodID)(uvria_JNI_do_titulo_15 *, void *, const char *, const char *);
} uvria_JNI_do_titulo_vt_15;
UVRIA_LAYOUT32(uvria_JNI_do_titulo_vt_15, GetStaticMethodID, 0x1c4);
struct uvria_JNI_do_titulo_15 { const uvria_JNI_do_titulo_vt_15 *vt; };

UVRIA_JOGO(_ZN9CFESTitle8ms_iModeE) extern uint32_t uvria_CFESTitle_ms_iMode;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(FE_bGoToInfoScreen) extern bool uvria_FE_bGoToInfoScreen;
UVRIA_JOGO(s_bKeyStatesPressed) extern uint8_t uvria_s_bKeyStatesPressed[343];
UVRIA_JOGO(dado_006c4de0) extern int32_t uvria_CFESTitle_progresso_antes;
UVRIA_JOGO(dado_006c4de4) extern int32_t uvria_CFESTitle_quadros_parado;
UVRIA_JOGO(dado_0073668c) extern bool uvria_CFESTitle_baixando;
UVRIA_JOGO(dado_00736690) extern int32_t uvria_CFESTitle_retomadas;
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNI_do_titulo_15 *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNI_do_titulo_15 *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN7_JNIEnv23CallStaticBooleanMethodEP7_jclassP10_jmethodIDz) extern bool uvria__JNIEnv_CallStaticBooleanMethod(uvria_JNI_do_titulo_15 *env, void *classe, void *metodo, ...);
UVRIA_JOGO(_ZN7CSeason16GetAsyncLoadInfoEv) extern uvria_TCargaTemporada *uvria_CSeason_GetAsyncLoadInfo(void);
UVRIA_JOGO(func_002458fc) extern bool uvria_CFESTitle_ResumeDownload(int32_t opcao, void *dados);
UVRIA_JOGO(func_00245fac) extern bool uvria__JNIEnv_EncerrarAtividade(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN10CDownloads14LoadConfigFileEv) extern bool uvria_CDownloads_LoadConfigFile(void);
UVRIA_JOGO(_ZN10CDownloads18LoadDailyMatchFileEb) extern bool uvria_CDownloads_LoadDailyMatchFile(bool de_novo);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *nome);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z28XGSMEM_PlatformFreeDiskSpacev) extern int uvria_XGSMEM_PlatformFreeDiskSpace(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_Z24CM_LoadCurrentMatchStateb) extern bool uvria_CM_LoadCurrentMatchState(bool reinicia);
UVRIA_JOGO(_Z19ResumeMatchCallbackiPv) extern int uvria_ResumeMatchCallback(int escolha, void *dados);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int tela, bool anima, void *a, void *b);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN8CContext18CheckNewConfigFileEv) extern bool uvria_CContext_CheckNewConfigFile(void);
UVRIA_JOGO(_ZN10CDownloads16ConfigFileLoadedEv) extern bool uvria_CDownloads_ConfigFileLoaded(void);
UVRIA_JOGO(_ZN10CDownloads15CheckLocalFilesEii) extern bool uvria_CDownloads_CheckLocalFiles(int32_t primeiro, int32_t ultimo);
UVRIA_JOGO(_ZN8CContext21AttemptConfigDownloadEb) extern bool uvria_CContext_AttemptConfigDownload(bool p0);
UVRIA_JOGO(_ZN8CContext18CheckNewDailyMatchEb) extern bool uvria_CContext_CheckNewDailyMatch(bool p0);
UVRIA_JOGO(_ZN10CDownloads20DailyMatchFileLoadedEv) extern bool uvria_CDownloads_DailyMatchFileLoaded(void);
UVRIA_JOGO(_ZN8CContext25AttemptDailyMatchDownloadEb) extern bool uvria_CContext_AttemptDailyMatchDownload(bool p0);
UVRIA_JOGO(_ZN12CFEComponent22UpdateTransitionTimersEfRbS0_) extern void uvria_CFEComponent_UpdateTransitionTimers(float delta, bool *terminou, bool *outro);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_Z22FE_SetBackgroundOffsetff) extern void uvria_FE_SetBackgroundOffset(float x, float y);
UVRIA_JOGO(_Z13Soccer_Init_Av) extern void uvria_Soccer_Init_A(void);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint32_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(_Z13Soccer_Init_Bv) extern void uvria_Soccer_Init_B(void);
UVRIA_JOGO(_Z31ProjectApp_GetExpansionRequiredv) extern uint8_t uvria_ProjectApp_GetExpansionRequired(void);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android23AndroidGetExpansionPathEv) extern const char *uvria_CXGSFileSystem_Android_AndroidGetExpansionPath(void);
UVRIA_JOGO(_Z29Soccer_Init_DownloadDependentv) extern void uvria_Soccer_Init_DownloadDependent(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_ZN12CFEComponent22s_fTransitionDeltaTimeE) extern float uvria_CFEComponent_s_fTransitionDeltaTime;
UVRIA_JOGO(_ZN10CDownloads23ProcessInitialDownloadsEv) extern bool uvria_CDownloads_ProcessInitialDownloads(void);
UVRIA_JOGO(_ZN10CDownloads25InitialiseCustomDownloadsEv) extern void uvria_CDownloads_InitialiseCustomDownloads(void);
UVRIA_JOGO(_ZN10CDownloads15InitManagerModeEv) extern bool uvria_CDownloads_InitManagerMode(void);
UVRIA_JOGO(_ZN10CDownloads21ValidateDailyMatchXMLEv) extern void uvria_CDownloads_ValidateDailyMatchXML(void);
UVRIA_JOGO(_ZN13CMessagesInfo23ProcessHyperLinkTouchesERb) extern uintptr_t uvria_CMessagesInfo_ProcessHyperLinkTouches(void *este, bool *p1);
UVRIA_JOGO(_ZN7CConfig15GetMessagesInfoEv) extern void *uvria_CConfig_GetMessagesInfo(void);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z13FEBU_PanelBoxffffjbjb) extern void uvria_FEBU_PanelBox_coordenadas(float x, float y, float w, float h, uint32_t cor, bool gradiente, uint32_t borda, bool extra);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto, int32_t largura, float escala);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_Z42ProjectApp_GetExpansionDownloadingProgressv) extern int uvria_ProjectApp_GetExpansionDownloadingProgress(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x, float y, const uvria_letra *texto);

static void chama_atividade(uvria_JNI_do_titulo_15 *jni, const char *nome)
{
    void *classe = uvria_AndroidApp_FindJavaClass("MainActivity");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, nome, "()V");
    uvria__JNIEnv_CallStaticVoidMethod(jni, classe, metodo);
    jni->vt->DeleteLocalRef(jni, classe);
}

/* FUN_00255988 @00245988 : resposta à falta de Wi-Fi
*/
bool uvria_CFESTitle_SemWifiCB(int32_t opcao, void *dados)
{
    (void)dados;
    uvria_JNI_do_titulo_15 *jni = uvria_AndroidApp_GetJNI();
    if (jni && opcao == 0) chama_atividade(jni, "AllowCellularDownload");
    else if (jni && opcao == 1) chama_atividade(jni, "TurnOnWifi");
    return false;
}

/* FUN_00254c48 @00244c48 : pergunta se baixa os dados; sem espaço no aparelho, avisa e fecha
*/
bool uvria_CFESTitle_BaixarDadosCB(int32_t opcao, void *dados)
{
    (void)dados;
    uvria_JNI_do_titulo_15 *jni = uvria_AndroidApp_GetJNI();
    if (!jni) return false;
    void *classe = uvria_AndroidApp_FindJavaClass("MainActivity");
    void *metodo = jni->vt->GetStaticMethodID(jni, classe, "CheckSpaceForDownload", "()Z");
    const bool cabe = uvria__JNIEnv_CallStaticBooleanMethod(jni, classe, metodo);
    jni->vt->DeleteLocalRef(jni, classe);
    if (!cabe) uvria_CMessageBoxHandler_NewMessageBox(uvria__JNIEnv_EncerrarAtividade, 0, 0, 0, uvria_FTSstring(0xadd), 1 << uvria_XNET_iLinkNumber, 0, 0, 128, 1);
    else if (opcao == 1) chama_atividade(jni, "BeginDownload");
    else if (opcao == 0) chama_atividade(jni, "TerminateApp");
    return false;
}

/* _ZN9CFESTitle16LowMemoryCheckCBEiPv @00244680 : com menos de 6 MB livres, insiste no aviso; depois retoma a partida guardada ou abre o menu
*/
bool uvria_CFESTitle_LowMemoryCheckCB(int32_t opcao, void *dados)
{
    (void)opcao;
    (void)dados;
    if (uvria_XGSMEM_PlatformFreeDiskSpace() <= 5) {
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESTitle_LowMemoryCheckCB, 0, 0, titulo, uvria_FTSstring(0xa84), 0, 0, 0, 128, 0);
        return false;
    }
    uvria_SNDFE_PlaySFX(6, 1.0f);
    if (uvria_CM_LoadCurrentMatchState(1) == 1) uvria_ResumeMatchCallback(0, 0);
    else uvria_FE_ForwardToScreen(uvria_FE_bGoToInfoScreen ? 0x1c : 1, 1, 0, 0);
    return false;
}

/* aviso com dois botões */
static void pergunta(bool (*resposta)(int32_t, void *), int32_t primeiro, int32_t segundo, int32_t texto)
{
    uvria_letra botoes[2][128], mensagem[256];
    uvria_xsnprintf(botoes[0], 128, u"%s", uvria_FTSstring(primeiro));
    uvria_xsnprintf(botoes[1], 128, u"%s", uvria_FTSstring(segundo));
    uvria_xsnprintf(mensagem, 256, u"%s", uvria_FTSstring(texto));
    uvria_CMessageBoxHandler_NewMessageBox(resposta, 0, 2, uvria_FTSstring(0x93b), mensagem, 1 << uvria_XNET_iLinkNumber, botoes[0], 2, 128, 1);
}

static bool tocou_ou_entrou(void)
{
    return uvria_s_bKeyStatesPressed[TECLA_ENTRAR] || uvria_CFETouchPointer_Released() == 1;
}

/* espera a rede por 5 s; depois usa o que já está no aparelho */
static bool config_pronta(uint32_t passou)
{
    uvria_CContext_CheckNewConfigFile();
    if (uvria_CDownloads_ConfigFileLoaded()) return true;
    if (passou < ESPERA_DA_REDE) return false;
    if (uvria_CDownloads_CheckLocalFiles(0, -1)) return uvria_CDownloads_LoadConfigFile() == 1;
    uvria_CContext_AttemptConfigDownload(1);
    return false;
}

static bool partida_diaria_pronta(uint32_t passou)
{
    uvria_CContext_CheckNewDailyMatch(0);
    if (uvria_CDownloads_DailyMatchFileLoaded()) return true;
    if (passou < ESPERA_DA_REDE) return false;
    if (uvria_CDownloads_CheckLocalFiles(1, -1)) return uvria_CDownloads_LoadDailyMatchFile(0) == 1;
    uvria_CContext_AttemptDailyMatchDownload(1);
    return false;
}

static void aviso_legal(uvria_CFESTitle_15 *este)
{
    bool ignorado;
    float x, y;
    if (este->quadros == 1) {
        este->legal_pronto = true;
        uvria_CFEComponent_UpdateTransitionTimers(0.0f, &ignorado, &ignorado);
        este->tempo = 0.0f;
    }
    ++este->quadros;
    if (tocou_ou_entrou()) {
        uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
        if (y > uvria_CContext_s_fViewportHeight - 60.0f) uvria_CFESTitle_ms_iMode = MODO_AVISO_LEGAL_2;
        else {
            uvria_SNDFE_PlaySFX(4, 1.0f);
            uvria_CFESTitle_ms_iMode = MODO_TITULO;
        }
        este->largura_legal = uvria_CContext_s_fViewportWidth - 20.0f;
    }
    if (este->quadros > 90 && este->tempo > 5.0f) {
        uvria_SNDFE_PlaySFX(4, 1.0f);
        uvria_CFESTitle_ms_iMode = MODO_TITULO;
    }
}

/* _ZN9CFESTitle7ProcessEv @00244770 : as três primeiras chamadas carregam o jogo; as outras esperam os arquivos e o toque

 * ignora=uvria_CFESTitle_LowMemoryCheckCB.opcao,uvria_CFESTitle_LowMemoryCheckCB.dados */
void uvria_CFESTitle_Process(uvria_CFESTitle_15 *este)
{
    if (este->etapa == 0) {
        uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
        este->largura_da_tela = uvria_CContext_s_fViewportWidth;
        este->largura_legal = uvria_CContext_s_fViewportWidth - 20.0f;
        este->escala_legal = 1.0f;
        este->desconhecido_fc = 0.58f;
        uvria_FE_SetBackgroundOffset(11.0f, 125.0f);
        uvria_Soccer_Init_A();
        ++este->etapa;
        return;
    }
    if (este->etapa == 1) {
        este->inicio = (uint32_t)uvria_SYSCORE_GetTick();
        uvria_Soccer_Init_B();
        ++este->etapa;
        return;
    }
    if (este->etapa == 2) {
        if (uvria_ProjectApp_GetExpansionRequired() == 1 && !uvria_CXGSFileSystem_Android_AndroidGetExpansionPath()) {
            pergunta(uvria_CFESTitle_BaixarDadosCB, 0x11f, 0xe6, 0xada);
            uvria_CFESTitle_ms_iMode = MODO_DOWNLOAD;
        } else uvria_Soccer_Init_DownloadDependent();
        ++este->etapa;
    }

    const uint32_t passou = (uint32_t)uvria_SYSCORE_GetTick() - este->inicio;
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESTitle_ms_iMode == MODO_DOWNLOAD) return;
    este->tempo = uvria_CFEComponent_s_fTransitionDeltaTime + este->tempo;
    if (!config_pronta(passou) || !partida_diaria_pronta(passou)) return;
    if (uvria_CDownloads_ProcessInitialDownloads() != 1) return;
    uvria_CDownloads_InitialiseCustomDownloads();
    if (uvria_CDownloads_InitManagerMode() != 1) return;
    const uvria_TCargaTemporada *carga = uvria_CSeason_GetAsyncLoadInfo();
    if (carga && carga->etapa == 1) return;
    uvria_CDownloads_ValidateDailyMatchXML();

    if (uvria_CFESTitle_ms_iMode == MODO_AVISO_LEGAL_2) {
        if (!tocou_ou_entrou()) return;
        uvria_CFESTitle_ms_iMode = MODO_TITULO;
        este->tempo = 0.0f;
    } else if (uvria_CFESTitle_ms_iMode == MODO_AVISO_LEGAL) aviso_legal(este);
    else {
        bool abriu;
        if (uvria_CMessagesInfo_ProcessHyperLinkTouches(uvria_CConfig_GetMessagesInfo(), &abriu) || abriu) return;
        if (uvria_CFETouchPointer_Released() || uvria_s_bKeyStatesPressed[TECLA_ENTRAR]) uvria_CFESTitle_LowMemoryCheckCB(0, 0);
    }
}

static void texto_da_tela(int32_t id, uvria_letra *texto)
{
    uvria_xsnprintf(texto, 256, u"%s", uvria_FTSstring(id));
    uvria_FESU_Capitalize(texto, texto, 256);
}

static void avisa_do_download(int32_t texto)
{
    const uvria_letra *titulo = uvria_FTSstring(0x93b);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESTitle_ResumeDownload, 0, 0, titulo, uvria_FTSstring(texto), 1 << uvria_XNET_iLinkNumber, 0, 0, 128, 1);
    uvria_CFESTitle_progresso_antes = -10;
}

/* o download parou: progresso negativo é o motivo */
static void trata_parada(int32_t motivo)
{
    uvria_CFESTitle_quadros_parado = 0;
    if (uvria_CFESTitle_progresso_antes == motivo) return;
    uvria_CFESTitle_progresso_antes = motivo;
    switch (motivo) {
    case -4: pergunta(uvria_CFESTitle_SemWifiCB, 0xb1a, 0xb1b, 0xadb); break;
    case -3: avisa_do_download(0xb20); break;
    case -2: avisa_do_download(0xb1e); break;
    case -1:
        if (uvria_CFESTitle_retomadas <= 1 && uvria_CFESTitle_baixando) {
            ++uvria_CFESTitle_retomadas;
            uvria_JNI_do_titulo_15 *jni = uvria_AndroidApp_GetJNI();
            if (jni) chama_atividade(jni, "ResumeDownload");
            uvria_CFESTitle_progresso_antes = -10;
        } else avisa_do_download(0xadc);
        break;
    }
}

/* _ZN9CFESTitle18RenderDataDownloadEv @002451ac
*/
void uvria_CFESTitle_RenderDataDownload(void)
{
    const float w = uvria_CContext_s_fViewportWidth, h = uvria_CContext_s_fViewportHeight;
    const uint32_t branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, 1.0f);
    const float topo = (h - 108.0f) * 0.5f - 20.0f;
    uvria_FEBU_PanelBox_coordenadas(-8.0f, topo, w * 3.0f / 5.0f + 8.0f, 108.0f, branco, 0, 15, 1);
    const float x_direita = uvria_CContext_s_fViewportWidth - uvria_CContext_s_fViewportWidth / 10.0f;
    uvria_FEBU_PanelBox_coordenadas(x_direita, topo, uvria_CContext_s_fViewportWidth / 10.0f + 8.0f, 108.0f, branco, 0, 15, 1);
    uvria_Imagem_2d logo;
    uvria_FETU_GetImage(&logo, "PKG:/Data/FE/fts_logo.png", 0, -1, 0, 0);
    uvria_FTS2D_DrawTexScaleCol_imagem(&logo, uvria_CContext_s_fViewportWidth * 3.0f / 10.0f - (float)(logo.meia_largura / 2),
        (uvria_CContext_s_fViewportHeight - (float)logo.meia_altura) * 0.5f - 20.0f, (float)logo.meia_largura, (float)logo.meia_altura, branco);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(1.0f, -1.0f);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_letra texto[256];
    texto_da_tela(0xb1d, texto);
    const float x_esquerda = uvria_CContext_s_fViewportWidth * 3.0f / 5.0f + 8.0f - 8.0f, entre = x_direita - x_esquerda;
    uvria_FESU_SetFontScaleForWidth(texto, (int32_t)(entre - 2.0f), -1.0f);
    const float topo_2 = (uvria_CContext_s_fViewportHeight - 108.0f) * 0.5f - 20.0f;
    uvria_XGSFont_PrintfUnicode(x_esquerda + entre * 0.5f, topo_2 + 54.0f - 10.0f, u"%s", texto);
    uvria_FESU_SetFontScale(1.0f, -1.0f);
    texto_da_tela(0xb1c, texto);
    const float embaixo = topo_2 + 108.0f;
    uvria_XGSFont_PrintfUnicode(uvria_CContext_s_fViewportWidth * 0.5f, embaixo + 10.0f, u"%s", texto);
    if (uvria_CMessageBoxHandler_GetActive()) return;

    const int32_t progresso = uvria_ProjectApp_GetExpansionDownloadingProgress();
    if (progresso >= 0) {
        const float y = embaixo + 40.0f;
        const uint32_t fundo = uvria_XGSColour_AddPercentileAlpha(0xff000080, 1.0f);
        uvria_FEBU_PanelBox_coordenadas(uvria_CContext_s_fViewportWidth * 0.5f - 125.0f, y, 250.0f, 18.0f, fundo, 0, 15, 1);
        const float feito = (float)uvria_ProjectApp_GetExpansionDownloadingProgress();
        const uint32_t barra = uvria_XGSColour_AddPercentileAlpha(0xffdcdcdc, 1.0f);
        uvria_FEBU_PanelBox_coordenadas(uvria_CContext_s_fViewportWidth * 0.5f - 125.0f + 2.0f, y + 1.0f, feito * 248.0f / 100.0f, 16.0f, barra, 0, 15, 1);
        uvria_xsprintf_c(texto, "%d%%", uvria_ProjectApp_GetExpansionDownloadingProgress());
        uvria_FESU_SetFontScale(0.8f, -1.0f);
        uvria_XGSFont_PrintUnicode(uvria_CContext_s_fViewportWidth * 0.5f, y + 1.0f, texto);
        uvria_CFESTitle_progresso_antes = progresso;
        uvria_CFESTitle_baixando = true;
        uvria_CFESTitle_retomadas = 0;
    } else if (uvria_CFESTitle_quadros_parado++ >= 59) trata_parada(progresso);
    if (uvria_CXGSFileSystem_Android_AndroidGetExpansionPath()) {
        uvria_Soccer_Init_DownloadDependent();
        uvria_CFESTitle_ms_iMode = MODO_AVISO_LEGAL;
    }
}
