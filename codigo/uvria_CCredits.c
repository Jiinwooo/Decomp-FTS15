/* Os créditos do jogador: ganhar, gastar, a animação do número na tela e o prêmio diário. */
#include "uvria_CConfig.h"
#include "uvria_CMyProfile.h"
#include "uvria_CSeasonSchedule.h"
#include "uvria_CXmlUtil.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"
#include "uvria_XGSFont.h"

typedef struct uvria_CTournament uvria_CTournament;
typedef struct {
    uint8_t desconhecido_0[0x1d + UVRIA_PONTEIROS(2)];
    bool liga;                                                  /* 0x1d, nome provável */
    uint8_t desconhecido_1e[2];
} uvria_TTournamentHardCodedInfo;
UVRIA_TAMANHO32(uvria_TTournamentHardCodedInfo, 0x20);
typedef struct { float largura, fase; } uvria_NumeroCreditos;
enum { UVRIA_ANIMA_PARADO, UVRIA_ANIMA_GANHOU, UVRIA_ANIMA_GASTOU };
enum { UVRIA_EVENTO_PRIMEIRO_GASTO = 0x35, UVRIA_EVENTO_GASTO, UVRIA_EVENTO_PREMIO_DIARIO = 0x3a };
enum { UVRIA_COMPRA_TREINADOR = 3, UVRIA_SOM_CREDITO = 0x25, UVRIA_PARTICULA_CREDITO = 3 };

UVRIA_JOGO(_ZN8CCredits20ms_iPurchasedCreditsE) extern int32_t uvria_CCredits_ms_iPurchasedCredits;
UVRIA_JOGO(_ZN8CCredits23ms_iLastCreditAwardTimeE) extern int32_t uvria_CCredits_ms_iLastCreditAwardTime;
UVRIA_JOGO(_ZN8CCredits15ms_fAnimCreditsE) extern float uvria_CCredits_ms_fAnimCredits;
UVRIA_JOGO(_ZN8CCredits21ms_fAnimCreditsAdjustE) extern float uvria_CCredits_ms_fAnimCreditsAdjust;
UVRIA_JOGO(_ZN8CCredits13ms_eAnimStateE) extern int32_t uvria_CCredits_ms_eAnimState;
UVRIA_JOGO(_ZN8CCredits12ms_fCreditsXE) extern float uvria_CCredits_ms_fCreditsX;
UVRIA_JOGO(_ZN8CCredits11ms_bDisableE) extern bool uvria_CCredits_ms_bDisable;
UVRIA_JOGO(_ZN8CCredits12ms_fAnimTimeE) extern float uvria_CCredits_ms_fAnimTime;
UVRIA_JOGO(_ZN8CCredits8ms_tRectE) extern uvria_TRect uvria_CCredits_ms_tRect;
UVRIA_JOGO(dado_00716474) extern uvria_NumeroCreditos uvria_CCredits_numero;     /* a largura vai chegando aos poucos */
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CCredits12ms_fCreditsYE) extern float uvria_CCredits_ms_fCreditsY;
UVRIA_JOGO(_ZN8CCredits22ms_bDuringMatchCreditsE) extern bool uvria_CCredits_ms_bDuringMatchCredits;
UVRIA_JOGO(_ZN8CCredits33ms_bCheckedForAwardingFreeCreditsE) extern bool uvria_CCredits_ms_bCheckedForAwardingFreeCredits;
UVRIA_JOGO(_ZN8CCredits38ms_bDisplayingAwardedFreeCreditsMsgBoxE) extern bool uvria_CCredits_ms_bDisplayingAwardedFreeCreditsMsgBox;
UVRIA_JOGO(_ZN8CCredits34ms_bDisplayingWelcomeCreditsMsgBoxE) extern bool uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox;
UVRIA_JOGO(_ZN8CCredits20ms_iNotificationDaysE) extern int32_t uvria_CCredits_ms_iNotificationDays;
UVRIA_JOGO(_ZN8CCredits21ms_iNotificationHoursE) extern int32_t uvria_CCredits_ms_iNotificationHours;
UVRIA_JOGO(_ZN8CCredits23ms_iNotificationMinutesE) extern int32_t uvria_CCredits_ms_iNotificationMinutes;
UVRIA_JOGO(_ZN8CCredits23ms_iNotificationSecondsE) extern int32_t uvria_CCredits_ms_iNotificationSeconds;
UVRIA_JOGO(_ZN8CCredits20ms_sNotificationTextE) extern char uvria_CCredits_ms_sNotificationText[0x80];
UVRIA_JOGO(_ZN8CCredits22ms_iNotificationRewardE) extern int32_t uvria_CCredits_ms_iNotificationReward;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t alinhamento);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t fundo);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *formato,...);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb,float fator);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *formato,...);
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(sCreditTriggerFlurryStrings) extern const uvria_letra *uvria_sCreditTriggerFlurryStrings[11];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(FE_bMultiTaskedOut) extern bool uvria_FE_bMultiTaskedOut;
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_TTournamentHardCodedInfo uvria_MC_tTournamentHardCodedInfo[64];
UVRIA_JOGO(_ZN7CConfig15ms_bInitialisedE) extern bool uvria_CConfig_ms_bInitialised;
UVRIA_JOGO(_ZN22CFESCoachingSelectType22ms_bAskToRenewContractE) extern bool uvria_CFESCoachingSelectType_ms_bAskToRenewContract;
UVRIA_JOGO(_ZN22CFESCoachingSelectType15ms_bReturnToHubE) extern bool uvria_CFESCoachingSelectType_ms_bReturnToHub;

UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t qual);
UVRIA_JOGO(_ZN7CConfig24GetCreditRechargeSecondsEv) extern int32_t uvria_CConfig_GetCreditRechargeSeconds(void);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN10CMyProfile10SetCreditsEi) extern void uvria_CMyProfile_SetCredits(uvria_CMyProfile *este, int32_t creditos);
UVRIA_JOGO(_ZN10CMyProfile10AddCreditsEi) extern void uvria_CMyProfile_AddCredits(uvria_CMyProfile *este, int32_t quantos);
UVRIA_JOGO(_ZN10CMyProfile15GetCreditsSpentEv) extern int32_t uvria_CMyProfile_GetCreditsSpent(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN10CMyProfile15IncCreditsSpentEi) extern void uvria_CMyProfile_IncCreditsSpent(uvria_CMyProfile *este, int32_t quantos);
UVRIA_JOGO(_ZN10CMyProfile16IncCreditsEarnedEi) extern void uvria_CMyProfile_IncCreditsEarned(uvria_CMyProfile *este, int32_t quantos);
UVRIA_JOGO(_ZN10CMyProfile11SetUserTypeE9EUserTypeb) extern void uvria_CMyProfile_SetUserType(uvria_CMyProfile *este, int32_t tipo, bool grava);
UVRIA_JOGO(_ZN10CMyProfile13IsInitialisedEv) extern bool uvria_CMyProfile_IsInitialised(void);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *este);
UVRIA_JOGO(_ZN12CUnlockables11SaveCreditsEv) extern void uvria_CUnlockables_SaveCredits(void);
UVRIA_JOGO(_ZN14CXGSServerTime11GetDateTimeEbb) extern int32_t uvria_CXGSServerTime_GetDateTime(bool a, bool b);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN10CFEEffects20InitParticleFountainEff11EFEParticlei) extern void uvria_CFEEffects_InitParticleFountain(float x, float y, int32_t particula, int32_t quantas);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN7CSeason21GetPrevActiveUserTurnEv) extern int32_t uvria_CSeason_GetPrevActiveUserTurn(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentEi) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_turno(int32_t turno);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN7CSeason16GetTurnMatchInfoER17TScheduleTurnInfoi) extern void uvria_CSeason_GetTurnMatchInfo(uvria_TTurnInfo *info, int32_t turno);
UVRIA_JOGO(_ZN11CTournament10DidTeamWinEi) extern bool uvria_CTournament_DidTeamWin(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN11CTournament12GetNumRoundsEv) extern int32_t uvria_CTournament_GetNumRounds(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_Z22MCU_GetTournamentIndex18EScheduleMatchType) extern int32_t uvria_MCU_GetTournamentIndex(uint32_t jogos);
UVRIA_JOGO(_Z20MCU_IsDomesticLeague13ETournamentID) extern bool uvria_MCU_IsDomesticLeague(int32_t torneio);
UVRIA_JOGO(_ZN8CFESShop7ConnectEPFvvE) extern void uvria_CFESShop_Connect(void (*depois)(void));
UVRIA_JOGO(_ZN12CFESMainMenu12FTSWelcomeCBEiPv) extern bool uvria_CFESMainMenu_FTSWelcomeCB(int32_t escolha, void *dados);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(
    bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo,
    const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool modal);

/* _ZN8CCredits4InitEv @001c35fc */
void uvria_CCredits_Init(void) {}
/* _ZN8CCredits8ShutdownEv @001c3600 */
void uvria_CCredits_Shutdown(void) {}

/* _ZN8CCredits14SetAnimCreditsEv @001c4554 */
void uvria_CCredits_SetAnimCredits(void) { uvria_CCredits_ms_fAnimCredits = (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile); }

/* _ZN8CCredits11SetDefaultsEv @001c3604 */
void uvria_CCredits_SetDefaults(void)
{
    uvria_CMyProfile_SetCredits(&uvria_MP_cMyProfile, uvria_CConfig_GetVar(UVRIA_VAR_CREDITOS_INICIAIS));
    uvria_CCredits_ms_fAnimCredits = (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
    uvria_CCredits_ms_iPurchasedCredits = 0;
    uvria_CCredits_ms_iLastCreditAwardTime = uvria_CXGSServerTime_GetDateTime(true, true);
    uvria_CCredits_ms_fAnimCredits = (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
}
/* _ZN8CCredits19SetPurchasedCreditsEi @001c36e8 */
void uvria_CCredits_SetPurchasedCredits(int32_t quantos)
{
    uvria_CCredits_ms_iPurchasedCredits = quantos;
    if (quantos) uvria_CMyProfile_SetUserType(&uvria_MP_cMyProfile, UVRIA_USUARIO_PAGO, true);
}
/* a animação leva 60 quadros até o valor novo */
static void uvria_anima_creditos(void)
{
    uvria_CCredits_ms_fAnimCreditsAdjust = ((float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) - uvria_CCredits_ms_fAnimCredits) / 60.0f;
}
/* _ZN8CCredits15SubtractCreditsEi @001c3730 : ao gastar, o número muda na hora (a diferença a animar dá zero)
*/
void uvria_CCredits_SubtractCredits(int32_t quantidade)
{
    if (uvria_CMyProfile_GetCreditsSpent(&uvria_MP_cMyProfile) == 0)
        uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_PRIMEIRO_GASTO, false, uvria_sCreditTriggerFlurryStrings[uvria_CREDITS_eSpendTrigger], uvria_aEvents[UVRIA_EVENTO_PRIMEIRO_GASTO]);
    uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_GASTO, false, uvria_sCreditTriggerFlurryStrings[uvria_CREDITS_eSpendTrigger], uvria_aEvents[UVRIA_EVENTO_GASTO]);
    uvria_CMyProfile_IncCreditsSpent(&uvria_MP_cMyProfile, quantidade);
    uvria_CCredits_ms_eAnimState = UVRIA_ANIMA_GASTOU;
    int32_t resto = (int32_t)((uint32_t)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) - (uint32_t)quantidade);
    uvria_CMyProfile_SetCredits(&uvria_MP_cMyProfile, resto < 0 ? 0 : resto);
    uvria_CCredits_SetAnimCredits();
    uvria_anima_creditos();
    uvria_CUnlockables_SaveCredits();
}
/* _ZN8CCredits10AddCreditsEibbb @001c387c : terceiro parâmetro sem uso */
void uvria_CCredits_AddCredits(int32_t quantos, bool comprados, bool c, bool particulas)
{
    (void)c;
    if (quantos < 1) return;
    if (comprados) {
        uvria_CCredits_ms_eAnimState = UVRIA_ANIMA_GANHOU;
        uvria_CMyProfile_AddCredits(&uvria_MP_cMyProfile, quantos);
        uvria_CCredits_ms_iPurchasedCredits = (int32_t)((uint32_t)uvria_CCredits_ms_iPurchasedCredits + (uint32_t)quantos);
        if (uvria_CCredits_ms_iPurchasedCredits) uvria_CMyProfile_SetUserType(&uvria_MP_cMyProfile, UVRIA_USUARIO_PAGO, true);
    } else {
        uvria_CMyProfile_IncCreditsEarned(&uvria_MP_cMyProfile, quantos);
        uvria_CCredits_ms_eAnimState = UVRIA_ANIMA_GANHOU;
        uvria_CMyProfile_AddCredits(&uvria_MP_cMyProfile, quantos);
    }
    uvria_anima_creditos();
    uvria_CUnlockables_SaveCredits();
    if (particulas) uvria_CFEEffects_InitParticleFountain(uvria_CCredits_ms_fCreditsX, uvria_CCredits_ms_fCreditsY, UVRIA_PARTICULA_CREDITO, quantos);
    uvria_CCredits_ms_bDuringMatchCredits = false;
    uvria_SNDFE_PlaySFX(UVRIA_SOM_CREDITO, 1.0f);
}
/* _ZN8CCredits16GetRenderCreditsEv @001c3a54 : o número que aparece agora; anda um passo por quadro até o valor certo
*/
int32_t uvria_CCredits_GetRenderCredits(void)
{
    if (uvria_CCredits_ms_fAnimCreditsAdjust == 0.0f) return uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
    float mostrado = uvria_CCredits_ms_fAnimCredits;
    if (mostrado < (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) {
        mostrado = uvria_CCredits_ms_fAnimCredits += uvria_CCredits_ms_fAnimCreditsAdjust;
        uvria_CCredits_ms_fAnimCredits = uvria_XMATH_ClampFloat(mostrado, mostrado, (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile));
    } else {
        mostrado = uvria_CCredits_ms_fAnimCredits;
        if (mostrado > (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) {
            mostrado = uvria_CCredits_ms_fAnimCredits += uvria_CCredits_ms_fAnimCreditsAdjust;
            float minimo = (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
            uvria_CCredits_ms_fAnimCredits = uvria_XMATH_ClampFloat(mostrado, minimo, uvria_CCredits_ms_fAnimCredits);
        }
    }
    mostrado = uvria_CCredits_ms_fAnimCredits;
    if (mostrado == (float)uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) uvria_CCredits_ms_fAnimCreditsAdjust = 0.0f;
    return (int32_t)uvria_CCredits_ms_fAnimCredits;
}
/* _ZN8CCredits19GetTournamentRewardE13ETournamentID @001c3fd0 : liga paga pela posição (com menos de 20 rodadas, a tabela começa 10 abaixo); copa, só ao campeão
*/
int32_t uvria_CCredits_GetTournamentReward(int32_t torneio)
{
    if (uvria_MC_tTournamentHardCodedInfo[torneio].liga) {
        if (!uvria_MCU_IsDomesticLeague(torneio)) return 0;
        uvria_CTournament *liga = uvria_CSeason_GetSpecificTournament_turno(uvria_CSeason_GetPrevActiveUserTurn());
        int32_t rodadas = uvria_CTournament_GetNumRounds(liga);
        int32_t posicao = uvria_CTournament_GetTeamLeaguePos(liga, uvria_CSeason_GetUserTeamID());
        if (rodadas < 20) posicao = (int32_t)((uint32_t)posicao + 10);
        return uvria_CConfig_GetVar((int32_t)((uint32_t)uvria_XMATH_Clamp(posicao, 0, 23) + UVRIA_VAR_PREMIO_LIGA));
    }
    int32_t turno = uvria_CSeason_GetPrevActiveUserTurn();
    uvria_CTournament *copa = uvria_CSeason_GetSpecificTournament_turno(turno);
    if (!uvria_CTournament_DidTeamWin(copa, uvria_CSeason_GetUserTeamID())) return 0;
    uvria_TTurnInfo info;
    uvria_CSeason_GetTurnMatchInfo(&info, turno);
    int32_t qual = uvria_MCU_GetTournamentIndex(info.jogos);
    return uvria_CConfig_GetVar(qual == 6 || qual == 12 ? UVRIA_VAR_PREMIO_COPA_MAIOR : UVRIA_VAR_PREMIO_COPA);
}
/* _ZN8CCredits24NotEnoughCreditsCallbackEiPv @001c40c4 */
bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha, void *dados)
{
    (void)dados;
    if (escolha == 0) {
        uvria_CFESShop_Connect(0);
    } else if (uvria_CREDITS_ePurchaseTrigger == UVRIA_COMPRA_TREINADOR) {
        uvria_CFESCoachingSelectType_ms_bAskToRenewContract = false;
        uvria_CFESCoachingSelectType_ms_bReturnToHub = true;
    }
    return true;
}
/* _ZN8CCredits14AwardCreditsCBEiPv @001c4430 : a quantidade vem dentro do ponteiro */
bool uvria_CCredits_AwardCreditsCB(int32_t escolha, void *quantos)
{
    (void)escolha;
    uvria_CCredits_AddCredits((int32_t)(intptr_t)quantos, false, false, true);
    uvria_MP_cMyProfile.credito_gratis_na_tela = false;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    uvria_CCredits_ms_bDisplayingAwardedFreeCreditsMsgBox = false;
    uvria_CCredits_ms_iLastCreditAwardTime = uvria_CXGSServerTime_GetDateTime(true, true);
    uvria_CUnlockables_SaveCredits();
    return false;
}
/* _ZN8CCredits21CheckAwardFreeCreditsEv @001c4140 : o prêmio de quem volta depois do prazo de recarga
*/
void uvria_CCredits_CheckAwardFreeCredits(void)
{
    uvria_letra premio[256], aviso[256];
    bool pronto = uvria_CMyProfile_IsInitialised();
    if (uvria_CCredits_ms_bCheckedForAwardingFreeCredits || !pronto || !uvria_CConfig_ms_bInitialised) return;
    if (uvria_MP_cMyProfile.desconhecido_14 == 1 && !uvria_FE_bMultiTaskedOut) return;
    int32_t passou = uvria_CXGSServerTime_GetDateTime(true, true) - uvria_CCredits_ms_iLastCreditAwardTime;
    if (passou > 0 && passou > uvria_CConfig_GetCreditRechargeSeconds()) {
        int32_t quantos = uvria_CConfig_GetVar(UVRIA_VAR_CREDITOS_GRATIS);
        int32_t dias = 0;
        while (dias < 40 && passou >= uvria_CConfig_GetCreditRechargeSeconds()) {
            passou -= uvria_CConfig_GetCreditRechargeSeconds();
            dias++;
        }
        if (dias < 40) uvria_xsprintf_c(aviso, "%i days", dias);
        else uvria_xsprintf_c(aviso, "40+ days");
        uvria_FootballAnalytics_LogEvent_valor(UVRIA_EVENTO_PREMIO_DIARIO, false, aviso, uvria_aEvents[UVRIA_EVENTO_PREMIO_DIARIO]);
        uvria_xsprintf(premio, uvria_FTSstring(0x75d), quantos);
        uvria_xsprintf(aviso, uvria_FTSstring(0x9cf), premio);
        if (uvria_CCredits_ms_bDisplayingAwardedFreeCreditsMsgBox) uvria_CCredits_AwardCreditsCB(0, (void *)(intptr_t)quantos);
        if (uvria_CCredits_ms_bDisplayingWelcomeCreditsMsgBox) uvria_CFESMainMenu_FTSWelcomeCB(0, 0);
        uvria_MP_cMyProfile.credito_gratis_na_tela = true;
        uvria_CCredits_ms_bDisplayingAwardedFreeCreditsMsgBox = true;
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_AwardCreditsCB, (void *)(intptr_t)quantos, 0, uvria_FTSstring(0x23d), aviso, 0, 0, 0, 128, false);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    uvria_CCredits_ms_bCheckedForAwardingFreeCredits = true;
}
/* _ZN8CCredits22SetLastCreditAwardTimeEib @001c44a8 */
void uvria_CCredits_SetLastCreditAwardTime(int32_t quando, bool grava)
{
    uvria_CCredits_ms_iLastCreditAwardTime = quando;
    if (grava) uvria_CUnlockables_SaveCredits();
}
/* _ZN8CCredits19SetNotificationInfoEiiiiPci @001c44d0 */
void uvria_CCredits_SetNotificationInfo(int32_t dias, int32_t horas, int32_t minutos, int32_t segundos, const char *texto, int32_t premio)
{
    uvria_CCredits_ms_iNotificationDays = dias;
    uvria_CCredits_ms_iNotificationHours = horas;
    uvria_CCredits_ms_iNotificationMinutes = minutos;
    uvria_CCredits_ms_iNotificationSeconds = segundos;
    strcpy(uvria_CCredits_ms_sNotificationText, texto);
    uvria_CCredits_ms_iNotificationReward = premio;
}
/* _ZN8CCredits13RenderCreditsEffbf @001c3c1c : a moeda pulsa enquanto o número anda; a original ainda busca dot.png e star.png e calcula três senos que não usa
*/
void uvria_CCredits_RenderCredits(float x, float y, bool a, float alfa)
{
    (void)a;
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xffffffff, alfa);
    float tamanho = 16.0f;
    if (uvria_CCredits_ms_eAnimState == UVRIA_ANIMA_GANHOU || uvria_CCredits_ms_eAnimState == UVRIA_ANIMA_GASTOU) {
        float pulso = sinf(uvria_CCredits_ms_fAnimTime) * 4.0f;
        uvria_CCredits_ms_fAnimTime += 0.1f;
        tamanho = uvria_CCredits_ms_eAnimState == UVRIA_ANIMA_GANHOU ? pulso + 16.0f : 16.0f - pulso;
        if (uvria_CCredits_ms_fAnimTime >= 6.28318548f) { uvria_CCredits_ms_fAnimTime = 0.0f; uvria_CCredits_ms_eAnimState = UVRIA_ANIMA_PARADO; }
    }
    if (uvria_CCredits_ms_bDisable) return;
    uvria_letra texto[64];
    uvria_xsprintf_c(texto, "%i", uvria_CCredits_GetRenderCredits());
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xff242424, alfa), 0);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);
    uvria_FESU_SetFontScale(1.5f, 1.5f);
    uvria_MedidasFonte medidas = uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
    float largura = medidas.largura;
    if (uvria_CCredits_numero.largura != 0.0f) largura += (uvria_CCredits_numero.largura - largura) * 7.0f * 0.125f;
    uvria_CCredits_numero.largura = largura;
    uvria_CCredits_ms_fCreditsY = y + 3.0f;
    uvria_CCredits_ms_fCreditsX = (uvria_CContext_s_fViewportWidth * 0.25f - 1.0f - 14.0f - largura) * 0.5f + x;
    uvria_XGSFont_PrintfUnicode(uvria_CCredits_ms_fCreditsX + 14.0f + 4.0f, (20.0f - medidas.altura) * 0.5f + y, texto);
    uvria_Imagem_2d moeda, ponto, estrela;
    uvria_FETU_GetImage(&moeda, "fe_credit.png", false, -1, false, false);
    uvria_FETU_GetImage(&ponto, "dot.png", false, -1, false, false);
    uvria_FETU_GetImage(&estrela, "star.png", false, -1, false, false);
    float meio_x = uvria_CCredits_ms_fCreditsX + 7.0f, meio_y = uvria_CCredits_ms_fCreditsY + 7.0f;
    uvria_FTS2D_SetBlendAdditive();
    uvria_FTS2D_SetBlendModulate();
    uvria_FTS2D_DrawTexScaleCol_imagem(&moeda, meio_x - tamanho * 0.5f, meio_y - tamanho * 0.5f, tamanho, tamanho, cor);
    uvria_XMATH_SetupRect(&uvria_CCredits_ms_tRect, x, y, uvria_CContext_s_fViewportWidth * 0.25f - 1.0f, 20.0f);
    uvria_CCredits_numero.fase += 0.08f;
}
