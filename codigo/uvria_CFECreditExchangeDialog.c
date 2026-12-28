/* A caixa de diálogo da troca de moedas por dinheiro do clube, com a confirmação. */
#include "uvria_CFECreditExchange.h"
#include "uvria_CMyProfile.h"
#include "uvria_CContext_16.h"

UVRIA_JOGO(_ZN23CFECreditExchangeDialog16ms_pInvestButtonE) extern uvria_Botao_da_troca *uvria_CFECreditExchangeDialog_investir;
UVRIA_JOGO(_ZN23CFECreditExchangeDialog16ms_pCancelButtonE) extern uvria_Botao_da_troca *uvria_CFECreditExchangeDialog_cancelar;
UVRIA_JOGO(_ZN23CFECreditExchangeDialog21ms_pExchangeComponentE) extern uvria_CFECreditExchange *uvria_CFECreditExchangeDialog_troca;
UVRIA_JOGO(_ZN23CFECreditExchangeDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFECreditExchangeDialog_caixa;
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ms_tRectE) extern uvria_TRect uvria_CFECreditExchangeDialog_area;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_16 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN13CFESSeasonHub15ms_bResetMyClubE) extern bool uvria_CFESSeasonHub_ms_bResetMyClub;
UVRIA_JOGO(_ZN16CFESSeasonMyClub15ms_bResetMyClubE) extern bool uvria_CFESSeasonMyClub_ms_bResetMyClub;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(sInvestmentFlurryStrings) extern const uvria_letra *uvria_sInvestmentFlurryStrings[10];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r, float x, float y, float largura, float altura);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este, float valor);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este, float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este, float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este, float valor);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_Botao_da_troca *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_Botao_da_troca *este, const uvria_letra *texto, float x, float y, float largura, float altura, uint32_t cor, bool a, bool b);
UVRIA_JOGO(_ZN17CFECreditExchangeC1EP23TCreditExchangeTypeInfo) extern uvria_CFECreditExchange *uvria_CFECreditExchange_cria(uvria_CFECreditExchange *este, const uvria_Motivo_da_troca *motivo);
UVRIA_JOGO(_ZN17CFECreditExchange4InitEb) extern void uvria_CFECreditExchange_Init(uvria_CFECreditExchange *este, bool texto_escuro);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t moeda, int32_t precisao, bool sinal);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t opcao, uvria_letra *entrada, int32_t limite, int32_t largura, bool fechar);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN17CManagerModeStats25CheckForLargestInvestmentEi) extern void uvria_CManagerModeStats_CheckForLargestInvestment(void *numeros, int32_t quantia);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(void *este, int32_t feito, bool completo, bool grava);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo17SetInvestedInClubEv) extern void uvria_CSeasonMonthlyInfo_SetInvestedInClub(void *mes);
UVRIA_JOGO(_ZN7CSeason8AddMoneyE11EIncomeTypeibbb) extern void uvria_CSeason_AddMoney(int32_t tipo, int32_t valor, bool salvar, bool efeito, bool so_dinheiro);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary19SetSetupIncomeTableEb) extern void uvria_CFESSeasonFinanceSummary_SetSetupIncomeTable(bool refaz);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);

enum { TELA_CENTRAL = 0x2a, TELA_FINANCAS = 0x2e, TELA_MEU_CLUBE = 0x35 };
enum { GASTO_INVESTIMENTO = 4, RECEITA_INVESTIMENTO = 6, FEITO_INVESTIU = 0x19, EVENTO_INVESTIU = 0x34, SOM_DINHEIRO = 0x27 };

typedef struct { uint8_t vazio; } uvria_CFECreditExchangeDialog;       /* só tem dados estáticos */

/* _ZN23CFECreditExchangeDialogC1Ev @001dfdec */
uvria_CFECreditExchangeDialog *uvria_CFECreditExchangeDialog_cria(uvria_CFECreditExchangeDialog *este)
{
    uvria_CFECreditExchangeDialog_investir = NULL;
    uvria_CFECreditExchangeDialog_cancelar = NULL;
    uvria_CFECreditExchangeDialog_troca = NULL;
    uvria_CFECreditExchangeDialog_caixa = NULL;
    return este;
}

/* _ZN23CFECreditExchangeDialogD2Ev @001dfe44 */
uvria_CFECreditExchangeDialog *uvria_CFECreditExchangeDialog_destroi(uvria_CFECreditExchangeDialog *este) { return este; }

/* Converte para inteiro como o processador: sem número vira zero e o que não cabe para no limite. */
static int32_t inteiro(float x)
{
    if (x != x) return 0;
    if (x >= 2147483648.0f) return INT32_MAX;
    if (x <= -2147483648.0f) return INT32_MIN;
    return (int32_t)x;
}

static int32_t largura_da_caixa(void)
{
    float w = uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp(inteiro(w - 160.0f), inteiro(w * 0.5f), inteiro(uvria_CContext_s_fViewportHeight));
}

static void poe_x(uvria_CFEComponent *peca, float x)
{
    uvria_CFEComponent_SetDrawX(peca, x);
    uvria_CFEComponent_SetTouchX(peca, x);
}

static void poe_y(uvria_CFEComponent *peca, float y)
{
    uvria_CFEComponent_SetDrawY(peca, y);
    uvria_CFEComponent_SetTouchY(peca, y);
}

static void posiciona_caixa(uvria_CMessageBox *caixa)
{
    void (*SetW)(uvria_CFEComponent *, float) = caixa->peca.vt->SetW;
    uvria_CFECreditExchangeDialog_caixa = caixa;
    SetW(&caixa->peca, (float)largura_da_caixa());
    uvria_CFEComponent *peca = &uvria_CFECreditExchangeDialog_caixa->peca;
    float meio = uvria_CContext_s_fViewportWidth * 0.5f;
    poe_x(peca, meio - (float)(largura_da_caixa() / 2));
    peca = &uvria_CFECreditExchangeDialog_caixa->peca;
    peca->vt->SetH(peca, 220.0f);
    peca = &uvria_CFECreditExchangeDialog_caixa->peca;
    float tela = uvria_CContext_s_fViewportHeight;
    poe_y(peca, tela * 0.5f - uvria_CFEComponent_GetDrawH(peca) * 0.5f);
    float x = uvria_CFEComponent_GetDrawX(&uvria_CFECreditExchangeDialog_caixa->peca);
    float y = uvria_CFEComponent_GetDrawY(&uvria_CFECreditExchangeDialog_caixa->peca);
    float w = uvria_CFEComponent_GetDrawW(&uvria_CFECreditExchangeDialog_caixa->peca);
    float h = uvria_CFEComponent_GetDrawH(&uvria_CFECreditExchangeDialog_caixa->peca);
    uvria_XMATH_SetupRect(&uvria_CFECreditExchangeDialog_area, x, y, w, h);
}

static void cria_troca(void)
{
    const uvria_TRect *r = &uvria_CFECreditExchangeDialog_area;
    uvria_CFECreditExchange *troca = uvria_novo(sizeof *troca, 0, 0);
    uvria_CFECreditExchange_cria(troca, uvria_CFECreditExchangeDialog_caixa->dados);
    uvria_CFECreditExchangeDialog_troca = troca;
    poe_x(&troca->peca, r->x);
    poe_y(&uvria_CFECreditExchangeDialog_troca->peca, r->y);
    uvria_CFEComponent *peca = &uvria_CFECreditExchangeDialog_troca->peca;
    peca->vt->SetW(peca, r->largura);
    peca = &uvria_CFECreditExchangeDialog_troca->peca;
    peca->vt->SetH(peca, r->altura);
    uvria_CFECreditExchange_Init(uvria_CFECreditExchangeDialog_troca, true);
}

/* _ZN23CFECreditExchangeDialog4InitEP11CMessageBox @001dfe48
*/
void uvria_CFECreditExchangeDialog_Init(uvria_CMessageBox *caixa)
{
    const uvria_TRect *r = &uvria_CFECreditExchangeDialog_area;
    posiciona_caixa(caixa);
    cria_troca();
    float x = r->x, w = r->largura;
    uvria_Botao_da_troca *botao = uvria_novo(sizeof *botao, 0, 0);
    uvria_CFEButton_cria(botao);
    uvria_CFECreditExchangeDialog_cancelar = botao;
    float metade = (w - 8.0f) * 0.5f;
    const uvria_letra *rotulo = uvria_FTSstring(0xe7);
    float y = (((r->y + r->altura) - 30.0f) - 2.0f) - 2.0f;
    uvria_CFEButton_Setup(botao, rotulo, x + 2.0f, y, metade, 30.0f, 0xff1c619fu, false, false);
    uvria_CFECreditExchangeDialog_troca->cancelar = uvria_CFECreditExchangeDialog_cancelar;
    uvria_CFECreditExchangeDialog_cancelar->ligado = true;
    x = r->x;
    w = r->largura;
    botao = uvria_novo(sizeof *botao, 0, 0);
    uvria_CFEButton_cria(botao);
    uvria_CFECreditExchangeDialog_investir = botao;
    rotulo = uvria_FTSstring(0x908);
    y = (((r->y + r->altura) - 30.0f) - 2.0f) - 2.0f;
    uvria_CFEButton_Setup(botao, rotulo, ((x + w) - 2.0f) - metade, y, metade, 30.0f, 0xff1c619fu, false, false);
    uvria_CFECreditExchangeDialog_troca->investir = uvria_CFECreditExchangeDialog_investir;
    uvria_CFECreditExchangeDialog_investir->ligado = uvria_CFECreditExchangeDialog_troca->maximo != 0;
}

/* _ZN23CFECreditExchangeDialog6RenderEPv @001e01fc
*/
void uvria_CFECreditExchangeDialog_Render(void *dados)
{
    (void)dados;
    uvria_CFECreditExchange *troca = uvria_CFECreditExchangeDialog_troca;
    uvria_CFEComponent *caixa = &uvria_CFECreditExchangeDialog_caixa->peca;
    troca->desvio_y = caixa->vt->GetYOffset(caixa);
    uvria_CFEComponent *peca = &uvria_CFECreditExchangeDialog_troca->peca;
    peca->vt->Render(peca);
}

/* _ZN23CFECreditExchangeDialog7ProcessEv @001e0250
*/
int32_t uvria_CFECreditExchangeDialog_Process(void)
{
    uvria_letra texto[256];
    uvria_CFEComponent *peca = &uvria_CFECreditExchangeDialog_troca->peca;
    /* O Process da troca devolve também -1, além dos estados 0 e 1. */
    int32_t (*processa)(uvria_CFECreditExchange *);
    memcpy(&processa, &peca->vt->Process, sizeof processa);
    int32_t resposta = processa(uvria_CFECreditExchangeDialog_troca);
    if (resposta == -1) return 1;
    if (resposta != 1) return 0;
    bool dinheiro_antes = uvria_MP_cMyProfile.opcoes.idioma == 8;
    const uvria_letra *formato = uvria_FTSstring(0x976);
    uvria_CFECreditExchange *troca = uvria_CFECreditExchangeDialog_troca;
    int32_t moedas = troca->moedas;
    const uvria_letra *dinheiro = uvria_FESU_GetMoneyString(troca->dinheiro, -1, -1, -1, true);
    if (dinheiro_antes) uvria_xsprintf(texto, formato, dinheiro, uvria_CFECreditExchangeDialog_troca->moedas);
    else uvria_xsprintf(texto, formato, moedas, dinheiro);
    uvria_CFECreditExchangeDialog_caixa->selecao = 0;
    return 1;
}

/* _ZN23CFECreditExchangeDialog8ShutdownEv @001e037c
*/
void uvria_CFECreditExchangeDialog_Shutdown(void)
{
    if (uvria_CFECreditExchangeDialog_troca) {
        uvria_CFECreditExchangeDialog_troca->peca.vt->destroi_e_apaga(&uvria_CFECreditExchangeDialog_troca->peca);
        uvria_CFECreditExchangeDialog_troca = NULL;
    }
    if (uvria_CFECreditExchangeDialog_investir) {
        uvria_CFECreditExchangeDialog_investir->peca.vt->destroi_e_apaga(&uvria_CFECreditExchangeDialog_investir->peca);
        uvria_CFECreditExchangeDialog_investir = NULL;
    }
    if (uvria_CFECreditExchangeDialog_cancelar) {
        uvria_CFECreditExchangeDialog_cancelar->peca.vt->destroi_e_apaga(&uvria_CFECreditExchangeDialog_cancelar->peca);
        uvria_CFECreditExchangeDialog_cancelar = NULL;
    }
}

static void investe(int32_t moedas, int32_t dinheiro)
{
    int32_t faixa = moedas == UVRIA_TROCA_MAXIMO ? 9 : moedas / 500;
    uvria_FootballAnalytics_LogEvent_valor(EVENTO_INVESTIU, false, uvria_sInvestmentFlurryStrings[faixa], uvria_aEvents[EVENTO_INVESTIU]);
    uvria_CManagerModeStats_CheckForLargestInvestment(&uvria_MP_cMyProfile.estatisticas.treinador, dinheiro);
    uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.conquistas, FEITO_INVESTIU, true, true);
    uvria_CREDITS_eSpendTrigger = GASTO_INVESTIMENTO;
    uvria_CCredits_SubtractCredits(moedas);
    uvria_CSeasonMonthlyInfo_SetInvestedInClub(uvria_CSeason_GetMonthlyInfo());
    uvria_CSeason_AddMoney(RECEITA_INVESTIMENTO, dinheiro, true, true, false);
    const uvria_Contexto_16 *contexto = uvria_CContext_ms_pThis;
    int32_t tela = contexto->telas[contexto->total - 1]->id;
    if (tela == TELA_CENTRAL) uvria_CFESSeasonHub_ms_bResetMyClub = true;
    else if (tela == TELA_MEU_CLUBE) uvria_CFESSeasonMyClub_ms_bResetMyClub = true;
    else if (tela == TELA_FINANCAS) uvria_CFESSeasonFinanceSummary_SetSetupIncomeTable(true);
    uvria_SNDFE_PlaySFX(SOM_DINHEIRO, 1.0f);
}

/* _ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv @001df13c
*/
bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t opcao, uvria_Motivo_da_troca *motivo)
{
    if (opcao == 0) {
        int32_t moedas = uvria_CFECreditExchangeDialog_troca->moedas;
        int32_t dinheiro = uvria_CFECreditExchangeDialog_troca->dinheiro;
        if (moedas > uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) {
            uvria_CREDITS_ePurchaseTrigger = GASTO_INVESTIMENTO;
            const uvria_letra *titulo = uvria_FTSstring(0x5d);
            const uvria_letra *mensagem = uvria_FTSstring(0x63d);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, mensagem, 0, NULL, 0, 128, true);
        } else investe(moedas, dinheiro);
    }
    if (motivo) motivo->confirmada = opcao == 0;
    return true;
}
