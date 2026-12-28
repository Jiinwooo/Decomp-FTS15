/* Obras nas arquibancadas e escolha do gramado. */
#include "uvria_CFESSeasonStadium.h"

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool limpar, bool som);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool automatico, const char *nome);
typedef struct {
    uint8_t desconhecido_0[0xfd4];
    int32_t gramado;
    uint8_t desconhecido_fd8[4];
} uvria_Config_estadio;
UVRIA_LAYOUT32(uvria_Config_estadio, gramado, 0xfd4);
UVRIA_TAMANHO32(uvria_Config_estadio, 0xfdc);
typedef struct {
    int32_t tipo, custo;
    bool confirmada;
} uvria_Troca_estadio;
UVRIA_LAYOUT32(uvria_Troca_estadio, custo, 4);
UVRIA_LAYOUT32(uvria_Troca_estadio, confirmada, 8);

UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox(
    bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void),
    void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN17CFESSeasonStadiumD2Ev) extern uvria_CFESSeasonStadium *uvria_CFESSeasonStadium_destroi(uvria_CFESSeasonStadium *este);
UVRIA_JOGO(_ZN17CFESSeasonStadium19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CFESSeasonStadium_ms_pHelpTextManager;
UVRIA_JOGO(_ZN10CGfxGravel8ShutdownEv) extern void uvria_CGfxGravel_Shutdown(void);
UVRIA_JOGO(_ZN7CGfxEnv25ResetUpgradeAnimationInfoEv) extern void uvria_CGfxEnv_ResetUpgradeAnimationInfo(void);
UVRIA_JOGO(_ZN17CFESSeasonStadium10ms_tConfigE) extern uvria_Config_estadio uvria_CFESSeasonStadium_ms_tConfig;
UVRIA_JOGO(_ZN17CFESSeasonStadium25ms_eCurrentStadiumSectionE) extern int32_t uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentStadiumCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity;
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentSectionCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium20ms_iConstructionCostE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionCost[8];
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_tCreditExchangeTypeInfoE) extern uvria_Troca_estadio uvria_CFESSeasonStadium_ms_tCreditExchangeTypeInfo;
UVRIA_JOGO(_ZN17CFESSeasonStadium20ms_iPitchPatternCostE) extern int32_t uvria_CFESSeasonStadium_ms_iPitchPatternCost;
UVRIA_JOGO(_ZN17CFESSeasonStadium13ms_p3DStadiumE) extern uvria_CFEComponent *uvria_CFESSeasonStadium_ms_p3DStadium;
UVRIA_JOGO(_ZN7CGfxEnv20UpdateStadiumSectionEPK10TEnvConfig15EStadiumSection) extern void uvria_CGfxEnv_UpdateStadiumSection(const uvria_Config_estadio *config, int32_t setor);
UVRIA_JOGO(_ZN7CSeason18GetStadiumCapacityEb) extern int32_t uvria_CSeason_GetStadiumCapacity(bool completo);
UVRIA_JOGO(_ZN7CGfxEnv18GetSectionCapacityE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionCapacity(int32_t setor);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv) extern bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog4InitEP11CMessageBox) extern void uvria_CFECreditExchangeDialog_Init(void *caixa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ShutdownEv) extern void uvria_CFECreditExchangeDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog6RenderEPv) extern void uvria_CFECreditExchangeDialog_Render(void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog7ProcessEv) extern int32_t uvria_CFECreditExchangeDialog_Process(void);
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern uvria_Config_estadio *uvria_CSeason_GetStadiumInfo(void);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12SetEnvConfigERK10TEnvConfig) extern void uvria_TSeasonStadiumInfo_SetEnvConfig(uvria_Config_estadio *estadio, const uvria_Config_estadio *config);
UVRIA_JOGO(_ZN10CGfxShadow19StadiumShadowCreateEv) extern void uvria_CGfxShadow_StadiumShadowCreate(void);
UVRIA_JOGO(_ZN9CGfxPitch11InitPatternE13EPitchPatterni) extern void uvria_CGfxPitch_InitPattern(int32_t gramado, int32_t opcoes);
UVRIA_JOGO(_ZN10CGfxShadow21StadiumShadowShutdownEv) extern void uvria_CGfxShadow_StadiumShadowShutdown(void);
UVRIA_JOGO(_ZN7CSeason13SubtractMoneyE12EExpenseTypei) extern void uvria_CSeason_SubtractMoney(int32_t despesa, int32_t valor);
UVRIA_JOGO(_ZN7CSeason15SetPitchPatternEi) extern void uvria_CSeason_SetPitchPattern(int32_t gramado);
UVRIA_JOGO(_ZN17CFESSeasonStadium21ms_iConstructionWeeksE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionWeeks[8];

/* _ZN17CFESSeasonStadiumD0Ev @00256d24 */
void uvria_CFESSeasonStadium_destroi_e_apaga(uvria_CFESSeasonStadium *este)
{
    uvria_CFESSeasonStadium_destroi(este);
    uvria_apaga(este);
}

/* _ZN17CFESSeasonStadium12InitHelpTextEv @00256d34 */
void uvria_CFESSeasonStadium_InitHelpText(uvria_CFESSeasonStadium *este)
{
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 1, uvria_FTSstring(52), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 0, NULL, -1);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, false);
    uvria_CFESSeasonStadium_ms_pHelpTextManager = este->tela.tela.ajuda;
}

/* _ZN17CFESSeasonStadium4ExitEv @0025879c */
void uvria_CFESSeasonStadium_Exit(uvria_CFESSeasonStadium *este)
{
    uvria_CGfxGravel_Shutdown();
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_CGfxEnv_ResetUpgradeAnimationInfo();
}

/* _ZN17CFESSeasonStadium11ModelSwapCBE15EStadiumSection @002588f8
*/
void uvria_CFESSeasonStadium_ModelSwapCB(int32_t setor)
{
    uvria_CGfxEnv_UpdateStadiumSection(&uvria_CFESSeasonStadium_ms_tConfig, setor);
    uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity = uvria_CSeason_GetStadiumCapacity(false);
    if (uvria_CFESSeasonStadium_ms_eCurrentStadiumSection != -1) {
        int32_t capacidade = uvria_CGfxEnv_GetSectionCapacity(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection);
        uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection] = capacidade;
    }
}

/* _ZN17CFESSeasonStadium15InvestConfirmCBEiPv @00258ac0 : defeito da original: sem setor (-1), o custo lê a última semana de construção do vetor anterior.
*/
bool uvria_CFESSeasonStadium_InvestConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_Troca_estadio *troca = &uvria_CFESSeasonStadium_ms_tCreditExchangeTypeInfo;
        troca->tipo = 2;
        int32_t setor = uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
        troca->custo = setor == -1 ? uvria_CFESSeasonStadium_ms_iConstructionWeeks[7]
                                   : uvria_CFESSeasonStadium_ms_iConstructionCost[setor];
        troca->confirmada = false;
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFECreditExchangeDialog_InvestConfirmCB, troca,
            uvria_CFECreditExchangeDialog_Init, uvria_CFECreditExchangeDialog_Shutdown,
            uvria_CFECreditExchangeDialog_Render, uvria_CFECreditExchangeDialog_Process,
            uvria_FTSstring(0x89b), 0, true);
    }
    return true;
}

/* _ZN17CFESSeasonStadium16BackOutConfirmCBEiPv @00258eac */
bool uvria_CFESSeasonStadium_BackOutConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta == 0) {
        uvria_CGfxEnv_ResetUpgradeAnimationInfo();
        uvria_FE_BackToScreen(true, false, true);
    }
    return true;
}

/* _ZN17CFESSeasonStadium20PitchPatternSelectCBEiPv @00258ed4
*/
bool uvria_CFESSeasonStadium_PitchPatternSelectCB(int32_t resposta, void *dados)
{
    (void)dados;
    uvria_Config_estadio *config = &uvria_CFESSeasonStadium_ms_tConfig;
    if (resposta != 0) {
        config->gramado = uvria_CSeason_GetStadiumInfo()->gramado;
        uvria_TSeasonStadiumInfo_SetEnvConfig(uvria_CSeason_GetStadiumInfo(), config);
        uvria_CGfxShadow_StadiumShadowCreate();
        uvria_CGfxPitch_InitPattern(config->gramado, 15);
        uvria_CGfxShadow_StadiumShadowShutdown();
    } else {
        uvria_CSeason_SubtractMoney(5, uvria_CFESSeasonStadium_ms_iPitchPatternCost);
        uvria_CSeason_SetPitchPattern(config->gramado);
        uvria_CSeason_Save(false, NULL);
    }
    return true;
}

/* _ZN17CFESSeasonStadium8Render3DEv @0025a0b0
*/
void uvria_CFESSeasonStadium_Render3D(uvria_CFESSeasonStadium *este)
{
    (void)este;
    uvria_CFEScreen_SetupDefaultOrthoCamera();
    uvria_CFEComponent *estadio = uvria_CFESSeasonStadium_ms_p3DStadium;
    estadio->vt->Render(estadio);
}

/* _ZN17CFESSeasonStadium12IsFullscreenEv @0025b178 */
bool uvria_CFESSeasonStadium_IsFullscreen(uvria_CFESSeasonStadium *este)
{
    (void)este;
    return true;
}
