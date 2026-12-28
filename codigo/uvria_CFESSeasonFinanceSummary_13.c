/* Finanças da temporada: quadro do saldo, extrato, despesas e a troca de moedas por dinheiro. */
#include "uvria_CStat_13.h"
#include "uvria_CFEStatsBox.h"
#include "uvria_CFETable_13.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CMyProfile.h"
#include "uvria_CFECreditExchange.h"

enum { TEXTO = 256, LINHA = 512, TIPOS_DE_DESPESA = 6, FAZ_A_SOMA = 6 };
enum { UVRIA_FINANCAS_RESUMO, UVRIA_FINANCAS_EXTRATO, UVRIA_FINANCAS_INVESTIR };
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t estado; } uvria_Contexto_financas_13;
UVRIA_LAYOUT32(uvria_Contexto_financas_13, estado, 0x84);
typedef struct {
    int32_t valor;
    uvria_CDateInfo data;
    int32_t receita, despesa;           /* o tipo; -1 em receita quer dizer que é despesa */
} uvria_Movimento_13;
UVRIA_TAMANHO_FIXO(uvria_Movimento_13, 0x1c);
typedef struct { bool andando; } uvria_Efeito_tracejado_13;
typedef struct { uvria_CFEPanelScreen tela; uvria_Efeito_tracejado_13 *efeito; } uvria_CFESSeasonFinanceSummary_13;
UVRIA_LAYOUT32(uvria_CFESSeasonFinanceSummary_13, efeito, 0xec);

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason14GetCurrentDateEv) extern uvria_CDateInfo uvria_CSeason_GetCurrentDate(void);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino,const uvria_CDateInfo *data,bool regional);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN7CSeason25GetSeasonProjectedBalanceEv) extern int32_t uvria_CSeason_GetSeasonProjectedBalance(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_ZN7CSeason19GetTransactionCountEv) extern int32_t uvria_CSeason_GetTransactionCount(void);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN7CSeason15GetFinanceStatsEv) extern int32_t * uvria_CSeason_GetFinanceStats(void);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const char *fmt,...);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,int32_t alinhamento,int32_t fonte,float tamanho,uint32_t cor,uint32_t opcoes,float escala);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_13 *este,int32_t linha,float altura);
UVRIA_JOGO(_ZN7CSeason17GetCurrentExpenseE12EExpenseType) extern int32_t uvria_CSeason_GetCurrentExpense(int32_t tipo);
UVRIA_JOGO(_ZN7CSeason25GetSeasonRemainingExpenseE12EExpenseType) extern int32_t uvria_CSeason_GetSeasonRemainingExpense(int32_t tipo);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,int32_t flag);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_CMyProfile *,uint32_t);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEb) extern void uvria_CFEScreen_Scroller_Enable(uvria_CFEScreen *este,bool ativo);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog15InvestConfirmCBEiPv) extern bool uvria_CFECreditExchangeDialog_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog4InitEP11CMessageBox) extern void uvria_CFECreditExchangeDialog_Init(void *caixa);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog8ShutdownEv) extern void uvria_CFECreditExchangeDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog6RenderEPv) extern void uvria_CFECreditExchangeDialog_Render(void *dados);
UVRIA_JOGO(_ZN23CFECreditExchangeDialog7ProcessEv) extern int32_t uvria_CFECreditExchangeDialog_Process(void);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN8CFETable16SetRenderEffectsEb) extern void uvria_CFETable_SetRenderEffects(uvria_CFETable_13 *este, bool mostrar);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN8CFETable14GetTableHeightEv) extern float uvria_CFETable_GetTableHeight(uvria_CFETable_13 *este);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 area,float velocidade);
UVRIA_JOGO(_ZN17CFECreditExchange10GetCreditsEv) extern int32_t uvria_CFECreditExchange_GetCredits(uvria_CFEComponent *troca);
UVRIA_JOGO(_ZN17CFECreditExchange7GetCashEv) extern int32_t uvria_CFECreditExchange_GetCash(uvria_CFEComponent *troca);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary18ms_pExchangeDialogE) extern uvria_CFECreditExchange *uvria_CFESSeasonFinanceSummary_troca;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary23ms_pStatementSheetTableE) extern uvria_CFETable_13 *uvria_CFESSeasonFinanceSummary_extrato;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15ms_pIncomeTableE) extern uvria_CFETable_13 *uvria_CFESSeasonFinanceSummary_receitas;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary17ms_pExpensesTableE) extern uvria_CFETable_13 *uvria_CFESSeasonFinanceSummary_despesas;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary13ms_pPanelMenuE) extern uvria_CFEPanelMenu_13 *uvria_CFESSeasonFinanceSummary_menu;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary9ms_pStatsE) extern uvria_CFEStatsBox *uvria_CFESSeasonFinanceSummary_estatistica;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15ms_bForwardOnlyE) extern bool uvria_CFESSeasonFinanceSummary_so_avanca;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary20ms_bSetupIncomeTableE) extern bool uvria_CFESSeasonFinanceSummary_refaz_receitas;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary12ms_eViewModeE) extern int32_t uvria_CFESSeasonFinanceSummary_vista;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary18ms_iCurrentBalanceE) extern int32_t uvria_CFESSeasonFinanceSummary_saldo;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary26ms_iProjectedSeasonBalanceE) extern int32_t uvria_CFESSeasonFinanceSummary_projecao;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary16SetupIncomeTableEP8CFEPanel) extern void uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15InvestConfirmCBEiPv) extern bool uvria_CFESSeasonFinanceSummary_InvestConfirmCB(int32_t escolha, void *tela);
UVRIA_JOGO(dado_006c4e20) extern int32_t uvria_larguras_despesas_financeiro[3];
UVRIA_JOGO(g_iExpensesStrings) extern int32_t uvria_g_iExpensesStrings[TIPOS_DE_DESPESA];
UVRIA_JOGO(g_iIncomeStrings) extern int32_t uvria_g_iIncomeStrings[7];
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, const void *ficha);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, void *fichas, int32_t direcao);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_CFEPanelMenu_13 *uvria_CFEPanelMenu_cria(uvria_CFEPanelMenu_13 *este, uvria_PonteiroPainel_13 *paineis, const int32_t *textos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN17CFECreditExchangeC1EP23TCreditExchangeTypeInfo) extern uvria_CFECreditExchange *uvria_CFECreditExchange_cria(uvria_CFECreditExchange *este, void *tipo);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern const uvria_Contexto_financas_13 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CSeason15GetTransactionsEv) extern const uvria_Movimento_13 *uvria_CSeason_GetTransactions(void);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern uvria_Efeito_tracejado_13 *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area, bool horizontal, bool inverter, float tempo, int32_t cor, bool repetir);

static void mostra_peca(uvria_CFEComponent *peca, bool ativa) { peca->desconhecido_1c[0] = ativa; }

static void poe_nome(uvria_CStat_13 *ficha, int32_t nome) { uvria_xsnprintf(ficha->linhas[0], LINHA, u"%s", uvria_FTSstring(nome)); }

static void soma_ficha(uvria_CStat_13 *ficha, int32_t linhas)
{
    ficha->total = linhas;
    uvria_CFEStatsBox_AddStat(uvria_CFESSeasonFinanceSummary_estatistica, ficha);
}

/* _ZN24CFESSeasonFinanceSummary9InitStatsEP8CFEPanel @0024b348
*/
void uvria_CFESSeasonFinanceSummary_InitStats(uvria_CFEPanel *painel)
{
    if (uvria_CFESSeasonFinanceSummary_estatistica) {
        uvria_CFESSeasonFinanceSummary_estatistica->peca.vt->destroi_e_apaga(&uvria_CFESSeasonFinanceSummary_estatistica->peca);
        uvria_CFEPanel_NullComponent(painel, &uvria_CFESSeasonFinanceSummary_estatistica->peca);
    }
    uvria_CFEStatsBox *caixa = uvria_novo(sizeof *caixa, 0, 0);
    uvria_CFEStatsBox_cria(caixa, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), true);
    uvria_CFESSeasonFinanceSummary_estatistica = caixa;
    uvria_CFEStatsBox_Setup(caixa, 1, 0, NULL, 0);

    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    uvria_letra data[TEXTO];
    uvria_CDateInfo hoje = uvria_CSeason_GetCurrentDate();
    uvria_xsnprintf(ficha.linhas[0], LINHA, u"%s", uvria_FESU_GetDateString(data, &hoje, false));
    soma_ficha(&ficha, 1);
    poe_nome(&ficha, 0x8b3);
    int32_t valor = uvria_CSeason_GetBalance();
    uvria_xsnprintf(ficha.linhas[1], LINHA, u"%s", uvria_FESU_GetMoneyString(valor, -1, -1, -1, true));
    soma_ficha(&ficha, 2);
    poe_nome(&ficha, 0x906);
    valor = uvria_CSeason_GetSeasonProjectedBalance();
    const uvria_letra *dinheiro = uvria_FESU_GetMoneyString(valor, -1, -1, -1, true);
    if (valor >= 0) uvria_xsnprintf(ficha.linhas[1], LINHA, u"%s", dinheiro);
    else uvria_xsprintf_c(ficha.linhas[1], "%s", dinheiro);
    soma_ficha(&ficha, 2);
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESSeasonFinanceSummary_estatistica->peca, 0.0f, 0.0f, 0, false, false);
}

static void rotulo(uvria_CFETable_13 *const *tabela, int32_t coluna, int32_t linha, const uvria_letra *texto, bool titulo)
{
    uvria_CFETable_SetCellLabel(*tabela, coluna, linha, texto, titulo, 0);
}

/* _ZN24CFESSeasonFinanceSummary19SetupStatementTableEP8CFEPanel @0024b8a8
*/
void uvria_CFESSeasonFinanceSummary_SetupStatementTable(uvria_CFEPanel *painel)
{
    static const struct { float largura; int32_t nome; } colunas[5] = { {50.0f, 0x1e4}, {112.0f, 0x853}, {60.0f, 0x854}, {60.0f, 0x855}, {78.0f, 0x245} };
    uvria_CFETable_13 **tabela = &uvria_CFESSeasonFinanceSummary_extrato;
    int32_t total = uvria_CSeason_GetTransactionCount();
    uvria_CFEPanel_NullComponent(painel, &(*tabela)->peca);
    if (*tabela) (*tabela)->peca.vt->destroi_e_apaga(&(*tabela)->peca);
    *tabela = uvria_CFETable_cria(uvria_novo(sizeof **tabela, 0, 0), total, 5, 0, 0, painel);
    const uvria_Movimento_13 *movimentos = uvria_CSeason_GetTransactions();
    uvria_CSeason_GetFinanceStats();
    int32_t saldo = uvria_CSeason_GetBalance();
    for (int32_t i = 0; i < 5; ++i) {
        uvria_CFETable_SetColWidth(*tabela, i, colunas[i].largura);
        rotulo(tabela, i, -1, uvria_FTSstring(colunas[i].nome), true);
    }
    float sobra = uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)painel) + 50.0f;
    uvria_CFETable_SetColWidth(*tabela, 0, sobra - uvria_CFEComponent_GetDrawW(&(*tabela)->peca));
    uvria_CFETable_SetColTextAlign(*tabela, 4, 1);
    for (int32_t linha = 0; linha < (*tabela)->linhas; ++linha) {          /* do mais novo para o mais velho, desfazendo o saldo */
        const uvria_Movimento_13 *m = &movimentos[(*tabela)->linhas - 1 - linha];
        uvria_letra texto[TEXTO];
        uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FESU_GetDateString(texto, &m->data, true));
        rotulo(tabela, 0, linha, texto, false);
        bool entrada = m->receita != -1;
        rotulo(tabela, 1, linha, uvria_FTSstring(entrada ? uvria_g_iIncomeStrings[m->receita] : uvria_g_iExpensesStrings[m->despesa]), false);
        if (!entrada) rotulo(tabela, 2, linha, u"-", false);
        rotulo(tabela, entrada ? 2 : 3, linha, uvria_FESU_GetMoneyString(m->valor, -1, -1, -1, true), false);
        if (entrada) rotulo(tabela, 3, linha, u"-", false);
        rotulo(tabela, 4, linha, uvria_FESU_GetMoneyString(saldo, -1, -1, -1, true), false);
        saldo += entrada ? -m->valor : m->valor;
    }
    uvria_CFEPanel_AddComponent(painel, &(*tabela)->peca, 0.0f, 0.0f, 0, true, false);
    mostra_peca(&(*tabela)->peca, false);
}

static void valor_ou_traco(uvria_CFETable_13 *const *tabela, int32_t coluna, int32_t linha, int32_t valor)
{
    if (valor) rotulo(tabela, coluna, linha, uvria_FESU_GetMoneyString(valor, 3, 2, -1, true), false);
    else uvria_CFETable_SetCellLabel_formato(*tabela, coluna, linha, "-");
}

static void valor_negativo(uvria_CFETable_13 *const *tabela, int32_t coluna, int32_t linha, int32_t valor)
{
    uvria_letra texto[TEXTO];
    uvria_xsnprintf(texto, TEXTO, u"-%s", uvria_FESU_GetMoneyString(valor, 3, 2, -1, true));
    rotulo(tabela, coluna, linha, texto, false);
}

static void centraliza_valores(uvria_CFETable_13 *const *tabela, int32_t linha)
{
    uvria_CFETable_SetCellTextAttr(*tabela, 1, linha, 2, 1, 1.0f, UINT32_MAX, 0, -1.0f);
    uvria_CFETable_SetCellTextAttr(*tabela, 2, linha, 2, 1, 1.0f, UINT32_MAX, 0, -1.0f);
}

/* _ZN24CFESSeasonFinanceSummary18SetupExpensesTableEP8CFEPanel @0024c488
*/
void uvria_CFESSeasonFinanceSummary_SetupExpensesTable(uvria_CFEPanel *painel)
{
    static const int32_t nomes[3] = { 0x8af, 0xa45, 0x8b1 };
    uvria_CFETable_13 **tabela = &uvria_CFESSeasonFinanceSummary_despesas;
    uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
    uvria_CFEPanel_NullComponent(painel, &(*tabela)->peca);
    if (*tabela) (*tabela)->peca.vt->destroi_e_apaga(&(*tabela)->peca);
    *tabela = uvria_CFETable_cria(uvria_novo(sizeof **tabela, 0, 0), TIPOS_DE_DESPESA + 1, 3, 0, 0, NULL);
    uvria_larguras_despesas_financeiro[0] = (int32_t)(uvria_CFEComponent_GetDrawW(area) - (float)uvria_larguras_despesas_financeiro[1] - (float)uvria_larguras_despesas_financeiro[2]);
    for (int32_t i = 0; i < 3; ++i) {
        uvria_CFETable_SetColWidth(*tabela, i, (float)uvria_larguras_despesas_financeiro[i]);
        rotulo(tabela, i, -1, uvria_FTSstring(nomes[i]), true);
    }
    uvria_CFETable_SetColTextAlign(*tabela, 0, 0);
    int32_t gasto = 0, previsto = 0;
    for (int32_t linha = 0; linha < (*tabela)->linhas; ++linha) {
        uvria_CFETable_SetRowHeight(*tabela, linha, 14.9f);
        if (linha >= FAZ_A_SOMA) {
            rotulo(tabela, 0, linha, uvria_FTSstring(0x8b2), false);
            centraliza_valores(tabela, linha);
            valor_negativo(tabela, 1, linha, gasto);
            valor_negativo(tabela, 2, linha, previsto);
            continue;
        }
        rotulo(tabela, 0, linha, uvria_FTSstring(uvria_g_iExpensesStrings[linha]), false);
        int32_t ate_agora = uvria_CSeason_GetCurrentExpense(linha);
        int32_t no_fim = uvria_CSeason_GetSeasonRemainingExpense(linha) + ate_agora;
        valor_ou_traco(tabela, 1, linha, ate_agora);
        valor_ou_traco(tabela, 2, linha, no_fim);
        gasto += ate_agora;
        previsto += no_fim;
        centraliza_valores(tabela, linha);
    }
    uvria_CFETable_SetCellFlag(*tabela, -2, 0, 0x400);
    uvria_CFETable_SetCellFlag(*tabela, -2, 6, 0x800);
    float altura = uvria_CFEComponent_GetDrawH(area);
    (*tabela)->peca.vt->SetH(&(*tabela)->peca, altura * 0.5f - 20.0f + 3.0f);
    float y = uvria_CFEComponent_GetDrawY(area);
    y += uvria_CFEComponent_GetDrawH(&uvria_CFESSeasonFinanceSummary_receitas->peca);
    uvria_CFEPanel_AddComponent(painel, &(*tabela)->peca, 0.0f, y - 5.0f, 0, true, false);
}

static void mostra_ajuda(void)
{
    uvria_letra texto[TEXTO];
    uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FTSstring(0x8fe));
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x89a), texto, 0, NULL, 0, 128, false);
}

/* _ZN24CFESSeasonFinanceSummary4InitEPvS0_ @0024b578
*/
void uvria_CFESSeasonFinanceSummary_Init(uvria_CFESSeasonFinanceSummary_13 *este, void *dados, void *extra)
{
    (void)dados; (void)extra;
    static const int32_t opcoes[3] = { 0x8ae, 0x8ad, 0x89b };
    if (uvria_CContext_ms_pThis->estado == 2) return;
    uvria_CFEPanelScreen *tela = &este->tela;
    este->efeito = NULL;
    uvria_CFESSeasonFinanceSummary_estatistica = NULL;
    uvria_CFESSeasonFinanceSummary_menu = NULL;
    uvria_CFEPanelScreen_AddPanel(tela, 1, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 1, 2, 0.5f);
    uvria_CFEPanelScreen_AddPanel(tela, 14, 1, 1.0f);
    uvria_PonteiroPainel_13 *paineis = uvria_novo_vetor(3 * sizeof *paineis, 0, 0);
    memset(paineis, 0, 3 * sizeof *paineis);
    for (int32_t i = 0; i < 3; ++i) paineis[i].painel = uvria_CFEPanelScreen_GetPanel(tela, 0, i);
    uvria_CFEPanelMenu_13 *menu = uvria_novo(sizeof *menu, 0, 0);
    uvria_CFESSeasonFinanceSummary_menu = uvria_CFEPanelMenu_cria(menu, paineis, opcoes, 3, 90, true, -1);
    uvria_CFESSeasonFinanceSummary_InitStats(uvria_CFEPanelScreen_GetPanel(tela, 0, 0));
    uvria_CFETitle_Setup_id(tela->tela.titulo, 0x7bf, -1);
    uvria_CFESSeasonFinanceSummary_SetupStatementTable(uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
    uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
    uvria_CFESSeasonFinanceSummary_SetupExpensesTable(uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
    uvria_CFECreditExchange *troca = uvria_novo(sizeof *troca, 0, 0);
    uvria_CFESSeasonFinanceSummary_troca = uvria_CFECreditExchange_cria(troca, NULL);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, 1, 0);
    uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
    uvria_CFEComponent_GetDrawRect(area);
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESSeasonFinanceSummary_troca->peca, 0.0f, 0.0f, 0, false, false);
    mostra_peca(&uvria_CFESSeasonFinanceSummary_troca->peca, false);
    float medida = uvria_CFEComponent_GetDrawRect(area).largura;
    uvria_CFESSeasonFinanceSummary_troca->peca.vt->SetW(&uvria_CFESSeasonFinanceSummary_troca->peca, medida);
    medida = uvria_CFEComponent_GetDrawRect(area).altura;
    uvria_CFESSeasonFinanceSummary_troca->peca.vt->SetH(&uvria_CFESSeasonFinanceSummary_troca->peca, medida);
    uvria_CFESSeasonFinanceSummary_vista = UVRIA_FINANCAS_RESUMO;
    if (!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile, 8)) {
        mostra_ajuda();
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile, 8);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
    uvria_CFESSeasonFinanceSummary_saldo = uvria_CSeason_GetBalance();
    uvria_CFESSeasonFinanceSummary_projecao = uvria_CSeason_GetSeasonProjectedBalance();
}

static void troca_vista(uvria_CFESSeasonFinanceSummary_13 *este, int32_t vista)
{
    bool resumo = vista == UVRIA_FINANCAS_RESUMO;
    uvria_CFESSeasonFinanceSummary_vista = vista;
    mostra_peca(&uvria_CFESSeasonFinanceSummary_receitas->peca, resumo);
    mostra_peca(&uvria_CFESSeasonFinanceSummary_despesas->peca, resumo);
    mostra_peca(&uvria_CFESSeasonFinanceSummary_extrato->peca, !resumo);
    mostra_peca(&uvria_CFESSeasonFinanceSummary_troca->peca, false);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, false);
    uvria_CFEScreen_Scroller_Enable(&este->tela.tela, !resumo);
}

static void escolhe(uvria_CFESSeasonFinanceSummary_13 *este, int32_t opcao)
{
    if (opcao == UVRIA_FINANCAS_EXTRATO) {
        troca_vista(este, UVRIA_FINANCAS_EXTRATO);
        uvria_CFEComponent_SetScroller(&uvria_CFESSeasonFinanceSummary_extrato->peca, uvria_CFEScreen_Scroller_Get(&este->tela.tela, 0), &este->tela.tela);
    } else if (opcao == UVRIA_FINANCAS_INVESTIR)
        uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFECreditExchangeDialog_InvestConfirmCB, NULL, uvria_CFECreditExchangeDialog_Init, uvria_CFECreditExchangeDialog_Shutdown,
            uvria_CFECreditExchangeDialog_Render, uvria_CFECreditExchangeDialog_Process, uvria_FTSstring(0x89b), 0, true);
    else if (opcao == UVRIA_FINANCAS_RESUMO) troca_vista(este, UVRIA_FINANCAS_RESUMO);
}

static void anima_tabelas(uvria_CFESSeasonFinanceSummary_13 *este, bool resumo)
{
    uvria_CFEPanel_SetTitle(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0), NULL);
    uvria_CFETable_SetRenderEffects(uvria_CFESSeasonFinanceSummary_receitas, resumo);
    uvria_CFETable_SetRenderEffects(uvria_CFESSeasonFinanceSummary_despesas, resumo);
    uvria_CFETable_SetRenderEffects(uvria_CFESSeasonFinanceSummary_extrato, !resumo);
}

static void prepara_rolagem(uvria_CFESSeasonFinanceSummary_13 *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0));
    uvria_CFEScreen_Scroller_Init(tela, 1);
    float x = uvria_CFEComponent_GetDrawX(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    float y = uvria_CFEComponent_GetDrawY(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela, 0, x, y, area.largura, uvria_CFETable_GetTableHeight(uvria_CFESSeasonFinanceSummary_extrato));
    x = uvria_CFEComponent_GetDrawX(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    y = uvria_CFEComponent_GetDrawY(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    float altura = uvria_CContext_s_fViewportHeight - uvria_CFEComponent_GetDrawY(&uvria_CFESSeasonFinanceSummary_extrato->peca) - 22.0f;
    uvria_CFEScreen_Scroller_SetTouchableArea(tela, 0, x, y, area.largura, altura);
    uvria_CFEComponent_SetScroller(&uvria_CFESSeasonFinanceSummary_extrato->peca, uvria_CFEScreen_Scroller_Get(tela, 0), tela);
    uvria_CFEComponent_Scroller_Process_Component(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    uvria_CXGSVector32x2 tamanho = { uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight };
    uvria_CFEScreen_Scroller_SetStyle(tela, 0, 1, 0, tamanho, 3.0f);
}

static void pede_investimento(uvria_CFESSeasonFinanceSummary_13 *este)
{
    uvria_CFEScreen_Scroller_Enable(&este->tela.tela, true);
    int32_t moedas = uvria_CFECreditExchange_GetCredits(&uvria_CFESSeasonFinanceSummary_troca->peca);
    int32_t dinheiro = uvria_CFECreditExchange_GetCash(&uvria_CFESSeasonFinanceSummary_troca->peca);
    if (uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) == 0) {
        uvria_CREDITS_ePurchaseTrigger = 4;
        const uvria_letra *titulo = uvria_FTSstring(0x5d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, uvria_FTSstring(0x63d), 0, NULL, 0, 128, false);
        return;
    }
    if (moedas <= 0) return;
    uvria_letra texto[TEXTO];
    const uvria_letra *formato = uvria_FTSstring(0x976), *valor = uvria_FESU_GetMoneyString(dinheiro, -1, -1, -1, true);
    if (uvria_MP_cMyProfile.opcoes.idioma == 8) uvria_xsnprintf(texto, TEXTO, formato, valor, moedas);       /* neste idioma o dinheiro vem antes */
    else uvria_xsnprintf(texto, TEXTO, formato, moedas, valor);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonFinanceSummary_InvestConfirmCB, este, 1, uvria_FTSstring(0x89b), texto, 0, NULL, 0, 128, false);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, false);
    uvria_CFEScreen_Scroller_Enable(&este->tela.tela, false);
}

/* _ZN24CFESSeasonFinanceSummary7ProcessEv @0024cb6c

 * ret(uvria_FTSstring)@0x976=texto:%s~%s */
void uvria_CFESSeasonFinanceSummary_Process(uvria_CFESSeasonFinanceSummary_13 *este)
{
    uvria_CFEPanelScreen *tela = &este->tela;
    if (uvria_CFESSeasonFinanceSummary_refaz_receitas) {
        uint8_t visivel = uvria_CFESSeasonFinanceSummary_receitas->peca.desconhecido_1c[0];
        uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
        uvria_CFESSeasonFinanceSummary_receitas->peca.desconhecido_1c[0] = visivel;
        memcpy(uvria_CFESSeasonFinanceSummary_menu->desconhecido_d0, &uvria_CFESSeasonFinanceSummary_vista, sizeof uvria_CFESSeasonFinanceSummary_vista);
        uvria_CFESSeasonFinanceSummary_InitStats(uvria_CFEPanelScreen_GetPanel(tela, 0, 0));
        uvria_CFESSeasonFinanceSummary_refaz_receitas = false;
    }
    uvria_CFEPanelScreen_Process(tela);
    int32_t antes = uvria_CFESSeasonFinanceSummary_vista;
    if (antes == UVRIA_FINANCAS_EXTRATO) uvria_CFESSeasonFinanceSummary_extrato->peca.vt->Process(&uvria_CFESSeasonFinanceSummary_extrato->peca);
    uvria_CFESSeasonFinanceSummary_estatistica->peca.vt->Process(&uvria_CFESSeasonFinanceSummary_estatistica->peca);
    if (uvria_CFESSeasonFinanceSummary_menu->peca.vt->Process(&uvria_CFESSeasonFinanceSummary_menu->peca)) {
        escolhe(este, uvria_CFESSeasonFinanceSummary_menu->selecao);
        if (antes != uvria_CFESSeasonFinanceSummary_vista) {
            if (!este->efeito || !este->efeito->andando) {
                uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(tela, 1, 0));
                este->efeito = uvria_CFEEffects_InitRectTracerAnim(&area, true, false, 8.0f, 96, false);
            }
            if (uvria_CFESSeasonFinanceSummary_vista == UVRIA_FINANCAS_EXTRATO) {
                anima_tabelas(este, false);
                prepara_rolagem(este);
            } else if (uvria_CFESSeasonFinanceSummary_vista == UVRIA_FINANCAS_RESUMO) anima_tabelas(este, true);
        }
    }
    switch (uvria_CFEHelpTextManager_Process(tela->tela.ajuda)) {
    case 1: uvria_FE_BackToScreen(true, false, true); break;
    case 6: mostra_ajuda(); break;
    case 0:
        if (uvria_CFESSeasonFinanceSummary_so_avanca) uvria_FE_FlowForward();
        else pede_investimento(este);
        break;
    }
}

/* _ZN24CFESSeasonFinanceSummary19SetSetupIncomeTableEb @0024d87c */
void uvria_CFESSeasonFinanceSummary_SetSetupIncomeTable(bool refaz)
{
    uvria_CFESSeasonFinanceSummary_refaz_receitas = refaz;
    if (!refaz) return;
    uvria_CFESSeasonFinanceSummary_saldo = uvria_CSeason_GetBalance();
    uvria_CFESSeasonFinanceSummary_projecao = uvria_CSeason_GetSeasonProjectedBalance();
}
