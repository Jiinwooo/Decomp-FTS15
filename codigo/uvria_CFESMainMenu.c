/* Menu principal, início da carreira e avisos de atualização. */
#include "uvria_CFESMainMenu.h"

typedef struct {
    uint8_t desconhecido_0[0x8ba8 + UVRIA_PONTEIROS(6)];
    bool boas_vindas;
} uvria_CMyProfile_menu;
UVRIA_LAYOUT32(uvria_CMyProfile_menu, boas_vindas, 0x8ba8);

UVRIA_JOGO(_ZTV12CFESMainMenu) extern const void *const uvria_vt_CFESMainMenu[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_ZN14CFECompControl12AddComponentEiP12CFEComponentS1_S1_S1_S1_) extern void uvria_CFECompControl_AddComponent(
    int32_t id, uvria_CFEComponent *item, uvria_CFEComponent *acima, uvria_CFEComponent *abaixo,
    uvria_CFEComponent *esquerda, uvria_CFEComponent *direita);
UVRIA_JOGO(_ZN18CFEHelpTextManager15InitCompControlEP12CFEComponentiPi) extern void uvria_CFEHelpTextManager_InitCompControl(
    uvria_CFEHelpTextManager *este, uvria_CFEComponent *acima, int32_t base, const int32_t *ordem);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN10CDownloads24SetDownloadDatabaseFilesEi) extern void uvria_CDownloads_SetDownloadDatabaseFiles(int32_t quadros);
UVRIA_JOGO(_ZN10CDownloads17ms_bAskedToUpdateE) extern bool uvria_CDownloads_ms_bAskedToUpdate;
UVRIA_JOGO(_Z26CM_DeleteCurrentMatchStatev) extern void uvria_CM_DeleteCurrentMatchState(void);
UVRIA_JOGO(_ZN12CFEComponent17s_fTransitionTimeE) extern float uvria_CFEComponent_s_fTransitionTime;
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float valor, float inicio, float fim, float minimo, float maximo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int32_t valor, bool animar, bool salvar, bool avisar);
UVRIA_JOGO(_ZN8CCredits34ms_bDisplayingWelcomeCreditsMsgBoxE) extern bool uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile_menu uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_CMyProfile_menu *perfil);
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(uvria_CMyProfile_menu *perfil, int32_t area);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t slot, bool carregar);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason4InitEv) extern void uvria_CSeason_Init(void);
UVRIA_JOGO(_ZN7CSeason13AnySavesExistEb) extern bool uvria_CSeason_AnySavesExist(bool incluir_automatico);
UVRIA_JOGO(_ZN7CSeason6DeleteE9ESaveSlotb) extern void uvria_CSeason_Delete(int32_t slot, bool definitivo);
UVRIA_JOGO(_ZN7CSeason7SetSlotE9ESaveSlot) extern void uvria_CSeason_SetSlot(int32_t slot);
UVRIA_JOGO(_ZN12CFESMainMenu4ExitEv) extern void uvria_CFESMainMenu_Exit(uvria_CFESMainMenu *este);
UVRIA_JOGO(_ZN12CFESMainMenu9InitStatsEv) extern void uvria_CFESMainMenu_InitStats(uvria_CFESMainMenu *este);
UVRIA_JOGO(_ZN12CFESMainMenu8InitMenuEv) extern void uvria_CFESMainMenu_InitMenu(uvria_CFESMainMenu *este);
UVRIA_JOGO(_ZN8CFEPanel6SetVipEv) extern void uvria_CFEPanel_SetVip(uvria_CFEPanel *este);
UVRIA_JOGO(_ZN12CFESMainMenu17ms_bApplyDBUpdateE) extern bool uvria_CFESMainMenu_ms_bApplyDBUpdate;

/* _ZN12CFESMainMenu12FTSWelcomeCBEiPv @0022b4bc */
bool uvria_CFESMainMenu_FTSWelcomeCB(int32_t resposta, void *dados)
{
    (void)resposta;
    (void)dados;
    uvria_CCredits_AddCredits(uvria_CConfig_GetVar(13), false, false, true);
    uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox = false;
    uvria_MP_cMyProfile.boas_vindas = false;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    return false;
}

/* _ZN12CFESMainMenu19StartNewManagerModeEv @0022b518 */
void uvria_CFESMainMenu_StartNewManagerMode(void)
{
    uvria_CDataBase_Init(0, false);
    uvria_CSeason_Init();
    uvria_FE_eMode = 3;
    if (uvria_CSeason_AnySavesExist(true)) uvria_CSeason_Delete(1, true);
    uvria_CDataBase_Init(1, false);
    uvria_CSeason_SetSlot(1);
    uvria_FE_ResetFlow();
    uvria_FE_FlowForward();
}

/* _ZN12CFESMainMenuC1Ev @0022b588 */
uvria_CFESMainMenu *uvria_CFESMainMenu_cria(uvria_CFESMainMenu *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESMainMenu + 2);
    este->itens = NULL;
    return este;
}

/* _ZN12CFESMainMenuD1Ev @0022b5bc */
uvria_CFESMainMenu *uvria_CFESMainMenu_destroi(uvria_CFESMainMenu *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN12CFESMainMenuD0Ev @0022b5c0 */
void uvria_CFESMainMenu_destroi_e_apaga(uvria_CFESMainMenu *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN12CFESMainMenu12ReinitPanelsEv @0022ba04 */
void uvria_CFESMainMenu_ReinitPanels(uvria_CFESMainMenu *este)
{
    uvria_CFESMainMenu_Exit(este);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 3, 2, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 12, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 4, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 8, 1, 1.0f);
    uvria_CFESMainMenu_InitStats(este);
    uvria_CFESMainMenu_InitMenu(este);
    if (!uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, 4))
        uvria_CFEPanel_SetVip(uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 1));
}

/* _ZN12CFESMainMenu12InitHelpTextEv @0022c8a4 */
void uvria_CFESMainMenu_InitHelpText(uvria_CFESMainMenu *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 7, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 8, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 21, NULL, -1);
    if (!uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 0))
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 21, false);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 9, NULL, -1);
}

/* _ZN12CFESMainMenu15InitCompControlEv @0022c938
*/
void uvria_CFESMainMenu_InitCompControl(uvria_CFESMainMenu *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFECompControl_AddComponent(0, este->menu, NULL, (uvria_CFEComponent *)ajuda->botoes[1], NULL, NULL);
    const int32_t ordem[8] = {1, 2, 0, 3, 4, -1, 0, 0};
    uvria_CFEHelpTextManager_InitCompControl(este->tela.tela.ajuda, este->menu, 1, ordem);
}

/* _ZN12CFESMainMenu6RenderEv @0022d488
*/
void uvria_CFESMainMenu_Render(uvria_CFESMainMenu *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    float alfa = uvria_XMATH_InterpolateClampFloat(1.0f - uvria_CFEComponent_s_fTransitionTime, 0.5f, 1.0f, 0.0f, 1.0f);
    uvria_XGSColour_AddPercentileAlpha(UINT32_MAX, alfa);
    este->menu->vt->Render(este->menu);
}

/* _ZN12CFESMainMenu15ApplyDBUpdateCBEiPv @0022d73c */
bool uvria_CFESMainMenu_ApplyDBUpdateCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_CDownloads_SetDownloadDatabaseFiles(60);
        uvria_CFESMainMenu_ms_bApplyDBUpdate = true;
        uvria_CM_DeleteCurrentMatchState();
        uvria_CDownloads_ms_bAskedToUpdate = false;
    }
    return false;
}

/* _ZN12CFESMainMenu12IsFullscreenEv @0022d798 */
bool uvria_CFESMainMenu_IsFullscreen(uvria_CFESMainMenu *este)
{
    (void)este;
    return true;
}
