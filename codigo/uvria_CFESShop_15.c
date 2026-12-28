/* Loja: conexão com o catálogo, montagem dos pacotes e andamento da tela. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_CMyProfile_15.h"
#include "uvria_CXGSMusicPlayer.h"

enum { PACOTES = 8, PACOTE_DO_VIDEO = 7, TELA_DA_LOJA = 0x28 };
enum { CONEXAO_PARADA, CONEXAO_PEDINDO, CONEXAO_PRONTA };
typedef struct { bool solicitados, aguardando, cancelada; } uvria_Requisicao_loja;
typedef struct { uvria_letra letras[256]; } uvria_Texto_da_loja_15;
typedef struct { uvria_Texto_da_loja_15 *itens[PACOTES]; } uvria_Textos_da_loja_15;
typedef struct { uvria_CFEPanel_15 *itens[PACOTES]; } uvria_Paineis_da_loja_15;
typedef struct { char letras[1]; } uvria_Caractere_da_loja_15;
typedef struct { int32_t produto; uint8_t desconhecido_4[0x400]; } uvria_Pacote_da_loja_15;
UVRIA_TAMANHO_FIXO(uvria_Pacote_da_loja_15, 0x404);
typedef struct { uint8_t desconhecido_0[0x24]; uvria_letra preco[16]; } uvria_Produto_loja;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEPanelMenu_15 *menu;
    uint8_t desconhecido_f0[4];
    uvria_Textos_da_loja_15 *fichas, *precos, *descontos, *descricoes;
    int32_t total;                      /* sempre 8 */
    int32_t espera_musica;
} uvria_CFESShop_15;
UVRIA_LAYOUT32(uvria_CFESShop_15, menu, 0xec);
UVRIA_LAYOUT32(uvria_CFESShop_15, fichas, 0xf4);
UVRIA_LAYOUT32(uvria_CFESShop_15, espera_musica, 0x108);
typedef struct { bool iniciado; uvria_CFEScreen *telas[16]; int32_t desconhecido_44[18], total; } uvria_Contexto_da_loja_15;
UVRIA_LAYOUT32(uvria_Contexto_da_loja_15, total, 0x8c);
typedef void (*uvria_Depois_do_catalogo_15)(void);

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(dado_00736680) extern uvria_Requisicao_loja uvria_requisicao_loja;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_da_loja_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CFESShop20s_fpProductsCallbackE) extern uvria_Depois_do_catalogo_15 uvria_CFESShop_s_fpProductsCallback;
UVRIA_JOGO(_ZN8CFESShop19ms_eConnectingStateE) extern int32_t uvria_CFESShop_ms_eConnectingState;
UVRIA_JOGO(_ZN8CFESShop22ms_eConnectingCBResultE) extern int32_t uvria_CFESShop_ms_eConnectingCBResult;
UVRIA_JOGO(_ZN8CFESShop15ms_bCoinOfferOnE) extern bool uvria_CFESShop_ms_bCoinOfferOn;
UVRIA_JOGO(_ZN8CFESShop13ms_bSetupMenuE) extern bool uvria_CFESShop_ms_bSetupMenu;
UVRIA_JOGO(_ZN8CFESShop15s_iSelectedItemE) extern int32_t uvria_CFESShop_s_iSelectedItem;
UVRIA_JOGO(sProductIDs) extern const char *uvria_sProductIDs[PACOTES];
UVRIA_JOGO(SNDFE_Music_pSource) extern uvria_CXGSMusicPlayer *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(FE_bRewardedVideoAwardTicket) extern bool uvria_FE_bRewardedVideoAwardTicket;
UVRIA_JOGO(_ZN16CFELoadingDialog17SetCancelCallbackEPFvvE) extern void uvria_CFELoadingDialog_SetCancelCallback(uvria_Depois_do_catalogo_15 acao);
UVRIA_JOGO(_ZN16CFELoadingDialog19SetShutdownCallbackEPFvvE) extern void uvria_CFELoadingDialog_SetShutdownCallback(uvria_Depois_do_catalogo_15 acao);
UVRIA_JOGO(_ZN8CFESShop29CancelProductsRequestCallbackEv) extern void uvria_CFESShop_CancelProductsRequestCallback(void);
UVRIA_JOGO(_ZN8CFESShop22ProductRequestDialogCBEv) extern void uvria_CFESShop_ProductRequestDialogCB(void);
UVRIA_JOGO(_ZN8CFESShop8FreeMenuEv) extern void uvria_CFESShop_FreeMenu(uvria_CFESShop_15 *este);
UVRIA_JOGO(_ZN8CFESShop16RestorePurchasesEb) extern void uvria_CFESShop_RestorePurchases(uvria_CFESShop_15 *este, bool mostrar);
UVRIA_JOGO(dado_00734660) extern uvria_Pacote_da_loja_15 uvria_pacotes_loja[PACOTES];
UVRIA_JOGO(dado_00608860) extern const int32_t uvria_rotulos_loja[PACOTES];
UVRIA_JOGO(_Z20GPIAP_GetProductInfoi) extern const uvria_Produto_loja *uvria_GPIAP_GetProductInfo(int32_t pacote);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel_15 *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPPKwiibi) extern uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria_textos(uvria_CFEPanelMenu_15 *este, uvria_CFEPanel_15 **paineis, uvria_Texto_da_loja_15 **textos, int32_t total, int32_t largura, bool selecao_fixa, int32_t destacada);
void uvria_CFESShop_InitMenu(uvria_CFESShop_15 *este);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int tela, bool anima, void *a, void *b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_Z13_GP_GetStatusv) extern int32_t uvria__GP_GetStatus(void);
UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(uint32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, bool a);
UVRIA_JOGO(_Z20GPIAP_GetNumProductsv) extern int32_t uvria_GPIAP_GetNumProducts(void);
UVRIA_JOGO(_Z16GPIAP_AddProductPKci) extern void uvria_GPIAP_AddProduct(const char *p0, int32_t p1);
UVRIA_JOGO(_Z11GPIAP_StartPFv17ESKCallBackResultiE) extern void uvria_GPIAP_Start(void (*p0)(int32_t, int32_t));
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventb) extern void uvria_FootballAnalytics_LogEvent(int32_t evento, bool cronometra);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
UVRIA_JOGO(_ZN8CFESShop10BuyProductEi) extern void uvria_CFESShop_BuyProduct(int32_t p0);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);
UVRIA_JOGO(_ZN18CXGSRewardedVideos10AdOnScreenEv) extern bool uvria_CXGSRewardedVideos_AdOnScreen(void);
UVRIA_JOGO(_ZN13CXGSBannerAds17IsDisplayingModalEv) extern bool uvria_CXGSBannerAds_IsDisplayingModal(void);
UVRIA_JOGO(_ZN17CXGSInterstitials11IsDisplayedEv) extern bool uvria_CXGSInterstitials_IsDisplayed(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer8GetStateEv) extern int uvria_CXGSMusicPlayer_GetState(void *este);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(void *este);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z7xstrcatPwPKw) extern void uvria_xstrcat(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *saida, const uvria_letra *origem);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int variavel);
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern bool uvria_UnicodeToUTF8(char *destino, const uvria_letra *origem, uint32_t capacidade);
UVRIA_JOGO(_Z29XGSFont_ConvertCurrencySymbolPw) extern void uvria_XGSFont_ConvertCurrencySymbol(uvria_letra *texto);
UVRIA_JOGO(_Z25FESU_GetMoneyCurrencyChari) extern const uvria_letra *uvria_FESU_GetMoneyCurrencyChar(int32_t time);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN12CFEPanelMenu9SetOptionEi12EButtonStylebPiiiS1_fPPKwbb) extern void uvria_CFEPanelMenu_SetOption(void *este, int32_t indice, int32_t estilo, bool flag, int32_t *textos, int32_t inicial, int32_t total, int32_t *valor, float escala, const uvria_letra **alternativas, bool a, bool b);
extern int atoi(const char *);

static void abre_loja(void)
{
    uvria_FE_ForwardToScreen(TELA_DA_LOJA, 1, 0, 0);
}

static void avisa_na_loja(int32_t titulo, int32_t texto)
{
    const uvria_letra *t = uvria_FTSstring(titulo);
    uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, t, uvria_FTSstring(texto), 0, 0, 0, 128, 0);
}

/* _ZN8CFESShop23ProductsRequestCallbackE17ESKCallBackResulti @00243924 : resposta do catálogo; abre a loja, se ela já não está na frente
*/
void uvria_CFESShop_ProductsRequestCallback(int32_t resultado, int32_t produto)
{
    (void)produto;
    uvria_CFELoadingDialog_TriggerShutdown();
    uvria_CFESShop_ms_eConnectingState = CONEXAO_PRONTA;
    uvria_CFESShop_ms_eConnectingCBResult = resultado;
    uvria_requisicao_loja.aguardando = false;
    const int32_t estado = uvria__GP_GetStatus();
    if (estado == 2) {
        uvria_requisicao_loja.solicitados = true;
        uvria_CFESShop_ms_eConnectingState = CONEXAO_PRONTA;
    }
    if (uvria_requisicao_loja.cancelada) return;
    if (estado != 2) {
        avisa_na_loja(0x93b, 0x4b0);
        return;
    }
    uvria_requisicao_loja.solicitados = true;
    if (uvria_CFESShop_s_fpProductsCallback) {
        uvria_CFESShop_s_fpProductsCallback();
        uvria_CFESShop_s_fpProductsCallback = 0;
    } else if (uvria_CContext_ms_pThis->telas[uvria_CContext_ms_pThis->total - 1]->id != TELA_DA_LOJA) abre_loja();
}

/* _ZN8CFESShop7ConnectEPFvvE @00243748
*/
void uvria_CFESShop_Connect(uvria_Depois_do_catalogo_15 depois)
{
    uvria_CFESShop_s_fpProductsCallback = depois;
    uvria_CFESShop_ms_eConnectingState = CONEXAO_PARADA;
    if (uvria_requisicao_loja.solicitados) {
        uvria_CFESShop_ms_eConnectingState = CONEXAO_PRONTA;
        abre_loja();
        return;
    }
    uvria_CFESShop_ms_eConnectingState = CONEXAO_PEDINDO;
    uvria_CFELoadingDialog_Init(0, uvria_FTSstring(0x645), 0, 0);
    uvria_CFELoadingDialog_SetCancelCallback(uvria_CFESShop_CancelProductsRequestCallback);
    uvria_CFELoadingDialog_SetShutdownCallback(uvria_CFESShop_ProductRequestDialogCB);
    uvria_requisicao_loja.aguardando = true;
    if (!uvria_GPIAP_GetNumProducts()) {
        for (int32_t i = 0; i < PACOTES; ++i) uvria_GPIAP_AddProduct(uvria_sProductIDs[i], i != PACOTE_DO_VIDEO);
        uvria_GPIAP_Start(uvria_CFESShop_ProductsRequestCallback);
    } else if (uvria_requisicao_loja.solicitados) return;
    uvria_requisicao_loja.cancelada = false;
}

static void bloqueia_video(uvria_CFESShop_15 *este)
{
    este->menu->opcoes[PACOTE_DO_VIDEO].bloqueada = true;
    este->menu->paineis[PACOTE_DO_VIDEO]->bloqueado = true;
}

static void pede_video(uvria_CFESShop_15 *este)
{
    if (uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 1) != 1) {
        avisa_na_loja(0x93b, 0x701);
        bloqueia_video(este);
        return;
    }
    if (uvria_SNDFE_Music_pSource) {
        uvria_SNDFE_Music_Pause();
        este->espera_musica = 0;
    }
    uvria_FootballAnalytics_LogEvent(0x42, 0);
    uvria_SNDFE_PlaySFX(0x28, 1.0f);
    uvria_FE_bRewardedVideoTriggered = true;
    uvria_FE_bRewardedVideoAwardTicket = false;
    uvria_CContext_DisplayVideoAd(0, 1);
}

/* _ZN8CFESShop7ProcessEv @00242a74
*/
void uvria_CFESShop_Process(uvria_CFESShop_15 *este)
{
    if (uvria_CFESShop_ms_eConnectingState == CONEXAO_PEDINDO) return;
    if (uvria_CFESShop_ms_eConnectingState == CONEXAO_PRONTA) {
        uvria_CFELoadingDialog_TriggerShutdown();
        uvria_CFESShop_ms_eConnectingState = CONEXAO_PARADA;
    }
    if (uvria_CFESShop_ms_bSetupMenu) {
        uvria_CFESShop_ms_bCoinOfferOn = uvria_MP_cMyProfile.tipo_usuario != UVRIA_USUARIO_PAGO;
        uvria_CFESShop_FreeMenu(este);
        uvria_CFESShop_InitMenu(este);
        uvria_CFESShop_ms_bSetupMenu = false;
    }
    if (este->menu->peca.vt->Process(&este->menu->peca)) {
        const uint32_t pacote = (uint32_t)este->menu->apertada;
        if (pacote == PACOTE_DO_VIDEO) pede_video(este);
        else if (pacote < PACOTE_DO_VIDEO) {
            uvria_CFESShop_s_iSelectedItem = este->menu->apertada;
            uvria_CFESShop_BuyProduct(-1);
        }
    }
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case 1:
        uvria_SNDFE_PlaySFX(2, 1.0f);
        uvria_FE_BackToScreen(1, 0, 1);
        break;
    case 6: avisa_na_loja(0x641, 0x648); break;
    case 23: uvria_CFESShop_RestorePurchases(este, true); break;
    }
    if (!uvria_SNDFE_Music_pSource || uvria_CXGSRewardedVideos_AdOnScreen() || uvria_CXGSBannerAds_IsDisplayingModal() || uvria_CXGSInterstitials_IsDisplayed()) return;
    if (uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource) != 2) return;
    if (este->espera_musica >= 10) uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
    else ++este->espera_musica;
}

static uvria_Textos_da_loja_15 *lista_vazia(const uvria_CFESShop_15 *este)
{
    uvria_Textos_da_loja_15 *lista = uvria_novo_vetor((uint32_t)este->total * sizeof lista->itens[0], 0, 0);
    memset(lista, 0, (uint32_t)este->total * sizeof lista->itens[0]);
    return lista;
}

/* põe uma vírgula antes das cinco últimas letras do texto, como a original faz */
static void poe_virgula(uvria_letra *texto)
{
    const int32_t n = uvria_xstrlen(texto);
    if (n < 6) return;
    uvria_letra comeco[256] = { 0 }, junto[256] = { 0 };
    uvria_xstrlcpy(comeco, texto, (uint32_t)n - 4);
    uvria_xsprintf_c(junto, "%s,", comeco);
    uvria_xstrcat(junto, &texto[n - 5]);
    memset(texto, 0, 512);
    uvria_xstrcpy(texto, junto);
}

/* o primeiro número do preço da loja, com os dois algarismos depois do ponto ou da vírgula; -1 = não achou */
static float valor_do_preco(const char *preco)
{
    int32_t inicio = -1, fim = -1;
    if (preco[0]) for (uint32_t i = 0;;) {
        const char c = preco[i++];
        if (c >= '0' && c <= '9') {
            if (inicio < 0) inicio = (int32_t)i - 1;
        } else if (inicio >= 0 && (c == '.' || c == ',')) {
            fim = (int32_t)i;
            break;
        }
        if (i >= strlen(preco)) break;
    }
    if (inicio < 0 || fim < 0) return -1.0f;
    const uint32_t cabe = (uint32_t)(fim - inicio);
    uvria_Caractere_da_loja_15 *inteiro = uvria_novo_vetor(cabe, 0, 0);
    memset(inteiro, 0, cabe);
    memcpy(inteiro->letras, &preco[inicio], cabe - 1);
    const float valor = (float)atoi(inteiro->letras);
    if (inteiro) uvria_apaga_vetor(inteiro);
    const char centavos[3] = { preco[fim], preco[fim + 1], 0 };
    return (float)atoi(centavos) / 100.0f + valor;
}

/* _ZN8CFESShop8InitMenuEv @00241dc4 : fichas, preço e desconto de cada pacote, comparado com o sétimo
 * falta passar só pela loja com total 0, que o Init nunca cria, e pelo preço vazio
*/
void uvria_CFESShop_InitMenu(uvria_CFESShop_15 *este)
{
    int32_t fichas[PACOTES];
    float precos[PACOTES];
    char numero[256];
    este->fichas = uvria_novo_vetor((uint32_t)este->total * sizeof este->fichas->itens[0], 0, 0);
    este->precos = uvria_novo_vetor((uint32_t)este->total * sizeof este->precos->itens[0], 0, 0);
    memset(este->fichas, 0, (uint32_t)este->total * sizeof este->fichas->itens[0]);
    memset(este->precos, 0, (uint32_t)este->total * sizeof este->precos->itens[0]);
    for (int32_t i = 0; i < este->total; ++i) {
        uvria_letra texto[256];
        este->fichas->itens[i] = uvria_novo_vetor(sizeof(uvria_Texto_da_loja_15), 0, 0);
        este->precos->itens[i] = uvria_novo_vetor(sizeof(uvria_Texto_da_loja_15), 0, 0);
        memset(este->fichas->itens[i], 0, sizeof(uvria_Texto_da_loja_15));
        memset(este->precos->itens[i], 0, sizeof(uvria_Texto_da_loja_15));
        if (i == PACOTE_DO_VIDEO) {
            const uvria_letra *formato = uvria_FTSstring(0x759);
            uvria_xsnprintf(texto, 256, formato, uvria_CConfig_GetVar(0x16));
            uvria_xsnprintf(este->precos->itens[i]->letras, 256, u"%s", uvria_FTSstring(0x747));
            uvria_xsnprintf(este->fichas->itens[i]->letras, 256, u"%s", texto);
            continue;
        }
        const uint32_t produto = (uint32_t)uvria_pacotes_loja[i].produto;
        const uvria_letra *formato = uvria_FTSstring(0x759);
        uvria_xsnprintf(texto, 256, formato, uvria_CConfig_GetVar(produto < 7 ? 0xa4 - (int32_t)produto : -1));
        for (uint32_t j = 0; j < (uint32_t)uvria_xstrlen(texto); ++j) if (texto[j] >= '0' && texto[j] <= '9') {
            uvria_UnicodeToUTF8(numero, &texto[j], 256 - j);
            break;
        }
        fichas[i] = atoi(numero);
        poe_virgula(texto);

        uvria_letra *preco = este->precos->itens[i]->letras;
        char preco_simples[33] = { 0 };
        uvria_xstrcpy(preco, uvria_GPIAP_GetProductInfo(i)->preco);
        uvria_XGSFont_ConvertCurrencySymbol(preco);
        uvria_xsnprintf(este->fichas->itens[i]->letras, 256, u"%s - %s", uvria_FTSstring(uvria_rotulos_loja[i]), preco);
        uvria_UnicodeToUTF8(preco_simples, preco, 32);
        precos[i] = valor_do_preco(preco_simples);
        uvria_xsnprintf(este->fichas->itens[i]->letras, 256, u"%s", texto);
        uvria_xsprintf_c(preco, "%s%.2f", uvria_FESU_GetMoneyCurrencyChar(-2), (double)precos[i]);
    }

    este->descontos = lista_vazia(este);
    const float por_ficha = precos[6] / (float)fichas[6];
    for (int32_t i = 0; i < PACOTES; ++i) {
        uvria_Texto_da_loja_15 *texto = uvria_novo_vetor(sizeof *texto, 0, 0);
        if (i == PACOTE_DO_VIDEO) uvria_xsnprintf(texto->letras, 256, u"%s", uvria_FTSstring(0x747));
        else if (i == 6) uvria_xsnprintf(texto->letras, 256, u"%s", uvria_FTSstring(0xacc));
        else uvria_xsnprintf(texto->letras, 256, uvria_FTSstring(0xacb), (int32_t)(100.0f - precos[i] / (float)fichas[i] / por_ficha * 100.0f));
        este->descontos->itens[i] = texto;
    }

    uvria_Paineis_da_loja_15 *paineis = uvria_novo_vetor((uint32_t)este->total * sizeof paineis->itens[0], 0, 0);
    memset(paineis, 0, (uint32_t)este->total * sizeof paineis->itens[0]);
    for (int32_t i = 6; i >= 0; --i) paineis->itens[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, i % 2 * 2, i / 2);
    paineis->itens[PACOTE_DO_VIDEO] = uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 3);
    este->menu = uvria_CFEPanelMenu_cria_textos(uvria_novo(sizeof *este->menu, 0, 0), paineis->itens, este->descontos->itens, este->total, 90, 0, -1);
    for (int32_t i = 0; i < este->menu->total; ++i) uvria_CFEPanelMenu_SetOption(este->menu, i, 0, 0, 0, 0, 0, 0, 1.0f, 0, 0, 0);
    if (!uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 1)) bloqueia_video(este);

    este->descricoes = lista_vazia(este);
    for (int32_t i = 0; i < este->total; ++i) {
        uvria_Texto_da_loja_15 *texto = uvria_novo_vetor(sizeof *texto, 0, 0);
        uvria_xsprintf_c(texto->letras, "%s", este->fichas->itens[i]->letras);
        este->descricoes->itens[i] = texto;
    }
}
