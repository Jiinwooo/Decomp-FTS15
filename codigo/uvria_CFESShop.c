/* Tela da loja e avisos de resultado de compra. */
#include "uvria_CFESShop.h"

typedef struct {
    uint8_t desconhecido_0[0x10];
    int32_t oferta;
} uvria_CMyProfile_loja;
UVRIA_LAYOUT32(uvria_CMyProfile_loja, oferta, 0x10);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile_loja uvria_MP_cMyProfile;
typedef struct {
    uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];
    int32_t estado;
} uvria_CContext_CFESShop;
UVRIA_LAYOUT32(uvria_CContext_CFESShop, estado, 0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_CFESShop *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZTV8CFESShop) extern const void *const uvria_vt_CFESShop[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(
    bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo,
    const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN8CFESShop15ms_bCoinOfferOnE) extern bool uvria_CFESShop_ms_bCoinOfferOn;
UVRIA_JOGO(_ZN8CFESShop8InitMenuEv) extern void uvria_CFESShop_InitMenu(uvria_CFESShop *este);
UVRIA_JOGO(_ZN8CFESShop8FreeMenuEv) extern void uvria_CFESShop_FreeMenu(uvria_CFESShop *este);
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_ZN8CFESShop16ValidationResultE17ESKCallBackResulti) extern void uvria_CFESShop_ValidationResult(int32_t resultado, int32_t produto);

typedef struct {
    uint8_t desconhecido_0[0x304];
    uvria_letra preco[128];
} uvria_Pacote_loja;
UVRIA_LAYOUT32(uvria_Pacote_loja, preco, 0x304);
UVRIA_TAMANHO32(uvria_Pacote_loja, 0x404);

typedef struct {
    uint8_t desconhecido_0[0x24];
    uvria_letra preco[16];
} uvria_Produto_loja;
UVRIA_LAYOUT32(uvria_Produto_loja, preco, 0x24);
UVRIA_TAMANHO32(uvria_Produto_loja, 0x44);

typedef struct {
    bool solicitados;
    bool aguardando;
    bool cancelada;
} uvria_Requisicao_loja;
UVRIA_LAYOUT32(uvria_Requisicao_loja, solicitados, 0);
UVRIA_LAYOUT32(uvria_Requisicao_loja, aguardando, 1);
UVRIA_LAYOUT32(uvria_Requisicao_loja, cancelada, 2);

UVRIA_JOGO(dado_00734660) extern uvria_Pacote_loja uvria_pacotes_loja[8];
UVRIA_JOGO(dado_00736680) extern uvria_Requisicao_loja uvria_requisicao_loja;
UVRIA_JOGO(_Z20GPIAP_GetProductInfoi) extern const uvria_Produto_loja *uvria_GPIAP_GetProductInfo(int32_t pacote);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);

/* _ZN8CFESShopC1Ev @00241cac */
uvria_CFESShop *uvria_CFESShop_cria(uvria_CFESShop *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESShop + 2);
    este->menu = NULL;
    return este;
}

/* _ZN8CFESShop4InitEPvS0_ @00241ce0
*/
void uvria_CFESShop_Init(uvria_CFESShop *este, void *dados, void *extra)
{
    (void)dados;
    (void)extra;
    uvria_CXGSBannerAds_RemoveBanner();
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 3, 4, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 12, 4, 1.0f);
    este->total = 8;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x641, -1);
    uvria_CFESShop_ms_bCoinOfferOn = uvria_MP_cMyProfile.oferta != 1;
    uvria_CFESShop_InitMenu(este);
}

/* _ZN8CFESShop12GetItemPriceE11eDLCPackagePw @002426e4 : defeito da original: os preços são usados como formato, e a primeira cópia só vai para a pilha.
*/
void uvria_CFESShop_GetItemPrice(int32_t pacote, uvria_letra *destino)
{
    uvria_letra preco[128];
    uvria_xsprintf(preco, uvria_pacotes_loja[pacote].preco);
    const uvria_Produto_loja *produto = uvria_GPIAP_GetProductInfo(pacote);
    if (destino && produto) uvria_xsprintf(destino, produto->preco);
}

/* _ZN8CFESShop12InitHelpTextEv @00242748 */
void uvria_CFESShop_InitHelpText(uvria_CFESShop *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 23, NULL, -1);
}

/* _ZN8CFESShop4ExitEv @0024279c */
void uvria_CFESShop_Exit(uvria_CFESShop *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_CFESShop_FreeMenu(este);
    uvria_FE_bRewardedVideoTriggered = false;
}

/* _ZN8CFESShop18BuyProductCallbackE17ESKCallBackResulti @00242ef0
*/
void uvria_CFESShop_BuyProductCallback(int32_t resultado, int32_t produto)
{
    uvria_CFELoadingDialog_TriggerShutdown();
    if (resultado == 2) return;
    if (resultado == 1) {
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        const uvria_letra *aviso = uvria_FTSstring(0x4b1);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, aviso, 0, NULL, 0, 128, false);
    } else {
        uvria_CFESShop_ValidationResult(0, produto);
    }
}

/* _ZN8CFESShop22ProductRequestDialogCBEv @00243920 */
void uvria_CFESShop_ProductRequestDialogCB(void)
{

}

/* _ZN8CFESShop29CancelProductsRequestCallbackEv @002438f4 */
void uvria_CFESShop_CancelProductsRequestCallback(void)
{
    uvria_requisicao_loja.cancelada = true;
    uvria_requisicao_loja.aguardando = false;
}

/* _ZN8CFESShop20HaveRequestedProdutsEv @00243dc4 */
bool uvria_CFESShop_HaveRequestedProduts(void)
{
    return uvria_requisicao_loja.solicitados;
}

/* _ZN8CFESShopD0Ev @00243de0 */
void uvria_CFESShop_destroi_e_apaga(uvria_CFESShop *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN8CFESShop12IsFullscreenEv @00243df0 */
bool uvria_CFESShop_IsFullscreen(uvria_CFESShop *este)
{
    (void)este;
    return true;
}
