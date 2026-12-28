/* A peça que troca moedas por dinheiro do clube: seletor de moedas, tabela com o saldo novo e os dois botões. */
#include "uvria_CFECreditExchange.h"
#include "uvria_CMyProfile.h"
#include "uvria_pontos.h"

UVRIA_JOGO(_ZTV17CFECreditExchange) extern const void *const uvria_vt_CFECreditExchange[];
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este, float x, float y);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu_15 *uvria_CFEMenu_cria(uvria_CFEMenu_15 *este, int32_t total, int32_t *itens, int32_t coluna, int32_t linha, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu10SetTextColEj) extern void uvria_CFEMenu_SetTextCol(uvria_CFEMenu_15 *este, uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu16SetBackgroundColEj) extern void uvria_CFEMenu_SetBackgroundCol(uvria_CFEMenu_15 *este, uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu_15 *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, int32_t *valor, float escala, uvria_letra **nomes, int32_t formato);
UVRIA_JOGO(_ZN7CFEMenu20SetOptionProcessHoldEib) extern void uvria_CFEMenu_SetOptionProcessHold(uvria_CFEMenu_15 *este, int32_t i, bool repetir);
UVRIA_JOGO(_ZN7CFEMenu19SetOptionIncrementsEii) extern void uvria_CFEMenu_SetOptionIncrements(uvria_CFEMenu_15 *este, int32_t i, int32_t passo);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_15 *uvria_CFETable_cria(uvria_Tabela_simples_15 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_15 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_15 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable16SetRowTextColourEij) extern void uvria_CFETable_SetRowTextColour(uvria_CFETable_15 *este, int32_t linha, uint32_t cor);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool maiusculas, int32_t opcoes);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t moeda, int32_t precisao, bool sinal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t sombra);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t modo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float x, float y, int32_t modo, float largura, float altura, const uvria_letra *texto);

enum { DINHEIRO_POR_MOEDA = 0x9c, TODAS = -2, QUEBRA_NO_MEIO = 2 };
enum { TEXTO_EXPLICA = 0x8fe, TEXTO_INVESTIMENTO = 0x89e, TEXTO_SALDO_NOVO = 0x90a, TEXTO_PRECO_ESTADIO = 0xab1, TEXTO_PRECO_JOGADOR = 0xaa8 };

/* _ZN17CFECreditExchange10GetCreditsEv @001df38c */
int32_t uvria_CFECreditExchange_GetCredits(const uvria_CFECreditExchange *este) { return este->moedas; }

/* _ZN17CFECreditExchange7GetCashEv @001df394 */
int32_t uvria_CFECreditExchange_GetCash(const uvria_CFECreditExchange *este) { return este->dinheiro; }

/* _ZN17CFECreditExchange22GetMaxCreditsAvailableEv @001dfdb4 */
int32_t uvria_CFECreditExchange_GetMaxCreditsAvailable(const uvria_CFECreditExchange *este) { return este->maximo; }

/* _ZN17CFECreditExchange15GetExchangeRateEv @001dfac4 */
int32_t uvria_CFECreditExchange_GetExchangeRate(void) { return uvria_CConfig_GetVar(DINHEIRO_POR_MOEDA); }

/* _ZN17CFECreditExchange8ShutdownEv @001dfacc */
void uvria_CFECreditExchange_Shutdown(uvria_CFECreditExchange *este) { (void)este; }

/* _ZN17CFECreditExchange10SetYOffsetEf @001dfdbc */
void uvria_CFECreditExchange_SetYOffset(uvria_CFECreditExchange *este, float y) { este->desvio_y = y; }

/* _ZN17CFECreditExchange15SetInvestButtonEP9CFEButton @001dfdc4 */
void uvria_CFECreditExchange_SetInvestButton(uvria_CFECreditExchange *este, uvria_Botao_da_troca *botao)
{
    este->investir = botao;
    botao->ligado = este->maximo != 0;
}

/* _ZN17CFECreditExchange15SetCancelButtonEP9CFEButton @001dfddc */
void uvria_CFECreditExchange_SetCancelButton(uvria_CFECreditExchange *este, uvria_Botao_da_troca *botao)
{
    este->cancelar = botao;
    botao->ligado = true;
}

/* _ZN17CFECreditExchangeC1EP23TCreditExchangeTypeInfo @001df39c
*/
uvria_CFECreditExchange *uvria_CFECreditExchange_cria(uvria_CFECreditExchange *este, const uvria_Motivo_da_troca *motivo)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFECreditExchange + 2);
    este->motivo = motivo;
    este->menu = NULL;
    uvria_CFEMenu_15 *menu = uvria_novo(sizeof *menu, 0, 0);
    este->menu = uvria_CFEMenu_cria(menu, 1, NULL, 1, 1, 0);
    uvria_Tabela_simples_15 *tabela = uvria_novo(sizeof *tabela, 0, 0);
    este->tabela = uvria_CFETable_cria(tabela, motivo ? 3 : 2, 2, 0, 0, NULL);
    este->investir = NULL;
    este->cancelar = NULL;
    este->extra = NULL;
    este->desvio_y = 0.0f;
    return este;
}

static void solta(uvria_CFECreditExchange *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFECreditExchange + 2);
    if (este->menu) {
        este->menu->peca.vt->destroi_e_apaga(&este->menu->peca);
        este->menu = NULL;
    }
    if (este->tabela) {
        este->tabela->vt->destroi_e_apaga(este->tabela);
        este->tabela = NULL;
    }
    if (este->extra) {
        este->extra->vt->destroi_e_apaga(este->extra);
        este->extra = NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN17CFECreditExchangeD2Ev @001df460
*/
uvria_CFECreditExchange *uvria_CFECreditExchange_destroi(uvria_CFECreditExchange *este)
{
    solta(este);
    return este;
}

/* _ZN17CFECreditExchangeD0Ev @001df4f4
*/
void uvria_CFECreditExchange_destroi_e_apaga(uvria_CFECreditExchange *este)
{
    solta(este);
    uvria_apaga(este);
}

static const uvria_letra *em_dinheiro(int32_t valor) { return uvria_FESU_GetMoneyString(valor, -1, -1, -1, true); }

static void escreve(uvria_CFECreditExchange *este, int32_t coluna, int32_t linha, const uvria_letra *texto)
{
    uvria_CFETable_SetCellLabel(este->tabela, coluna, linha, texto, false, 0);
}

/* Refaz o dinheiro das moedas escolhidas (sem passar do maior valor) e o saldo novo. */
static void atualiza_contas(uvria_CFECreditExchange *este)
{
    int32_t moedas = este->moedas, dinheiro = INT32_MAX;
    if (moedas < INT32_MAX / uvria_CConfig_GetVar(DINHEIRO_POR_MOEDA))
        dinheiro = (int32_t)((uint32_t)este->moedas * (uint32_t)uvria_CConfig_GetVar(DINHEIRO_POR_MOEDA));
    este->dinheiro = dinheiro;
    escreve(este, 1, 0, em_dinheiro(dinheiro));
    int32_t linha = este->motivo ? 2 : 1;
    int32_t saldo = uvria_CSeason_GetBalance();
    escreve(este, 1, linha, em_dinheiro((int32_t)((uint32_t)este->dinheiro + (uint32_t)saldo)));
}

static void monta_seletor(uvria_CFECreditExchange *este)
{
    este->moedas = UVRIA_TROCA_PASSO;
    este->dinheiro = 0;
    int32_t saldo = uvria_CSeason_GetBalance();
    int32_t cabe = saldo > 0 ? INT32_MAX - saldo : INT32_MAX;
    int32_t maximo = cabe / uvria_CConfig_GetVar(DINHEIRO_POR_MOEDA);
    este->maximo = maximo > UVRIA_TROCA_MAXIMO ? UVRIA_TROCA_MAXIMO : maximo;
    uvria_CFEMenu_SetTextCol(este->menu, 0xffffffffu);
    uvria_CFEMenu_SetBackgroundCol(este->menu, 0x801e1e1eu);
    uvria_CFEMenu_SetOption(este->menu, 0, 1, false, NULL, UVRIA_TROCA_PASSO, este->maximo + 1, &este->moedas, 1.4f, NULL, MENU_COM_UNIDADE);
    uvria_CFEMenu_SetOptionProcessHold(este->menu, 0, true);
    uvria_CFEMenu_SetOptionIncrements(este->menu, 0, UVRIA_TROCA_PASSO);
    este->menu->largura = este->largura - 2.0f;
    este->menu->altura = este->motivo ? 26.0f : 30.0f;
    este->menu->opcoes->alinhamento = 2;
}

static void monta_tabela(uvria_CFECreditExchange *este)
{
    uvria_CFETable_SetColWidth(este->tabela, TODAS, (este->largura - 2.0f) * 0.5f);
    uvria_CFETable_SetRowHeight(este->tabela, TODAS, este->menu->altura);
    uvria_CFETable_SetRowTextColour(este->tabela, TODAS, 0xffffffffu);
    escreve(este, 0, 0, uvria_FTSstring(TEXTO_INVESTIMENTO));
    int32_t ultima = 1;
    if (este->motivo) {
        ultima = 2;
        if (este->motivo->tipo == UVRIA_TROCA_JOGADOR) escreve(este, 0, 1, uvria_FTSstring(TEXTO_PRECO_JOGADOR));
        else if (este->motivo->tipo == UVRIA_TROCA_ESTADIO) escreve(este, 0, 1, uvria_FTSstring(TEXTO_PRECO_ESTADIO));
    }
    escreve(este, 0, ultima, uvria_FTSstring(TEXTO_SALDO_NOVO));
    escreve(este, 1, 0, em_dinheiro(0));
    if (este->motivo) escreve(este, 1, 1, em_dinheiro(este->motivo->preco));
    escreve(este, 1, ultima, em_dinheiro(uvria_CSeason_GetBalance()));
}

/* _ZN17CFECreditExchange4InitEb @001df590
*/
void uvria_CFECreditExchange_Init(uvria_CFECreditExchange *este, bool texto_escuro)
{
    este->texto_escuro = texto_escuro;
    este->x = uvria_CFEComponent_GetDrawX(&este->peca);
    este->y = uvria_CFEComponent_GetDrawY(&este->peca);
    este->largura = uvria_CFEComponent_GetDrawW(&este->peca);
    este->altura = uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile);
    monta_seletor(este);
    monta_tabela(este);
    uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)este->tabela);
    float topo = este->y;
    este->texto_y = topo + 32.0f;
    uvria_FESU_SetFont(1);
    float largura = este->largura - 32.0f;
    uvria_CXGSVector32x2 texto = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(QUEBRA_NO_MEIO, largura, uvria_FTSstring(TEXTO_EXPLICA));
    float y = (topo + 45.0f) + texto.y;
    uvria_CFEComponent_SetPosition(&este->menu->peca, este->x + 1.0f, y, 0, NULL);
    este->tabela->vt->SetPosition(este->tabela, este->x + 1.0f, y + (este->menu->altura + 1.0f), 0);
    atualiza_contas(este);
}

/* 1 = investir, -1 = cancelar (ou não há botões), 0 = nada ainda. */
/* _ZN17CFECreditExchange7ProcessEv @001dfad0
*/
int32_t uvria_CFECreditExchange_Process(uvria_CFECreditExchange *este)
{
    if (!este->peca.desconhecido_1c[0]) return 0;
    este->menu->peca.vt->Process(&este->menu->peca);
    atualiza_contas(este);
    if (este->investir && este->investir->peca.vt->Process(&este->investir->peca)) return 1;
    if (!este->cancelar) return este->investir ? 0 : -1;
    return este->cancelar->peca.vt->Process(&este->cancelar->peca) ? -1 : 0;
}

static void desenha(uvria_CFECreditExchange *este, uvria_CFEComponent *peca)
{
    uvria_CFEComponent_SetManualOffset(peca, 0.0f, este->desvio_y);
    peca->vt->Render(peca);
}

/* _ZN17CFECreditExchange6RenderEv @001dfc34
*/
void uvria_CFECreditExchange_Render(uvria_CFECreditExchange *este)
{
    uvria_letra texto[512];
    if (!este->peca.desconhecido_1c[0]) return;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(este->texto_escuro ? 0xff242424u : 0xffffffffu, 0);
    uvria_xsprintf(texto, uvria_FTSstring(TEXTO_EXPLICA));
    float x = uvria_CFEComponent_GetDrawX(&este->peca);
    float meio = x + uvria_CFEComponent_GetDrawW(&este->peca) * 0.5f;
    uvria_XGSFont_PrintWrapUnicode(meio, este->texto_y + este->desvio_y, QUEBRA_NO_MEIO, este->largura - 32.0f, este->altura, texto);
    desenha(este, &este->menu->peca);
    desenha(este, (uvria_CFEComponent *)este->tabela);
    if (este->extra) este->extra->vt->Render(este->extra);
    if (este->investir) desenha(este, &este->investir->peca);
    if (este->cancelar) desenha(este, &este->cancelar->peca);
}
