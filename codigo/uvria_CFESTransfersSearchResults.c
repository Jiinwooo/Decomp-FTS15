/* Resultados da busca de transferências e confirmação da compra. */
#include "uvria_CFESTransfersSearchResults.h"

UVRIA_JOGO(_ZTV26CFESTransfersSearchResults) extern const void *const uvria_vt_CFESTransfersSearchResults[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool limpar, bool som);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv) extern bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog4InitEP11CMessageBox) extern void uvria_CFECreditExchangeDialog_Init(void *caixa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ShutdownEv) extern void uvria_CFECreditExchangeDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog6RenderEPv) extern void uvria_CFECreditExchangeDialog_Render(void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog7ProcessEv) extern int32_t uvria_CFECreditExchangeDialog_Process(void);
#include "uvria_CCompFinance.h"

typedef struct {
    int32_t tipo, custo;
    bool confirmada;
} uvria_Troca_resultados;
UVRIA_LAYOUT32(uvria_Troca_resultados, custo, 4);
UVRIA_LAYOUT32(uvria_Troca_resultados, confirmada, 8);
typedef struct {
    void *itens;
    int32_t desconhecido_4;
    int32_t total;
} uvria_Lista_resultados;
UVRIA_LAYOUT32(uvria_Lista_resultados, total, 8);

UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(
    bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void),
    void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerInfoDialogE) extern uvria_CFEComponent *uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults9ms_pTableE) extern uvria_CFEComponent *uvria_CFESTransfersSearchResults_ms_pTable;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults17m_tSelectedPlayerE) extern uvria_TPlayerInfo uvria_CFESTransfersSearchResults_m_tSelectedPlayer;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults26ms_tCreditExchangeTypeInfoE) extern uvria_Troca_resultados uvria_CFESTransfersSearchResults_ms_tCreditExchangeTypeInfo;
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador, int32_t time, bool compra);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerSearchInfoE) extern uvria_Lista_resultados *uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults21ms_iBuyPlayerCallbackE) extern int32_t uvria_CFESTransfersSearchResults_ms_iBuyPlayerCallback;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);

/* _ZN26CFESTransfersSearchResultsC1Ev @00261644 */
uvria_CFESTransfersSearchResults *uvria_CFESTransfersSearchResults_cria(uvria_CFESTransfersSearchResults *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESTransfersSearchResults + 2);
    uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog = NULL;
    return este;
}

/* _ZN26CFESTransfersSearchResults12InitHelpTextEv @00262030 */
void uvria_CFESTransfersSearchResults_InitHelpText(uvria_CFESTransfersSearchResults *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(0x997), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
}

/* _ZN26CFESTransfersSearchResults4ExitEv @00262090
*/
void uvria_CFESTransfersSearchResults_Exit(uvria_CFESTransfersSearchResults *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog) {
        uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog->vt->destroi_e_apaga(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog);
        uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog = NULL;
    }
    if (uvria_CFESTransfersSearchResults_ms_pTable) {
        uvria_CFESTransfersSearchResults_ms_pTable->vt->destroi_e_apaga(uvria_CFESTransfersSearchResults_ms_pTable);
        uvria_CFESTransfersSearchResults_ms_pTable = NULL;
    }
    uvria_CGfxKits_EndBuildKit();
}

/* _ZN26CFESTransfersSearchResults15InvestConfirmCBEiPv @00262130
*/
bool uvria_CFESTransfersSearchResults_InvestConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_Troca_resultados *troca = &uvria_CFESTransfersSearchResults_ms_tCreditExchangeTypeInfo;
        troca->confirmada = false;
        troca->tipo = 1;
        troca->custo = uvria_CCompFinance_GetPlayerValue(&uvria_CFESTransfersSearchResults_m_tSelectedPlayer, -1, true);
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFECreditExchangeDialog_InvestConfirmCB, troca,
            uvria_CFECreditExchangeDialog_Init, uvria_CFECreditExchangeDialog_Shutdown,
            uvria_CFECreditExchangeDialog_Render, uvria_CFECreditExchangeDialog_Process,
            uvria_FTSstring(0x89b), 0, true);
    }
    return false;
}

/* _ZN26CFESTransfersSearchResults20PlayerSignedCallbackEiPv @00262c88
*/
bool uvria_CFESTransfersSearchResults_PlayerSignedCallback(int32_t resposta, void *dados)
{
    (void)resposta;
    (void)dados;
    if (uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->total == 0) {
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        uvria_FE_BackToScreen(true, false, true);
    }
    uvria_CFESTransfersSearchResults_ms_iBuyPlayerCallback = 0;
    return true;
}

/* _ZN26CFESTransfersSearchResultsD0Ev @00263804 */
void uvria_CFESTransfersSearchResults_destroi_e_apaga(uvria_CFESTransfersSearchResults *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN26CFESTransfersSearchResults12IsFullscreenEv @00263814 */
bool uvria_CFESTransfersSearchResults_IsFullscreen(uvria_CFESTransfersSearchResults *este)
{
    (void)este;
    return true;
}
