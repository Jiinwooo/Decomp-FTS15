/* Filtros e busca de jogadores para transferência. */
#include "uvria_CFESTransfersSearch.h"

UVRIA_JOGO(_ZTV19CFESTransfersSearch) extern const void *const uvria_vt_CFESTransfersSearch[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *dados, void *extra);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
typedef struct { void *itens; } uvria_Lista_busca;
typedef struct {
    uint8_t desconhecido_0[0x24];
    uvria_letra nome[20];
} uvria_Criterios_busca;
UVRIA_LAYOUT32(uvria_Criterios_busca, nome, 0x24);

UVRIA_JOGO(_ZN19CFESTransfersSearch8ms_pTeamE) extern void *uvria_CFESTransfersSearch_ms_pTeam;
UVRIA_JOGO(_ZN19CFESTransfersSearch20ms_pPlayerSearchInfoE) extern uvria_Lista_busca *uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
UVRIA_JOGO(g_pPlayerSearchSort) extern void *uvria_g_pPlayerSearchSort;
UVRIA_JOGO(_ZN17CFEKeyboardDialog7GetTextEv) extern const uvria_letra *uvria_CFEKeyboardDialog_GetText(void);
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_Criterios_busca uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_ZN19CFESTransfersSearch6SearchEv) extern void uvria_CFESTransfersSearch_Search(void);

/* _ZN19CFESTransfersSearchC1Ev @0026013c */
uvria_CFESTransfersSearch *uvria_CFESTransfersSearch_cria(uvria_CFESTransfersSearch *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESTransfersSearch + 2);
    for (int i = 0; i < 7; ++i) este->filtros[i] = NULL;
    return este;
}

/* _ZN19CFESTransfersSearch12InitHelpTextEv @00260980 */
void uvria_CFESTransfersSearch_InitHelpText(uvria_CFESTransfersSearch *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, uvria_FTSstring(0x66d), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, uvria_FTSstring(0x3d5), -1);
}

/* _ZN19CFESTransfersSearch22TooManyResultsCallbackEiPv @00260b74 */
bool uvria_CFESTransfersSearch_TooManyResultsCallback(int32_t resposta, void *dados)
{
    (void)resposta;
    (void)dados;
    uvria_FE_ForwardToScreen(58, true, uvria_CFESTransfersSearch_ms_pTeam, NULL);
    return true;
}

/* _ZN19CFESTransfersSearch17NoResultsCallbackEiPv @00260bac
*/
bool uvria_CFESTransfersSearch_NoResultsCallback(int32_t resposta, void *dados)
{
    (void)resposta;
    (void)dados;
    uvria_Lista_busca *busca = uvria_CFESTransfersSearch_ms_pPlayerSearchInfo;
    if (busca->itens) {
        uvria_apaga_vetor(busca->itens);
        busca->itens = NULL;
        uvria_g_pPlayerSearchSort = NULL;
    }
    return true;
}

/* _ZN19CFESTransfersSearch12PlayerNameCBEiPv @00260d5c
*/
bool uvria_CFESTransfersSearch_PlayerNameCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 1) {
        const uvria_letra *nome = uvria_CFEKeyboardDialog_GetText();
        if (nome && uvria_xstrlen(nome) != 0) {
            uvria_xstrcpy(uvria_CTransfers_ms_tSearchCriteria.nome, nome);
            uvria_CFESTransfersSearch_Search();
        }
    }
    return false;
}

/* _ZN19CFESTransfersSearchD0Ev @0026162c */
void uvria_CFESTransfersSearch_destroi_e_apaga(uvria_CFESTransfersSearch *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN19CFESTransfersSearch12IsFullscreenEv @0026163c */
bool uvria_CFESTransfersSearch_IsFullscreen(uvria_CFESTransfersSearch *este)
{
    (void)este;
    return true;
}
