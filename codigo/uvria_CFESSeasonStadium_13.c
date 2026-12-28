/* Estádio da carreira: obras por setor, nome, gramado e os painéis da tela. */
#include "uvria_CFESSeasonStadium_13.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeasonInfo.h"

enum { TEXTO = 256, BOTAO_CONFIRMA = 0, BOTAO_VOLTA = 1, BOTAO_AJUDA = 6, ANIMACAO_PARADA = -1 };
typedef struct { int32_t fase, tipo; float altura, deslocamento, velocidade, aceleracao, angulo, amplitude; void (*meio)(int32_t), (*fim)(int32_t); } uvria_AnimacaoSetor_13;
typedef struct { int32_t preco, nome; } uvria_Gramado_13;
typedef struct { uvria_letra *texto; } uvria_NomeOpcao_13;

UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_ZN7CSeason27StadiumConstructionCompleteEv) extern void uvria_CSeason_StadiumConstructionComplete(void);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN7CSeason13SubtractMoneyE12EExpenseTypei) extern void uvria_CSeason_SubtractMoney(int32_t tipo, int32_t quantia);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo18SetUpgradedStadiumEv) extern void uvria_CSeasonMonthlyInfo_SetUpgradedStadium(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN7CSeason18GetStadiumCapacityEb) extern int32_t uvria_CSeason_GetStadiumCapacity(bool futuro);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(uvria_CProfileFeats *este, int32_t feito, bool completo, bool grava);
UVRIA_JOGO(_ZN7CSeason14GetSeasonCountEv) extern int32_t uvria_CSeason_GetSeasonCount(void);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(void *torneio);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int32_t torneio);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Z15XGSFont_SetFontt) extern void uvria_XGSFont_SetFont(uint16_t id);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z28FESU_GetCommaSeperatedStringii) extern const uvria_letra *uvria_FESU_GetCommaSeperatedString(int32_t valor,int32_t grupo);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN7CSeason21CalculateGateReceiptsEi) extern int32_t uvria_CSeason_CalculateGateReceipts(int32_t publico);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_ZN7CGfxEnv18GetSectionCapacityE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionCapacity(int32_t setor);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN7CGfxEnv25GetSectionTypeFromSectionE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionTypeFromSection(int32_t secao);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_Z15XMATH_WrapLimitiii) extern int32_t uvria_XMATH_WrapLimit(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard12ShowKeyboardEb) extern void uvria_CFEKeyboard_ShowKeyboard(uvria_CFEKeyboard *este,bool mostrar);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN10CGfxShadow19StadiumShadowCreateEv) extern void uvria_CGfxShadow_StadiumShadowCreate(void);
UVRIA_JOGO(_ZN9CGfxPitch11InitPatternE13EPitchPatterni) extern void uvria_CGfxPitch_InitPattern(int32_t gramado, int32_t opcoes);
UVRIA_JOGO(_ZN10CGfxShadow21StadiumShadowShutdownEv) extern void uvria_CGfxShadow_StadiumShadowShutdown(void);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(dado_00608c4c) extern const uvria_Gramado_13 uvria_gramados[UVRIA_GRAMADOS];
UVRIA_JOGO(dado_00608ca0) extern const int32_t uvria_nomes_dos_modelos[3];
UVRIA_JOGO(_ZN7CGfxEnv25ms_iStadiumSectionIndicesE) extern int32_t uvria_CGfxEnv_indices[10];
UVRIA_JOGO(_ZN17CFESSeasonStadium10ms_tConfigE) extern uvria_ConfigEstadio_13 uvria_CFESSeasonStadium_ms_tConfig;
UVRIA_JOGO(_ZN17CFESSeasonStadium25ms_eCurrentStadiumSectionE) extern int32_t uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentStadiumCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity;
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_iCurrentSectionCapacityE) extern int32_t uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[UVRIA_SETORES];
UVRIA_JOGO(_ZN17CFESSeasonStadium20ms_iConstructionCostE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionCost[UVRIA_SETORES];
UVRIA_JOGO(_ZN17CFESSeasonStadium21ms_iConstructionWeeksE) extern int32_t uvria_CFESSeasonStadium_ms_iConstructionWeeks[UVRIA_SETORES];
UVRIA_JOGO(_ZN17CFESSeasonStadium23ms_iCompleteUpgradeCostE) extern int32_t uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[UVRIA_SETORES];
UVRIA_JOGO(_ZN17CFESSeasonStadium20ms_iPitchPatternCostE) extern int32_t uvria_CFESSeasonStadium_ms_iPitchPatternCost;
UVRIA_JOGO(_ZN17CFESSeasonStadium8ms_eModeE) extern uint32_t uvria_CFESSeasonStadium_ms_eMode;
UVRIA_JOGO(_ZN17CFESSeasonStadium13ms_p3DStadiumE) extern uvria_CFE3DStadium_3 *uvria_CFESSeasonStadium_ms_p3DStadium;
UVRIA_JOGO(_ZN17CFESSeasonStadium12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESSeasonStadium_ms_pKeyboard;
UVRIA_JOGO(_ZN17CFESSeasonStadium19ms_pHelpTextManagerE) extern uvria_CFEHelpTextManager *uvria_CFESSeasonStadium_ms_pHelpTextManager;
UVRIA_JOGO(_ZN17CFESSeasonStadium19ms_pModelSelectMenuE) extern uvria_MenuEstadio_13 *uvria_CFESSeasonStadium_ms_pModelSelectMenu[UVRIA_SETORES];
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_pPitchPatternSelectMenuE) extern uvria_MenuEstadio_13 *uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu;
UVRIA_JOGO(_ZN17CFESSeasonStadium25ms_pActiveModelSelectMenuE) extern uvria_MenuEstadio_13 *uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu;
UVRIA_JOGO(_ZN17CFESSeasonStadium15ms_pResetButtonE) extern uvria_CFEButton_13 *uvria_CFESSeasonStadium_ms_pResetButton;
UVRIA_JOGO(_ZN17CFESSeasonStadium21ms_pStadiumNameButtonE) extern uvria_CFEButton_13 *uvria_CFESSeasonStadium_ms_pStadiumNameButton;
UVRIA_JOGO(_ZN17CFESSeasonStadium26ms_tCreditExchangeTypeInfoE) extern uvria_TrocaCreditos_13 uvria_CFESSeasonStadium_ms_tCreditExchangeTypeInfo;
UVRIA_JOGO(_ZN17CFESSeasonStadium22ms_bStadiumNameUpdatedE) extern bool uvria_CFESSeasonStadium_ms_bStadiumNameUpdated;
UVRIA_JOGO(_ZN17CFESSeasonStadium30ms_bConstructingCurrentSectionE) extern bool uvria_CFESSeasonStadium_ms_bConstructingCurrentSection;
UVRIA_JOGO(_ZN17CFESSeasonStadium11ModelSwapCBE15EStadiumSection) extern void uvria_CFESSeasonStadium_ModelSwapCB(int32_t setor);
UVRIA_JOGO(_ZN17CFESSeasonStadium14AnimCompleteCBE15EStadiumSection) extern void uvria_CFESSeasonStadium_AnimCompleteCB(int32_t setor);
UVRIA_JOGO(_ZN17CFESSeasonStadium15InvestConfirmCBEiPv) extern bool uvria_CFESSeasonStadium_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN17CFESSeasonStadium16BackOutConfirmCBEiPv) extern bool uvria_CFESSeasonStadium_BackOutConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN17CFESSeasonStadium20PitchPatternSelectCBEiPv) extern bool uvria_CFESSeasonStadium_PitchPatternSelectCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN17CFESSeasonStadium7SetModeE18ESeasonStadiumMode) extern void uvria_CFESSeasonStadium_SetMode(uint32_t modo);
UVRIA_JOGO(_ZN17CFESSeasonStadium18KeyboardFinishedCBEv) extern void uvria_CFESSeasonStadium_KeyboardFinishedCB(void);
UVRIA_JOGO(_ZN17CFESSeasonStadium21ResetCurrentEnvConfigEv) extern void uvria_CFESSeasonStadium_ResetCurrentEnvConfig(void);
UVRIA_JOGO(_ZN7CSeason14GetStadiumInfoEv) extern uvria_EstadioTemporada_13 *uvria_CSeason_GetStadiumInfo(void);
UVRIA_JOGO(_ZN7CSeason17StartStadiumBuildE15EStadiumSectioni) extern void uvria_CSeason_StartStadiumBuild(int32_t setor, int32_t semanas);
UVRIA_JOGO(_ZN7CSeason19SetStadiumEnvConfigERK10TEnvConfig) extern void uvria_CSeason_SetStadiumEnvConfig(const uvria_ConfigEstadio_13 *config);
UVRIA_JOGO(_ZN7CSeason21GetStadiumSectionNameE15EStadiumSection) extern const uvria_letra *uvria_CSeason_GetStadiumSectionName(int32_t setor);
UVRIA_JOGO(_ZN7CSeason33GetStadiumSectionConstructionCostE15EStadiumSectioniRiS1_S1_) extern void uvria_CSeason_GetStadiumSectionConstructionCost(int32_t setor, int32_t capacidade, int32_t *semanas, int32_t *custo, int32_t *concluir);
UVRIA_JOGO(_ZN18TSeasonStadiumInfo12GetEnvConfigER10TEnvConfigb) extern void uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_EstadioTemporada_13 *este, uvria_ConfigEstadio_13 *config, bool obras);
UVRIA_JOGO(_ZN7CGfxEnv19GetStadiumModelInfoE15EStadiumSectionPKc) extern const uvria_ModeloEstadio_13 *uvria_CGfxEnv_GetStadiumModelInfo(int32_t setor, const char *nome);
UVRIA_JOGO(_ZN7CGfxEnv33InitialiseSectionUpgradeAnimationE15EStadiumSection23ESectionUpgradeAnimTypePFvS0_ES3_) extern void uvria_CGfxEnv_InitialiseSectionUpgradeAnimation(int32_t setor, int32_t tipo, void (*meio)(int32_t), void (*fim)(int32_t));
UVRIA_JOGO(_ZN7CGfxEnv22SetSectionConstructingER10TEnvConfig15EStadiumSection) extern void uvria_CGfxEnv_SetSectionConstructing(uvria_ConfigEstadio_13 *config, int32_t setor);
UVRIA_JOGO(_ZN7CGfxEnv20UpdateStadiumSectionEPK10TEnvConfig15EStadiumSection) extern void uvria_CGfxEnv_UpdateStadiumSection(const uvria_ConfigEstadio_13 *config, int32_t setor);
UVRIA_JOGO(_ZN7CGfxEnv18GetStadiumCapacityEPK10TEnvConfig) extern int32_t uvria_CGfxEnv_GetStadiumCapacity(const uvria_ConfigEstadio_13 *config);
UVRIA_JOGO(_ZN7CGfxEnv16GetAnimationInfoE15EStadiumSection) extern const uvria_AnimacaoSetor_13 *uvria_CGfxEnv_GetAnimationInfo(int32_t setor);
UVRIA_JOGO(_ZN7CGfxEnv18GetSectionTypeInfoE19EStadiumSectionType) extern const uvria_TipoSetor_13 *uvria_CGfxEnv_GetSectionTypeInfo(int32_t tipo);
UVRIA_JOGO(_ZN7CGfxEnv15GetSectionModelE15EStadiumSection) extern void *uvria_CGfxEnv_GetSectionModel(int32_t setor);
UVRIA_JOGO(_ZN9TEnvModel9GetCentreE15EStadiumSectionb) extern uvria_CXGSVector32 uvria_TEnvModel_GetCentre(const void *este, int32_t setor, bool animar);
UVRIA_JOGO(_ZN12CFE3DStadium16GetSectionEditedE15EStadiumSection) extern bool uvria_CFE3DStadium_GetSectionEdited(uvria_CFE3DStadium_3 *este, int32_t setor);
UVRIA_JOGO(_ZN12CFE3DStadium19GetAnySectionEditedEv) extern bool uvria_CFE3DStadium_GetAnySectionEdited(uvria_CFE3DStadium_3 *este);
UVRIA_JOGO(_ZN12CFE3DStadium16SetSectionEditedE15EStadiumSectionb) extern void uvria_CFE3DStadium_SetSectionEdited(uvria_CFE3DStadium_3 *este, int32_t setor, bool editado);
UVRIA_JOGO(_ZN12CFE3DStadium17SetCurrentSectionE15EStadiumSectionP12CXGSVector32) extern void uvria_CFE3DStadium_SetCurrentSection(uvria_CFE3DStadium_3 *este, int32_t setor, uvria_CXGSVector32 *foco);
UVRIA_JOGO(_ZN12CFE3DStadium20ProcessTouchOverviewER18ESeasonStadiumModeP8CFEPanel) extern void uvria_CFE3DStadium_ProcessTouchOverview(uvria_CFE3DStadium_3 *este, uint32_t *modo, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_MenuEstadio_13 *uvria_CFEMenu_cria(uvria_MenuEstadio_13 *este, int32_t total, const int32_t *textos, int32_t coluna, int32_t linha, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_MenuEstadio_13 *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, int32_t *valor, float escala, uvria_NomeOpcao_13 *nomes, int32_t extra);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(uvria_MenuEstadio_13 *este, int32_t *passo, int32_t indice);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton_13 *este);
UVRIA_JOGO(_ZN9CFEButton7SetTextEPKw) extern void uvria_CFEButton_SetText(uvria_CFEButton_13 *este, const uvria_letra *texto);
UVRIA_JOGO(strcmp) extern int32_t uvria_strcmp(const char *a, const char *b);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino, const char *origem, uint32_t limite);
extern size_t strlcpy(char *destino, const char *origem, size_t limite);       /* onde a original usa strcpy sem limite */

static void mostra_peca(uvria_CFEComponent *peca, bool ativa) { peca->desconhecido_1c[0] = ativa; }

static void calcula_custos(int32_t setor, const uvria_ModeloEstadio_13 *modelo)
{
    uvria_CSeason_GetStadiumSectionConstructionCost(setor, modelo->capacidade, &uvria_CFESSeasonStadium_ms_iConstructionWeeks[setor],
        &uvria_CFESSeasonStadium_ms_iConstructionCost[setor], &uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[setor]);
}

/* Terminar a obra agora, pagando com moedas. */
/* _ZN17CFESSeasonStadium22CompleteConstructionCBEiPv @002587b8
*/
bool uvria_CFESSeasonStadium_CompleteConstructionCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    uvria_CREDITS_eSpendTrigger = 7;
    if (uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection] > uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) {
        const uvria_letra *titulo = uvria_FTSstring(0x5d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, uvria_FTSstring(0x63d), 0, NULL, 0, 0, true);
        return false;
    }
    uvria_CCredits_SubtractCredits(uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection]);
    uvria_CSeason_GetStadiumInfo()->semanas[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection] = 0;
    uvria_CSeason_StadiumConstructionComplete();
    uvria_CGfxEnv_InitialiseSectionUpgradeAnimation(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, 1, uvria_CFESSeasonStadium_ModelSwapCB, uvria_CFESSeasonStadium_AnimCompleteCB);
    uvria_CSeason_Save(false, NULL);
    uvria_CFESSeasonStadium_ResetCurrentEnvConfig();
    return false;
}

/* Começar a obra escolhida. */
/* _ZN17CFESSeasonStadium16UpgradeConfirmCBEiPv @00258b8c
*/
bool uvria_CFESSeasonStadium_UpgradeConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0) return false;
    if (uvria_CFESSeasonStadium_ms_iConstructionCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection] > uvria_CSeason_GetBalance()) {
        const uvria_letra *titulo = uvria_FTSstring(0x1c3);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonStadium_InvestConfirmCB, NULL, 1, titulo, uvria_FTSstring(0xaa7), 0, NULL, 0, 128, true);
        return false;
    }
    if (uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu) mostra_peca(&uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca, false);
    mostra_peca(&uvria_CFESSeasonStadium_ms_pResetButton->peca, false);
    uvria_CFESSeasonStadium_ms_pResetButton->habilitado = false;
    uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager, 0, false);
    uvria_MP_cMyProfile.estatisticas.treinador.obras++;
    uvria_CSeason_SubtractMoney(5, uvria_CFESSeasonStadium_ms_iConstructionCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection]);
    uvria_CSeasonMonthlyInfo_SetUpgradedStadium(uvria_CSeason_GetMonthlyInfo());
    uvria_CSeason_StartStadiumBuild(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, uvria_CFESSeasonStadium_ms_iConstructionWeeks[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection]);
    uvria_ConfigEstadio_13 config = uvria_CSeason_GetStadiumInfo()->config;
    uvria_strlcpy(config.setores[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection], uvria_CFESSeasonStadium_ms_tConfig.setores[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection], UVRIA_NOME_MODELO);
    uvria_CSeason_SetStadiumEnvConfig(&config);
    uvria_CSeason_Save(false, NULL);
    uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity = uvria_CSeason_GetStadiumCapacity(false);
    uvria_CFE3DStadium_SetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium, uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, false);
    uvria_CGfxEnv_SetSectionConstructing(&uvria_CFESSeasonStadium_ms_tConfig, uvria_CFESSeasonStadium_ms_eCurrentStadiumSection);
    uvria_CGfxEnv_InitialiseSectionUpgradeAnimation(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, 0, uvria_CFESSeasonStadium_ModelSwapCB, uvria_CFESSeasonStadium_AnimCompleteCB);
    uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, 28, true, true);
    if (!uvria_MP_cMyProfile.fez_obra) {        /* a primeira obra desta conta */
        int32_t temporada = uvria_CSeason_GetSeasonCount();
        int32_t rodada = uvria_CTournament_GetCurRound(uvria_CSeason_GetSpecificTournament(0));
        uvria_letra texto[TEXTO];
        uvria_xsnprintf(texto, TEXTO, u"Season %i, Domestic Week %i", temporada + 1, rodada);
        uvria_FootballAnalytics_LogEvent_valor(99, false, texto, uvria_aEvents[99]);
        uvria_MP_cMyProfile.fez_obra = true;
    }
    return false;
}

/* _ZN17CFESSeasonStadium19ConfirmConstructionEb @00259e20
*/
void uvria_CFESSeasonStadium_ConfirmConstruction(bool em_obra)
{
    int32_t setor = uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
    uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[setor] = -1;
    uvria_CFESSeasonStadium_ms_iConstructionCost[setor] = -1;
    uvria_CFESSeasonStadium_ms_iConstructionWeeks[setor] = -1;
    const uvria_ModeloEstadio_13 *modelo = uvria_CGfxEnv_GetStadiumModelInfo(setor, NULL);
    if (em_obra) {
        uvria_ConfigEstadio_13 config = uvria_CSeason_GetStadiumInfo()->config;
        setor = uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
        modelo = uvria_CGfxEnv_GetStadiumModelInfo(setor, config.setores[setor]);
    }
    calcula_custos(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, modelo);
    uvria_letra texto[TEXTO];
    if (em_obra) {
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x966), uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection]);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonStadium_CompleteConstructionCB, NULL, 1, uvria_FTSstring(0x1c3), texto, 0, NULL, 0, 128, true);
        return;
    }
    uvria_letra custo[TEXTO];
    const uvria_letra *formato = uvria_FTSstring(0x8a4);
    uvria_xsnprintf(custo, TEXTO, formato, uvria_FESU_GetMoneyString(uvria_CFESSeasonStadium_ms_iConstructionCost[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection], -1, -1, -1, true));
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x9dc), uvria_CFESSeasonStadium_ms_iConstructionWeeks[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection]);
    uvria_xsnprintf(texto, TEXTO, u"%s\n%s", texto, custo);          /* a original também junta por cima do próprio texto */
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonStadium_UpgradeConfirmCB, NULL, 1, uvria_FTSstring(0x1c3), texto, 0, NULL, 0, 128, true);
}

static void valor_ao_lado(uvria_CFEPanel *painel, float x, float y, const uvria_letra *valor)
{
    uvria_letra texto[TEXTO];
    uvria_xsnprintf(texto, TEXTO, u"(%s)", valor);
    float topo = uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)painel);
    uvria_XGSFont_PrintfUnicode(x + 4.0f, topo + y, u"%s", texto);
}

static void rotulo(uvria_CFEPanel *painel, float y, int32_t texto)
{
    uvria_CFEComponent *peca = (uvria_CFEComponent *)painel;
    float x = uvria_CFEComponent_GetDrawX(peca);
    x = x + uvria_CFEComponent_GetDrawW(peca) / 3.0f + 8.0f;
    float topo = uvria_CFEComponent_GetDrawY(peca) + y;
    uvria_XGSFont_PrintfUnicode(x, topo, u"%s", uvria_FTSstring(texto));
}

/* _ZN17CFESSeasonStadium6RenderEv @0025a0e4
*/
void uvria_CFESSeasonStadium_Render(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_Render(este, true, false, NULL, NULL);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(este, 1, 1);
    if (uvria_CFESSeasonStadium_ms_eMode != UVRIA_ESTADIO_GERAL) return;
    uvria_ConfigEstadio_13 config = uvria_CSeason_GetStadiumInfo()->config;
    const uvria_EstadioTemporada_13 *estadio = uvria_CSeason_GetStadiumInfo();
    bool muda = false;
    for (int32_t i = 0; i < UVRIA_SETORES; ++i) muda |= estadio->semanas[i] > 0;
    muda |= uvria_CFE3DStadium_GetAnySectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium);
    if (muda) for (int32_t i = 0; i < UVRIA_SETORES; ++i)
        if (uvria_CFE3DStadium_GetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium, i))
            uvria_strlcpy(config.setores[i], uvria_CFESSeasonStadium_ms_tConfig.setores[i], UVRIA_NOME_MODELO);
    int32_t futura = uvria_CGfxEnv_GetStadiumCapacity(&config);

    uvria_CFEComponent *peca = (uvria_CFEComponent *)painel;
    uvria_XGSFont_SetFont(0);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    uvria_XGSFont_SetAlign(0);
    rotulo(painel, 2.0f, 0x89f);
    rotulo(painel, 16.0f, 0xaa3);
    float x = uvria_CFEComponent_GetDrawX(peca);
    x += uvria_CFEComponent_GetDrawW(peca) * 6.0f / 7.0f;
    uvria_XGSFont_SetAlign(1);
    float topo = uvria_CFEComponent_GetDrawY(peca);
    uvria_XGSFont_PrintfUnicode(x, topo + 2.0f, u"%s", uvria_FESU_GetCommaSeperatedString(uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity, 3));
    if (muda) {
        uvria_XGSFont_SetAlign(0);
        valor_ao_lado(painel, x, 2.0f, uvria_FESU_GetCommaSeperatedString(futura, 3));
    }
    uvria_XGSFont_SetAlign(1);
    uvria_letra texto[TEXTO];
    uvria_xsprintf_c(texto, "%s", uvria_FESU_GetMoneyString(uvria_CSeason_CalculateGateReceipts(uvria_CFESSeasonStadium_ms_iCurrentStadiumCapacity), -1, -1, -1, true));
    topo = uvria_CFEComponent_GetDrawY(peca);
    uvria_XGSFont_PrintfUnicode(x, topo + 16.0f, u"%s", texto);
    if (muda) {
        uvria_XGSFont_SetAlign(0);
        valor_ao_lado(painel, x, 16.0f, uvria_FESU_GetMoneyString(uvria_CSeason_CalculateGateReceipts(futura), -1, -1, -1, true));
    }
}

/* O quadrinho em cima de cada setor: meia largura, altura por estado e linhas de texto. */
enum { MEIA_LARGURA = 75, ALTURA_NORMAL = 40, ALTURA_OBRA = 57, ALTURA_EDITADO = 80 };
#define UVRIA_LARGURA_QUADRO 150.0f

static uint32_t opacidade(float seno, float maximo)
{
    float valor = seno * maximo;
    return valor < 0.0f ? 0 : (uint32_t)(int32_t)valor;
}

static void linha_do_quadro(float x, float y, int32_t nome)
{
    uvria_FESU_SetFontScaleForWidth(uvria_FTSstring(nome), MEIA_LARGURA, -1.0f);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", uvria_FTSstring(nome));
}

static void diferenca_de_lugares(float x, float y, int32_t diferenca, uint32_t alfa)
{
    if (diferenca == 0) return;
    uvria_letra texto[TEXTO];
    uvria_XGSFont_SetColour(alfa | (diferenca < 0 ? 0xff0000u : 0x3cd26eu), 0);
    const uvria_letra *numero = uvria_FESU_GetCommaSeperatedString(diferenca, 3);
    if (diferenca < 0) uvria_xsnprintf(texto, TEXTO, u"(%s)", numero);
    else uvria_xsnprintf(texto, TEXTO, u"(+%s)", numero);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
}

/* _ZN17CFESSeasonStadium29Render2DStadiumSectionSummaryE15EStadiumSection6TPoint @0025aa74
*/
void uvria_CFESSeasonStadium_Render2DStadiumSectionSummary(uvria_CFEPanelScreen *este, int32_t setor, uvria_TPoint ponto)
{
    const uvria_EstadioTemporada_13 *estadio = uvria_CSeason_GetStadiumInfo();
    bool obra = (uint32_t)setor < UVRIA_SETORES && estadio->semanas[setor] > 0;
    uvria_CFE3DStadium_3 *vista = uvria_CFESSeasonStadium_ms_p3DStadium;
    bool editado = uvria_CFE3DStadium_GetSectionEdited(vista, setor);
    int32_t altura = obra ? ALTURA_OBRA : editado ? ALTURA_EDITADO : ALTURA_NORMAL;
    const uvria_AnimacaoSetor_13 *animacao = uvria_CGfxEnv_GetAnimationInfo(setor);
    uvria_CGfxEnv_GetStadiumModelInfo(setor, NULL);
    uvria_CXGSVector32 centro = uvria_TEnvModel_GetCentre(uvria_CGfxEnv_GetSectionModel(setor), setor, false);
    vista = uvria_CFESSeasonStadium_ms_p3DStadium;
    if ((vista->foco.x - vista->camera.x) * centro.x + (vista->foco.y - vista->camera.y) * centro.y + (vista->foco.z - vista->camera.z) * centro.z < 0.0f) return;   /* de costas */

    /* apaga perto das bordas laterais da tela, e some durante a animação */
    bool parado = animacao->fase == ANIMACAO_PARADA;
    float angulo = (float)ponto.x * 3.14159274f / uvria_CContext_s_fViewportWidth;
    float seno_fundo = uvria_sinf(angulo), seno_texto = uvria_sinf(angulo);
    float limite = (float)altura + (uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este, 0, 0)) + 20.0f) + 1.0f;
    if (limite < (float)ponto.y) limite = (float)ponto.y;
    float y = (float)((int32_t)limite - altura), esquerda = (float)(ponto.x - MEIA_LARGURA), meio = (float)ponto.x;
    float direita = esquerda + UVRIA_LARGURA_QUADRO - 8.0f;
    uint32_t fundo = parado ? opacidade(seno_fundo, 100.0f) : 0;
    uvria_FTS2D_DrawRectCol(esquerda, y, UVRIA_LARGURA_QUADRO, (float)altura, fundo << 24);
    uvria_FTS2D_DrawRectCol(esquerda, y + 19.0f, UVRIA_LARGURA_QUADRO, (float)altura - 19.0f, fundo << 24);
    uvria_FTS2D_DrawRectCol(esquerda, y, UVRIA_LARGURA_QUADRO, 19.0f, 0xffffffu | (uint32_t)(int32_t)((float)(int32_t)fundo * 1.2f) << 24);

    uvria_letra texto[TEXTO], nome[TEXTO];
    uint32_t alfa = parado ? opacidade(seno_texto, 255.0f) << 24 : 0;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(alfa | 0x141414, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_Capitalize(nome, uvria_CSeason_GetStadiumSectionName(setor), TEXTO);
    uvria_XGSFont_PrintfUnicode(meio, y + 4.0f, u"%s", nome);
    uvria_XGSFont_SetColour(alfa | 0xffffff, 0);
    if (obra) {
        estadio = uvria_CSeason_GetStadiumInfo();
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x965), estadio->semanas[setor]);
        uvria_FESU_SetFontScaleForWidth(texto, 142, -1.0f);
        uvria_XGSFont_PrintfUnicode(meio, y + 22.0f, u"%s", texto);
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0xaaa), uvria_CFESSeasonStadium_ms_iCompleteUpgradeCost[setor]);
        uvria_FESU_SetFontScaleForWidth(texto, 142, -1.0f);
        uvria_XGSFont_PrintfUnicode(meio, y + 38.0f, u"%s", texto);
        return;
    }
    int32_t lugares = uvria_CGfxEnv_GetSectionCapacity(setor);
    uvria_XGSFont_SetAlign(0);
    linha_do_quadro(esquerda + 8.0f, y + 22.0f, 0xa9f);
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(direita, y + 22.0f, u"%s", uvria_FESU_GetCommaSeperatedString(lugares, 3));
    if (!uvria_CFE3DStadium_GetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium, setor)) return;
    diferenca_de_lugares(direita, y + 32.0f, lugares - uvria_CFESSeasonStadium_ms_iCurrentSectionCapacity[setor], alfa);
    uvria_XGSFont_SetColour(alfa | 0xffffff, 0);
    uvria_XGSFont_SetAlign(0);
    linha_do_quadro(esquerda + 8.0f, y + 46.0f, 0xaa8);
    uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetMoneyString(uvria_CFESSeasonStadium_ms_iConstructionCost[setor], 3, 2, -1, true));
    uvria_XGSFont_SetAlign(1);
    uvria_FESU_SetFontScaleForWidth(texto, MEIA_LARGURA, -1.0f);
    uvria_XGSFont_PrintfUnicode(direita, y + 46.0f, u"%s", texto);
    uvria_XGSFont_SetAlign(0);
    linha_do_quadro(esquerda + 8.0f, y + 63.0f, 0xaa9);
    uvria_XGSFont_SetAlign(1);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0xaac), uvria_CFESSeasonStadium_ms_iConstructionWeeks[setor]);
    uvria_FESU_SetFontScaleForWidth(texto, MEIA_LARGURA, -1.0f);
    uvria_XGSFont_PrintfUnicode(direita, y + 63.0f, u"%s", texto);
}

/* zerados: quantos ponteiros a original limpa antes de soltar a lista (na do gramado o último fica como estava). */
static void apaga_nomes(uvria_NomeOpcao_13 *nomes, int32_t total, int32_t zerados)
{
    for (int32_t i = 0; i < total; ++i) {
        if (nomes[i].texto) uvria_apaga_vetor(nomes[i].texto);
        if (i < zerados) nomes[i].texto = NULL;
    }
    uvria_apaga_vetor(nomes);
}

static uvria_NomeOpcao_13 *nomes_dos_modelos(const uvria_TipoSetor_13 *tipo)
{
    uvria_NomeOpcao_13 *nomes = uvria_novo_vetor((uint32_t)tipo->total * (uint32_t)sizeof *nomes, 0, 0);
    for (int32_t i = 0; i < tipo->total; ++i) {
        uvria_letra texto[TEXTO];
        nomes[i].texto = uvria_novo_vetor(sizeof texto, 0, 0);
        const uvria_DadosModelo_13 *dados = tipo->modelos[i].dados;
        const uvria_letra *nome = uvria_FTSstring(dados->tipo < 3 ? uvria_nomes_dos_modelos[dados->tipo] : -1);
        uvria_xsnprintf(texto, TEXTO, u"%s %i", nome, dados->numero);
        if (nomes[i].texto) uvria_xstrlcpy(nomes[i].texto, texto, TEXTO);
    }
    return nomes;
}

static uvria_CFEButton_13 *cria_botao(uvria_CFEButton_13 **guarda, uvria_CFEComponent *painel, int32_t texto)
{
    uvria_CFEButton_13 *botao = uvria_novo(sizeof *botao, 0, 0);
    uvria_CFEButton_cria(botao);
    *guarda = botao;
    uvria_CFEButton_SetText(botao, uvria_FTSstring(texto));
    botao = *guarda;
    botao->peca.vt->SetW(&botao->peca, uvria_CFEComponent_GetDrawW(painel) / 3.0f);
    botao = *guarda;
    botao->peca.vt->SetH(&botao->peca, uvria_CFEComponent_GetDrawH(painel) - 6.0f);
    return *guarda;
}

static void cria_teclado(void)
{
    uvria_CFEKeyboard *teclado = uvria_novo(sizeof *teclado, 0, 0);
    uvria_CFEKeyboard_cria(teclado, false, uvria_FTSstring(0x984), 0, -1.0f, false);
    uvria_CFESSeasonStadium_ms_pKeyboard = teclado;
    uvria_CFEKeyboard_SetMaxNumChars(teclado, 23);
    uvria_CFEKeyboard_HideTextField(uvria_CFESSeasonStadium_ms_pKeyboard);
    float meio = uvria_CContext_s_fViewportWidth * 0.5f;
    uvria_CFEComponent *peca = &uvria_CFESSeasonStadium_ms_pKeyboard->peca;
    uvria_CFEComponent_SetDrawX(peca, meio);
    uvria_CFEComponent_SetTouchX(peca, meio);
    peca = &uvria_CFESSeasonStadium_ms_pKeyboard->peca;
    uvria_CFEComponent_SetDrawY(peca, 64.0f);
    uvria_CFEComponent_SetTouchY(peca, 64.0f);
    peca = &uvria_CFESSeasonStadium_ms_pKeyboard->peca;
    peca->vt->SetW(peca, uvria_CContext_s_fViewportWidth * 0.5f);
    peca = &uvria_CFESSeasonStadium_ms_pKeyboard->peca;
    peca->vt->SetH(peca, 32.0f);
}

/* _ZN17CFESSeasonStadium14InitComponentsEv @00257134
 * Os dois botões são criados de novo a cada setor, sem soltar os anteriores: é assim na original e aqui ficou igual.
*/
void uvria_CFESSeasonStadium_InitComponents(uvria_CFEPanelScreen *este)
{
    static const int32_t texto_do_menu[1] = { 0xa76 };
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(este, 1, 0);
    cria_teclado();
    for (int32_t i = 0; i < UVRIA_SETORES; ++i) {
        const uvria_TipoSetor_13 *tipo = uvria_CGfxEnv_GetSectionTypeInfo(uvria_CGfxEnv_GetSectionTypeFromSection(i));
        uvria_NomeOpcao_13 *nomes = nomes_dos_modelos(tipo);
        uvria_MenuEstadio_13 *menu = uvria_CFESSeasonStadium_ms_pModelSelectMenu[i];
        if (menu) {
            menu->peca.vt->destroi_e_apaga(&menu->peca);
            uvria_CFEPanel_NullComponent(painel, &uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]->peca);
            uvria_CFESSeasonStadium_ms_pModelSelectMenu[i] = NULL;
        }
        painel = uvria_CFEPanelScreen_GetPanel(este, 0, 1);
        uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
        menu = uvria_CFEMenu_cria(uvria_novo(sizeof *menu, 0, 0), 1, texto_do_menu, 1, 1, 0);
        uvria_CFESSeasonStadium_ms_pModelSelectMenu[i] = menu;
        uvria_CFEMenu_SetOption(menu, 0, 1, false, NULL, 0, tipo->total, &uvria_CGfxEnv_indices[i], 1.0f, nomes, 0);
        float largura = uvria_CFEComponent_GetDrawW(area);
        uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]->largura = (largura + largura) / 3.0f;
        uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]->altura = uvria_CFEComponent_GetDrawH(area) - 4.0f;
        mostra_peca(&uvria_CFESSeasonStadium_ms_pModelSelectMenu[i]->peca, false);
        mostra_peca(&cria_botao(&uvria_CFESSeasonStadium_ms_pResetButton, area, 0x102)->peca, false);
        mostra_peca(&cria_botao(&uvria_CFESSeasonStadium_ms_pStadiumNameButton, area, 0x984)->peca, true);
        if (nomes) apaga_nomes(nomes, tipo->total, tipo->total);
    }

    uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
    uvria_NomeOpcao_13 *nomes = uvria_novo_vetor(UVRIA_GRAMADOS * sizeof *nomes, 0, 0);
    for (int32_t i = 0; i < UVRIA_GRAMADOS; ++i) {
        int32_t preco = uvria_CConfig_GetVar(uvria_gramados[i].preco);
        nomes[i].texto = uvria_novo_vetor(TEXTO * sizeof(uvria_letra), 0, 0);
        const uvria_letra *nome = uvria_FTSstring(uvria_gramados[i].nome);
        uvria_xsnprintf(nomes[i].texto, TEXTO, u"%s - %s", nome, uvria_FESU_GetMoneyString(preco, -1, -1, -1, true));
    }
    uvria_MenuEstadio_13 *menu = uvria_CFEMenu_cria(uvria_novo(sizeof *menu, 0, 0), 1, NULL, 1, 1, 0);
    uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu = menu;
    uvria_CFEMenu_SetOption(menu, 0, 1, false, NULL, 0, UVRIA_GRAMADOS, &uvria_CFESSeasonStadium_ms_tConfig.gramado, 1.0f, nomes, 0);
    float largura = uvria_CFEComponent_GetDrawW(area);
    largura -= uvria_CFEComponent_GetDrawW(&uvria_CFESSeasonStadium_ms_pResetButton->peca);
    uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->largura = largura - 16.0f;
    uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->altura = uvria_CFEComponent_GetDrawH(area) - 4.0f;
    mostra_peca(&uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca, false);
    apaga_nomes(nomes, UVRIA_GRAMADOS, UVRIA_GRAMADOS - 1);
}

/* Passa para o próximo modelo liberado do setor e refaz as contas da obra. */
static void troca_modelo(int32_t passo)
{
    const uvria_ModeloEstadio_13 *modelo = uvria_CGfxEnv_GetStadiumModelInfo(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, NULL);
    if (uvria_CGfxEnv_GetAnimationInfo(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection)->fase != ANIMACAO_PARADA) return;
    while (!modelo->dados->liberado) {
        const uvria_TipoSetor_13 *tipo = uvria_CGfxEnv_GetSectionTypeInfo(uvria_CGfxEnv_GetSectionTypeFromSection(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection));
        int32_t *indice = &uvria_CGfxEnv_indices[uvria_CFESSeasonStadium_ms_eCurrentStadiumSection];
        *indice = uvria_XMATH_WrapLimit(passo + *indice, 0, tipo->total - 1);
        modelo = uvria_CGfxEnv_GetStadiumModelInfo(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, NULL);
    }
    int32_t setor = uvria_CFESSeasonStadium_ms_eCurrentStadiumSection;
    strlcpy(uvria_CFESSeasonStadium_ms_tConfig.setores[setor], modelo->nome, UVRIA_NOME_MODELO);
    uvria_CGfxEnv_UpdateStadiumSection(&uvria_CFESSeasonStadium_ms_tConfig, setor);
    calcula_custos(setor, modelo);
    uvria_ConfigEstadio_13 atual;
    uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_CSeason_GetStadiumInfo(), &atual, false);
    bool mudou = uvria_strcmp(modelo->nome, atual.setores[setor]) != 0;
    uvria_CFE3DStadium_SetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium, setor, mudou);
    uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager, 0, mudou);
    uvria_CFESSeasonStadium_ms_pResetButton->habilitado = mudou;
}

static void volta_ao_geral(void)
{
    uvria_CFESSeasonStadium_ms_eMode = UVRIA_ESTADIO_GERAL;
    uvria_CFE3DStadium_SetCurrentSection(uvria_CFESSeasonStadium_ms_p3DStadium, -1, NULL);
    uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager, 0, false);
    uvria_CFEHelpTextManager_UpdateText(uvria_CFESSeasonStadium_ms_pHelpTextManager, 1, uvria_FTSstring(0x34));
    mostra_peca(&uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu->peca, false);
    mostra_peca(&uvria_CFESSeasonStadium_ms_pResetButton->peca, false);
    mostra_peca(&uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca, true);
}

static void modo_geral(uvria_CFEPanelScreen *este, int32_t botao)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(este, 0, 0);
    uint32_t modo = uvria_CFESSeasonStadium_ms_eMode;
    uvria_CFE3DStadium_ProcessTouchOverview(uvria_CFESSeasonStadium_ms_p3DStadium, &modo, painel);
    if (modo != uvria_CFESSeasonStadium_ms_eMode) {
        uvria_CFESSeasonStadium_SetMode(modo);
        return;
    }
    uvria_CFEComponent *nome = &uvria_CFESSeasonStadium_ms_pStadiumNameButton->peca;
    if (nome->vt->Process(nome)) {
        uvria_CFESSeasonStadium_ms_eMode = UVRIA_ESTADIO_NOME;
        uvria_CFEKeyboard_ShowTextField(uvria_CFESSeasonStadium_ms_pKeyboard);
        uvria_CFEKeyboard_ShowKeyboard(uvria_CFESSeasonStadium_ms_pKeyboard, true);
        uvria_CFEKeyboard *teclado = uvria_CFESSeasonStadium_ms_pKeyboard;
        mostra_peca(&teclado->peca, true);
        uvria_CFEKeyboard_SetString(teclado, uvria_CSeason_GetStadiumInfo()->config.nome);
        return;
    }
    if (botao == BOTAO_VOLTA) {
        if (uvria_CFE3DStadium_GetAnySectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium)) {
            const uvria_letra *titulo = uvria_FTSstring(0x93b);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonStadium_BackOutConfirmCB, NULL, 1, titulo, uvria_FTSstring(0x3b7), 0, NULL, 0, 128, true);
        } else uvria_FE_BackToScreen(true, false, true);
    }
    if (botao == BOTAO_CONFIRMA) uvria_CFESSeasonStadium_SetMode(UVRIA_ESTADIO_GRAMADO);
}

static void modo_setor(int32_t botao)
{
    uvria_CFEComponent *desfaz = &uvria_CFESSeasonStadium_ms_pResetButton->peca;
    if (desfaz->vt->Process(desfaz)) {
        uvria_ConfigEstadio_13 atual;
        uvria_TSeasonStadiumInfo_GetEnvConfig(uvria_CSeason_GetStadiumInfo(), &atual, false);
        uvria_CGfxEnv_UpdateStadiumSection(&atual, uvria_CFESSeasonStadium_ms_eCurrentStadiumSection);
        calcula_custos(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, uvria_CGfxEnv_GetStadiumModelInfo(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, NULL));
        uvria_CFE3DStadium_SetSectionEdited(uvria_CFESSeasonStadium_ms_p3DStadium, uvria_CFESSeasonStadium_ms_eCurrentStadiumSection, false);
        uvria_CFESSeasonStadium_ms_pResetButton->habilitado = false;
        uvria_CFEHelpTextManager_SetActive(uvria_CFESSeasonStadium_ms_pHelpTextManager, 0, false);
    }
    if (botao == BOTAO_VOLTA) volta_ao_geral();
    else if (botao == BOTAO_CONFIRMA && uvria_CGfxEnv_GetAnimationInfo(uvria_CFESSeasonStadium_ms_eCurrentStadiumSection)->fase == ANIMACAO_PARADA)
        uvria_CFESSeasonStadium_ConfirmConstruction(uvria_CFESSeasonStadium_ms_bConstructingCurrentSection);
}

static void redesenha_gramado(void)
{
    uvria_CGfxShadow_StadiumShadowCreate();
    uvria_CGfxPitch_InitPattern(uvria_CFESSeasonStadium_ms_tConfig.gramado, 15);
    uvria_CGfxShadow_StadiumShadowShutdown();
}

static void modo_gramado(int32_t botao)
{
    uvria_CFEButton_13 *desfaz = uvria_CFESSeasonStadium_ms_pResetButton;
    desfaz->habilitado = uvria_CSeason_GetStadiumInfo()->config.gramado != uvria_CFESSeasonStadium_ms_tConfig.gramado;
    bool desfez = desfaz->peca.vt->Process(&desfaz->peca);
    if (desfez) uvria_CFESSeasonStadium_ms_tConfig.gramado = uvria_CSeason_GetStadiumInfo()->config.gramado;
    uvria_MenuEstadio_13 *menu = uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu;
    menu->peca.vt->Process(&menu->peca);
    int32_t passo;
    bool mudou = uvria_CFEMenu_OptionChanged(uvria_CFESSeasonStadium_ms_pPitchPatternSelectMenu, &passo, -1);
    if (desfez || mudou) redesenha_gramado();
    if (botao == BOTAO_VOLTA && uvria_CFESSeasonStadium_ms_tConfig.gramado != uvria_CSeason_GetStadiumInfo()->config.gramado) {
        uvria_CFESSeasonStadium_ms_tConfig.gramado = uvria_CSeason_GetStadiumInfo()->config.gramado;
        redesenha_gramado();
    }
    if (botao == BOTAO_CONFIRMA && uvria_CSeason_GetStadiumInfo()->config.gramado != uvria_CFESSeasonStadium_ms_tConfig.gramado) {
        uvria_letra texto[TEXTO];
        uvria_CFESSeasonStadium_ms_iPitchPatternCost = uvria_CConfig_GetVar(uvria_gramados[uvria_CFESSeasonStadium_ms_tConfig.gramado].preco);
        const uvria_letra *formato = uvria_FTSstring(0xa9d);
        uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetMoneyString(uvria_CFESSeasonStadium_ms_iPitchPatternCost, -1, -1, -1, true));
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonStadium_PitchPatternSelectCB, (void *)(intptr_t)1, 1, uvria_FTSstring(0xa95), texto, 0, NULL, 0, 128, true);
    }
    if (botao == BOTAO_VOLTA) volta_ao_geral();
}

/* _ZN17CFESSeasonStadium7ProcessEv @00259228
 * O setor -1 (nenhum) só aparece quando o toque na vista geral desfaz a escolha; por isso o teste começa sempre num setor de verdade.
*/
void uvria_CFESSeasonStadium_Process(uvria_CFEPanelScreen *este)
{
    if (uvria_CFESSeasonStadium_ms_tCreditExchangeTypeInfo.confirmada) {
        uvria_CFESSeasonStadium_ConfirmConstruction(uvria_CFESSeasonStadium_ms_bConstructingCurrentSection);
        uvria_CFESSeasonStadium_ms_tCreditExchangeTypeInfo.confirmada = false;
    }
    if (uvria_CFESSeasonStadium_ms_bStadiumNameUpdated) {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(este, 0, 0);
        uvria_CFEPanel_SetTitle(painel, uvria_CSeason_GetStadiumInfo()->config.nome);
        uvria_CFESSeasonStadium_ms_bStadiumNameUpdated = false;
    }
    uvria_CFEPanelScreen_Process(este);
    uvria_CFEComponent *vista = &uvria_CFESSeasonStadium_ms_p3DStadium->peca;
    bool tocou = vista->vt->Process(vista);
    if (uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu) {
        uvria_CFEComponent *menu = &uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca;
        menu->vt->Process(menu);
        int32_t passo;
        if (uvria_CFEMenu_OptionChanged(uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu, &passo, -1)) troca_modelo(passo);
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.ajuda);
    if (botao == BOTAO_AJUDA) {
        const uvria_letra *titulo = uvria_FTSstring(0x1c3);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(0x30a), 0, NULL, 0, 0, true);
    }
    switch (uvria_CFESSeasonStadium_ms_eMode) {
    case UVRIA_ESTADIO_GERAL: modo_geral(este, botao); break;
    case UVRIA_ESTADIO_SETOR: modo_setor(botao); break;
    case UVRIA_ESTADIO_NOME: {
        uvria_CFEComponent *teclado = &uvria_CFESSeasonStadium_ms_pKeyboard->peca;
        teclado->vt->Process(teclado);
        if (!uvria_CFESSeasonStadium_ms_pKeyboard->mostra_teclado) uvria_CFESSeasonStadium_KeyboardFinishedCB();
        break;
    }
    case UVRIA_ESTADIO_GRAMADO: modo_gramado(botao); break;
    }
    if (uvria_CFESSeasonStadium_ms_eCurrentStadiumSection != -1 && !tocou && !uvria_CFESSeasonStadium_ms_bConstructingCurrentSection) return;
    if (!uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu) return;
    mostra_peca(&uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu->peca, false);
    uvria_CFESSeasonStadium_ms_pActiveModelSelectMenu = NULL;
    if (tocou) {
        mostra_peca(&uvria_CFESSeasonStadium_ms_pResetButton->peca, false);
        uvria_CFESSeasonStadium_ms_pResetButton->habilitado = false;
    }
}
