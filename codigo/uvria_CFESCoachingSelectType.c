/* Escolha do tipo de treinamento e exibição das estatísticas. */
#include "uvria_CFESCoachingSelectType.h"

UVRIA_JOGO(_ZTV22CFESCoachingSelectType) extern const void *const uvria_vt_CFESCoachingSelectType[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
typedef struct {
    uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)];
    int32_t estado;
} uvria_CContext_CFESCoachingSelectType;
UVRIA_LAYOUT32(uvria_CContext_CFESCoachingSelectType, estado, 0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_CFESCoachingSelectType *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN22CFESCoachingSelectType8InitMenuEv) extern void uvria_CFESCoachingSelectType_InitMenu(uvria_CFESCoachingSelectType *este);
UVRIA_JOGO(_ZN22CFESCoachingSelectType22ms_bAskToRenewContractE) extern bool uvria_CFESCoachingSelectType_ms_bAskToRenewContract;
UVRIA_JOGO(_ZN22CFESCoachingSelectType15ms_bReturnToHubE) extern bool uvria_CFESCoachingSelectType_ms_bReturnToHub;

/* _ZN22CFESCoachingSelectTypeC1Ev @002685a4 */
uvria_CFESCoachingSelectType *uvria_CFESCoachingSelectType_cria(uvria_CFESCoachingSelectType *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCoachingSelectType + 2);
    este->menu = NULL;
    return este;
}

/* _ZN22CFESCoachingSelectType4InitEPvS0_ @002685d8
*/
void uvria_CFESCoachingSelectType_Init(uvria_CFESCoachingSelectType *este, void *dados, void *extra)
{
    (void)dados;
    (void)extra;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x8bd, -1);
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFESCoachingSelectType_ms_bAskToRenewContract = false;
    uvria_CFESCoachingSelectType_ms_bReturnToHub = false;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 3, 3, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 12, 3, 1.0f);
    uvria_CFESCoachingSelectType_InitMenu(este);
}

/* _ZN22CFESCoachingSelectType12InitHelpTextEv @00268a44 */
void uvria_CFESCoachingSelectType_InitHelpText(uvria_CFESCoachingSelectType *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, NULL, -1);
}

/* _ZN22CFESCoachingSelectType4ExitEv @00268a58
*/
void uvria_CFESCoachingSelectType_Exit(uvria_CFESCoachingSelectType *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        este->menu->vt->destroi_e_apaga(este->menu);
        este->menu = NULL;
    }
}

/* _ZN22CFESCoachingSelectTypeD0Ev @00269394 */
void uvria_CFESCoachingSelectType_destroi_e_apaga(uvria_CFESCoachingSelectType *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN22CFESCoachingSelectType12IsFullscreenEv @002693a4 */
bool uvria_CFESCoachingSelectType_IsFullscreen(uvria_CFESCoachingSelectType *este)
{
    (void)este;
    return true;
}
