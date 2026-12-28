/* Resumo financeiro: tabelas de receitas, despesas e saldo. */
#include "uvria_CFESSeasonFinanceSummary.h"
#include "uvria_CFEPanelMenu.h"
typedef struct { uvria_CFEPanelMenu base; int32_t selecao; } uvria_Menu_financas;
UVRIA_LAYOUT32(uvria_Menu_financas,selecao,0xd0);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZTV24CFESSeasonFinanceSummary) extern const void *const uvria_vt_CFESSeasonFinanceSummary[];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
void uvria_CFESSeasonFinanceSummary_Exit(uvria_CFESSeasonFinanceSummary *este);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary18ms_pExchangeDialogE) extern uvria_CFEComponent *uvria_CFESSeasonFinanceSummary_troca;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary23ms_pStatementSheetTableE) extern uvria_CFEComponent *uvria_CFESSeasonFinanceSummary_extrato;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15ms_pIncomeTableE) extern uvria_CFEComponent *uvria_CFESSeasonFinanceSummary_receitas;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary17ms_pExpensesTableE) extern uvria_CFEComponent *uvria_CFESSeasonFinanceSummary_despesas;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary13ms_pPanelMenuE) extern uvria_Menu_financas *uvria_CFESSeasonFinanceSummary_menu;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary9ms_pStatsE) extern uvria_CFEComponent *uvria_CFESSeasonFinanceSummary_estatistica;
/* _ZN24CFESSeasonFinanceSummaryC1Ev @0024afd0 */
uvria_CFESSeasonFinanceSummary *uvria_CFESSeasonFinanceSummary_cria(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonFinanceSummary + 2);
    uvria_CFESSeasonFinanceSummary_troca=NULL;
    uvria_CFESSeasonFinanceSummary_extrato=NULL;
    uvria_CFESSeasonFinanceSummary_receitas=NULL;
    uvria_CFESSeasonFinanceSummary_despesas=NULL;
    return este;
}
static void uvria_desmonta_financas(uvria_CFESSeasonFinanceSummary *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESSeasonFinanceSummary + 2);
    uvria_CFESSeasonFinanceSummary_Exit(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}
/* _ZN24CFESSeasonFinanceSummaryD1Ev @0024b040 */
uvria_CFESSeasonFinanceSummary *uvria_CFESSeasonFinanceSummary_destroi(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_desmonta_financas(este); return este;
}
/* _ZN24CFESSeasonFinanceSummaryD0Ev @0024b07c */
void uvria_CFESSeasonFinanceSummary_destroi_e_apaga(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_desmonta_financas(este); uvria_apaga(este);
}
/* _ZN24CFESSeasonFinanceSummary12IsFullscreenEv @0024d8dc */
bool uvria_CFESSeasonFinanceSummary_IsFullscreen(const uvria_CFESSeasonFinanceSummary *este)
{
    (void)este; return true;
}


UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary15ms_bForwardOnlyE) extern bool uvria_CFESSeasonFinanceSummary_so_avanca;
/* _ZN24CFESSeasonFinanceSummary20SetScreenForwardOnlyEb @0024d85c */
void uvria_CFESSeasonFinanceSummary_SetScreenForwardOnly(bool ativo)
{
    uvria_CFESSeasonFinanceSummary_so_avanca=ativo;
}
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t botao,bool ativo);
static void uvria_fecha_peca_financas(uvria_CFEComponent **campo)
{
    uvria_CFEComponent *peca=*campo;
    if (peca) { peca->vt->destroi_e_apaga(peca); *campo=NULL; }
}
/* _ZN24CFESSeasonFinanceSummary4ExitEv @0024b0c0 */
void uvria_CFESSeasonFinanceSummary_Exit(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESSeasonFinanceSummary_menu) {
        uvria_CFEComponent *peca=&uvria_CFESSeasonFinanceSummary_menu->base.peca;
        peca->vt->destroi_e_apaga(peca); uvria_CFESSeasonFinanceSummary_menu=NULL;
    }
    uvria_fecha_peca_financas(&uvria_CFESSeasonFinanceSummary_extrato);
    uvria_fecha_peca_financas(&uvria_CFESSeasonFinanceSummary_troca);
    uvria_fecha_peca_financas(&uvria_CFESSeasonFinanceSummary_estatistica);
    uvria_fecha_peca_financas(&uvria_CFESSeasonFinanceSummary_receitas);
    uvria_fecha_peca_financas(&uvria_CFESSeasonFinanceSummary_despesas);
}
/* _ZN24CFESSeasonFinanceSummary12InitHelpTextEv @0024cab8 */
void uvria_CFESSeasonFinanceSummary_InitHelpText(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    if (uvria_CFESSeasonFinanceSummary_so_avanca) {
        uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(0x36),-1);
    } else {
        uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
        ajuda=este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_NewHelpText(ajuda,0,uvria_FTSstring(0x908),-1);
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda,0,false);
    }
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,6,NULL,-1);
}
typedef struct {
    uint8_t desconhecido_0[0x10a4 + UVRIA_PONTEIROS(2)]; uint8_t estatisticas[0x11ec-0x10a4 + UVRIA_PONTEIROS(1)]; const void *feitos;
} uvria_Perfil_financas;
UVRIA_LAYOUT32(uvria_Perfil_financas,estatisticas,0x10a4);
UVRIA_LAYOUT32(uvria_Perfil_financas,feitos,0x11ec);
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_financas uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN17CFECreditExchange10GetCreditsEv) extern int32_t uvria_CFECreditExchange_GetCredits(uvria_CFEComponent *troca);
UVRIA_JOGO(_ZN17CFECreditExchange7GetCashEv) extern int32_t uvria_CFECreditExchange_GetCash(uvria_CFEComponent *troca);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *perfil);
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(sInvestmentFlurryStrings) extern const uvria_letra *uvria_sInvestmentFlurryStrings[10];
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[116];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t tipo,bool final,const uvria_letra *valor,const uvria_letra *evento);
UVRIA_JOGO(_ZN17CManagerModeStats25CheckForLargestInvestmentEi) extern void uvria_CManagerModeStats_CheckForLargestInvestment(void *stats,int32_t quantia);
UVRIA_JOGO(_ZN13CProfileFeats15SetFeatCompleteE5EFeatbb) extern void uvria_CProfileFeats_SetFeatComplete(void *feitos,int32_t id,bool feito,bool avisa);
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantia);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern void *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo17SetInvestedInClubEv) extern void uvria_CSeasonMonthlyInfo_SetInvestedInClub(void *mes);
UVRIA_JOGO(_ZN7CSeason8AddMoneyE11EIncomeTypeibbb) extern void uvria_CSeason_AddMoney(int32_t tipo,int32_t quantia,bool a,bool b,bool c);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN7CSeason25GetSeasonProjectedBalanceEv) extern int32_t uvria_CSeason_GetSeasonProjectedBalance(void);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary12ms_eViewModeE) extern int32_t uvria_CFESSeasonFinanceSummary_vista;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary18ms_iCurrentBalanceE) extern int32_t uvria_CFESSeasonFinanceSummary_saldo;
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary26ms_iProjectedSeasonBalanceE) extern int32_t uvria_CFESSeasonFinanceSummary_projecao;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary16SetupIncomeTableEP8CFEPanel) extern void uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary19SetupStatementTableEP8CFEPanel) extern void uvria_CFESSeasonFinanceSummary_SetupStatementTable(uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN24CFESSeasonFinanceSummary9InitStatsEP8CFEPanel) extern void uvria_CFESSeasonFinanceSummary_InitStats(uvria_CFEPanel *painel);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som,float volume);
/* _ZN24CFESSeasonFinanceSummary15InvestConfirmCBEiPv @0024d380
*/
bool uvria_CFESSeasonFinanceSummary_InvestConfirmCB(int32_t escolha,uvria_CFEPanelScreen *tela)
{
    if (escolha!=0) return false;
    int32_t custo=uvria_CFECreditExchange_GetCredits(uvria_CFESSeasonFinanceSummary_troca);
    if (custo>uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile)) {
        const uvria_letra *titulo=uvria_FTSstring(0x5d);
        const uvria_letra *mensagem=uvria_FTSstring(0x63d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback,NULL,4,titulo,mensagem,0,NULL,0,128,false);
        return false;
    }
    int32_t dinheiro=uvria_CFECreditExchange_GetCash(uvria_CFESSeasonFinanceSummary_troca);
    int32_t faixa=custo==5000 ? 9 : custo/500;
    uvria_FootballAnalytics_LogEvent_valor(0x34,false,uvria_sInvestmentFlurryStrings[faixa],uvria_aEvents[0x34]);
    uvria_CManagerModeStats_CheckForLargestInvestment(uvria_MP_cMyProfile.estatisticas,dinheiro);
    uvria_CProfileFeats_SetFeatComplete(&uvria_MP_cMyProfile.feitos,0x19,true,true);
    uvria_CREDITS_eSpendTrigger=4; uvria_CCredits_SubtractCredits(custo);
    uvria_CSeasonMonthlyInfo_SetInvestedInClub(uvria_CSeason_GetMonthlyInfo());
    uvria_CSeason_AddMoney(6,dinheiro,true,true,false);
    uvria_CFESSeasonFinanceSummary_saldo=uvria_CSeason_GetBalance();
    uvria_CFESSeasonFinanceSummary_projecao=uvria_CSeason_GetSeasonProjectedBalance();
    uvria_CFESSeasonFinanceSummary_vista=0; uvria_CFESSeasonFinanceSummary_menu->selecao=0;
    uvria_CFESSeasonFinanceSummary_SetupIncomeTable(uvria_CFEPanelScreen_GetPanel(tela,1,0));
    uvria_CFESSeasonFinanceSummary_SetupStatementTable(uvria_CFEPanelScreen_GetPanel(tela,1,0));
    uvria_CFESSeasonFinanceSummary_InitStats(uvria_CFEPanelScreen_GetPanel(tela,0,0));
    uvria_CFESSeasonFinanceSummary_receitas->desconhecido_1c[0]=1;
    uvria_CFESSeasonFinanceSummary_despesas->desconhecido_1c[0]=1;
    uvria_CFESSeasonFinanceSummary_extrato->desconhecido_1c[0]=0;
    uvria_CFESSeasonFinanceSummary_troca->desconhecido_1c[0]=0;
    uvria_SNDFE_PlaySFX(0x27,1.0f); return false;
}

UVRIA_JOGO(dado_006c4e2c) extern int32_t uvria_larguras_resumo_financeiro[3];
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida,const uvria_letra *texto,int32_t limite);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *rotulo,...);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_EnableEb) extern void uvria_CFEScreen_Scroller_Enable(uvria_CFEScreen *este,bool ativo);
/* _ZN24CFESSeasonFinanceSummary6RenderEv @0024d600
*/
void uvria_CFESSeasonFinanceSummary_Render(uvria_CFESSeasonFinanceSummary *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    if (uvria_CFESSeasonFinanceSummary_vista==0) {
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
        float x=uvria_CFEComponent_GetDrawRect(&painel->peca).x;
        float y=uvria_CFEComponent_GetDrawRect(&painel->peca).y;
        float h=uvria_CFEComponent_GetDrawRect(&painel->peca).altura;
        float w=uvria_CFEComponent_GetDrawRect(&painel->peca).largura;
        x+=1.0f; y=(y+h)-17.0f;
        uvria_FTS2D_DrawRectCol(x,y,w-2.0f,16.0f,0xffe6293bu);
        uvria_FESU_SetFont(2); uvria_XGSFont_SetAlign(0); uvria_XGSFont_SetColour(0xffffffffu,0);
        uvria_letra titulo[256]; const uvria_letra *rotulo=uvria_FESU_Capitalize(titulo,uvria_FTSstring(0x8b2),256);
        y+=1.0f; uvria_XGSFont_PrintfUnicode(x+5.0f,y,rotulo);
        uvria_XGSFont_SetAlign(2);
        float pos=(x+(float)uvria_larguras_resumo_financeiro[0])+(float)(uvria_larguras_resumo_financeiro[1]/2);
        const uvria_letra *valor=uvria_FESU_GetMoneyString(uvria_CFESSeasonFinanceSummary_saldo,-1,-1,-1,true);
        uvria_XGSFont_PrintfUnicode(pos,y,valor);
        pos=((x+(float)uvria_larguras_resumo_financeiro[0])+(float)uvria_larguras_resumo_financeiro[1])+(float)(uvria_larguras_resumo_financeiro[2]/2);
        valor=uvria_FESU_GetMoneyString(uvria_CFESSeasonFinanceSummary_projecao,-1,-1,-1,true);
        uvria_XGSFont_PrintfUnicode(pos,y,valor);
        uvria_CFEScreen_Scroller_Enable(&este->tela.tela,false);
    }
    uvria_CFEComponent *menu=&uvria_CFESSeasonFinanceSummary_menu->base.peca; menu->vt->Render(menu);
}
