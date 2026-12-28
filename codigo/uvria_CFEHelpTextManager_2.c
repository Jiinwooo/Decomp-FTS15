/* Botões do rodapé: seleção, estado e ciclo de vida. */
#include "uvria_CFEHelpTextManager.h"

typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    uvria_letra texto[256];
    bool inativo;
    uint8_t desconhecido_2a9[0xb];
    bool flag_2b4, flag_2b5;
    uint8_t desconhecido_2b6[6];
} uvria_Botao_ajuda_2;
UVRIA_LAYOUT32(uvria_Botao_ajuda_2, tipo, 0xa4);
UVRIA_LAYOUT32(uvria_Botao_ajuda_2, inativo, 0x2a8);
UVRIA_TAMANHO32(uvria_Botao_ajuda_2, 0x2bc);
typedef struct {
    uvria_Botao_ajuda_2 *botoes[8];
    bool ligado, desenha_fundo, tela_superior;
    uint8_t desconhecido_23[5];
    uint8_t desconhecido_28[32];
    int32_t desvio_anuncio;
} uvria_CFEHelpTextManager_2;

/* _ZN18CFEHelpTextManager9SetActiveEib @001eaadc
*/
void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager_2 *este, int32_t tipo, bool ativo)
{
    for (int i=0; i<(int)(sizeof este->botoes / sizeof *este->botoes); ++i)
        if (este->botoes[i] && este->botoes[i]->tipo == tipo)
            este->botoes[i]->inativo = !ativo;
}

/* _ZN18CFEHelpTextManager9GetActiveEi @001eaba4
*/
bool uvria_CFEHelpTextManager_GetActive(uvria_CFEHelpTextManager_2 *este, int32_t tipo)
{
    for (int i=0; i<(int)(sizeof este->botoes / sizeof *este->botoes); ++i)
        if (este->botoes[i] && este->botoes[i]->tipo == tipo)
            return !este->botoes[i]->inativo;
    return false;
}

/* _ZN18CFEHelpTextManager22GetButtonArrayLocationE15EHelpTextButton @001e991c
*/
int32_t uvria_CFEHelpTextManager_GetButtonArrayLocation(uvria_CFEHelpTextManager_2 *este, int32_t tipo)
{
    for (int i=0; i<(int)(sizeof este->botoes / sizeof *este->botoes); ++i)
        if (este->botoes[i] && este->botoes[i]->tipo == tipo) return i;
    return -1;
}

/* _ZN18CFEHelpTextManager8ShutDownEv @001e9600 */
void uvria_CFEHelpTextManager_ShutDown(uvria_CFEHelpTextManager_2 *este)
{
    for (int i=0; i<(int)(sizeof este->botoes / sizeof *este->botoes); ++i) {
        uvria_Botao_ajuda_2 *botao = este->botoes[i];
        if (!botao) continue;
        botao->peca.vt->destroi_e_apaga(&botao->peca);
        este->botoes[i] = NULL;
    }
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZTV11CFEHelpText) extern const void *const uvria_vt_CFEHelpText[];
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *este, float largura, float altura);
UVRIA_JOGO(_ZN11CFEHelpText4InitE15EHelpTextButtonPKwiii) extern void uvria_CFEHelpText_Init(uvria_Botao_ajuda_2 *este, int32_t tipo, const uvria_letra *texto, int32_t indice, int32_t opcao, int32_t desvio);

/* _ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi @001e970c

 */
void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager_2 *este, int32_t tipo, const uvria_letra *texto, int32_t opcao)
{
    (void)opcao;
    int livre = -1;
    for (int i=0; i<(int)(sizeof este->botoes / sizeof *este->botoes); ++i) {
        if (!este->botoes[i]) {
            if (livre < 0) livre = i;
        } else if (este->botoes[i]->tipo == tipo) {
            este->botoes[i]->inativo = false;
            return;
        }
    }
    uvria_Botao_ajuda_2 *botao;
    int indice = livre;
    if (livre >= 0) {
        botao = uvria_novo(sizeof *botao, 0, 0);
        uvria_CFEComponent_cria(&botao->peca);
        botao->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFEHelpText + 2);
        memset(botao->texto, 0, sizeof botao->texto);
        botao->tipo = -1;
        uvria_CFEComponent_SetPosition(&botao->peca, 0, 0, 0, NULL);
        uvria_CFEComponent_SetDrawDimensions(&botao->peca, 0, 0);
        uvria_CFEComponent_SetTouchDimensions(&botao->peca, 0, 0);
        botao->inativo = true;
        botao->flag_2b4 = botao->flag_2b5 = false;
        este->botoes[livre] = botao;
    } else {
        indice = 7;
        botao = este->botoes[7];
    }
    uvria_CFEHelpText_Init(botao, tipo, texto, indice, 0, este->desvio_anuncio);
}

/* Os serviços continuam responsáveis pelas verificações e pelas transações.
 * O callback só encaminha as opções da interface. */
typedef struct uvria_CMessageBox uvria_CMessageBox;
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern int32_t uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t tipo, int32_t zona);
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(_ZN18CFEHelpTextManager19ms_iVideoFrameCountE) extern int32_t uvria_CFEHelpTextManager_ms_iVideoFrameCount;
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(FE_bRewardedVideoTriggered) extern bool uvria_FE_bRewardedVideoTriggered;
UVRIA_JOGO(FE_bRewardedVideoAwardTicket) extern bool uvria_FE_bRewardedVideoAwardTicket;
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
UVRIA_JOGO(_ZN8CFESShop7ConnectEPFvvE) extern void uvria_CFESShop_Connect(void (*resposta)(void));
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv) extern bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t opcao, void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog4InitEP11CMessageBox) extern void uvria_CFECreditExchangeDialog_Init(uvria_CMessageBox *caixa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ShutdownEv) extern void uvria_CFECreditExchangeDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog6RenderEPv) extern void uvria_CFECreditExchangeDialog_Render(void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog7ProcessEv) extern int32_t uvria_CFECreditExchangeDialog_Process(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(bool (*resposta)(int32_t,void *), void *dados, void (*inicia)(uvria_CMessageBox *), void (*encerra)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t opcao, bool modal);

/* _ZN18CFEHelpTextManager21PurchaseCoinsCallbackEiPv @001ea4bc
*/
bool uvria_CFEHelpTextManager_PurchaseCoinsCallback(int32_t opcao, void *dados)
{
    if (opcao == 0) {
        uvria_CFESShop_Connect(NULL);
    } else if (opcao == 1) {
        if (uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 5) == 1) {
            if (uvria_SNDFE_Music_pSource) {
                uvria_SNDFE_Music_Pause();
                uvria_CFEHelpTextManager_ms_iVideoFrameCount = 0;
            }
            uvria_SNDFE_PlaySFX(0x28, 1.0f);
            uvria_FE_bRewardedVideoTriggered = true;
            uvria_FE_bRewardedVideoAwardTicket = false;
            uvria_CContext_DisplayVideoAd(false, 5);
        } else {
            const uvria_letra *titulo = uvria_FTSstring(0x93b);
            const uvria_letra *mensagem = uvria_FTSstring(0x701);
            uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, mensagem, 0, NULL, 0, 0x80, false);
        }
    } else if (opcao == 2 && dados) {
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        const uvria_letra *titulo = uvria_FTSstring(0x89b);
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFECreditExchangeDialog_InvestConfirmCB, NULL,
            uvria_CFECreditExchangeDialog_Init, uvria_CFECreditExchangeDialog_Shutdown,
            uvria_CFECreditExchangeDialog_Render, uvria_CFECreditExchangeDialog_Process,
            titulo, 0, true);
    }
    return true;
}
