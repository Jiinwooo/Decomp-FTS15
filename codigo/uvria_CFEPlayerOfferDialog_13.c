/* Quadro da oferta por um jogador: valor, dados do jogador e os botões de oferecer e cancelar. */
#include "uvria_CMessageBox.h"
#include "uvria_CFEComponent.h"
#include "uvria_CTeamManagement.h"
#include "uvria_TPlayerInfo.h"

enum { TEXTO = 256, UVRIA_FICHA_EMPRESTIMO = 3, ELENCO_CHEIO = 32 };
#define UVRIA_CINZA 0xff242424u

UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor,bool converter,int32_t time);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9ms_iOfferE) extern int32_t uvria_CFEPlayerOfferDialog_ms_iOffer;
UVRIA_JOGO(_ZN12CCompFinance5RoundERi) extern void uvria_CCompFinance_Round(int32_t *valor);
UVRIA_JOGO(_ZN12CCompFinance31GetIncrementsFromConvertedValueEi) extern int uvria_CCompFinance_GetIncrementsFromConvertedValue(int32_t valor);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog14ms_iIncrementsE) extern int32_t uvria_CFEPlayerOfferDialog_incrementos;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_t3DPlayerRectE) extern uvria_TRect uvria_CFEPlayerOfferDialog_ms_t3DPlayerRect;
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ms_tRectE) extern uvria_TRect uvria_CFEPlayerOfferDialog_retangulo;
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog10ms_tPlayerE) extern uvria_TPlayerInfo uvria_CFEPlayerOfferDialog_ms_tPlayer;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEPlayerOfferDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog20ms_pPlayerInfoDialogE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ms_pMenuE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pMenu;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog15ms_pOfferButtonE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pOfferButton;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_pCancelButtonE) extern uvria_CFEComponent *uvria_CFEPlayerOfferDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN7CFEMenu19SetOptionIncrementsEii) extern void uvria_CFEMenu_SetOptionIncrements(uvria_CFEComponent *este, int32_t indice, int32_t passo);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(uvria_CFEComponent *este, int32_t *passo, int32_t indice);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog17RenderDefaultInfoEP5TRect) extern void uvria_CFEPlayerInfoDialog_RenderDefaultInfo(uvria_CFEComponent *este, uvria_TRect *area);
UVRIA_JOGO(_ZN18CMessageBoxHandler12IsTopMessageEP11CMessageBox) extern bool uvria_CMessageBoxHandler_IsTopMessage(const uvria_CMessageBox *caixa);

/* A oferta em dinheiro do país do usuário, arredondada, e o passo do botão de mais e menos para esse valor. */
static int32_t passo_da_oferta(int32_t *convertida)
{
    *convertida = uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerOfferDialog_ms_iOffer, false, -1);
    uvria_CCompFinance_Round(convertida);
    return uvria_CCompFinance_GetIncrementsFromConvertedValue(*convertida);
}

static void processa_menu(void)
{
    int32_t convertida, sentido;
    bool compra = uvria_CFEPlayerInfoDialog_ms_eMode != UVRIA_FICHA_EMPRESTIMO;
    if (compra) {
        uvria_CFEPlayerOfferDialog_incrementos = passo_da_oferta(&convertida);
        uvria_CFEPlayerOfferDialog_incrementos = uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerOfferDialog_incrementos, true, -1);
        uvria_CFEMenu_SetOptionIncrements(uvria_CFEPlayerOfferDialog_ms_pMenu, 0, uvria_CFEPlayerOfferDialog_incrementos);
    }
    uvria_CFEPlayerOfferDialog_ms_pMenu->vt->Process(uvria_CFEPlayerOfferDialog_ms_pMenu);
    bool mudou = uvria_CFEMenu_OptionChanged(uvria_CFEPlayerOfferDialog_ms_pMenu, &sentido, 0);
    if (!compra || !mudou) return;
    int32_t passo = uvria_CCompFinance_GetConvertedMoneyValue(passo_da_oferta(&convertida), true, -1);
    if (uvria_CFEPlayerOfferDialog_incrementos != passo && sentido == -1) {        /* desceu de faixa: tira só o passo menor */
        uvria_CFEPlayerOfferDialog_ms_iOffer += uvria_CFEPlayerOfferDialog_incrementos - passo;
        convertida = uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerOfferDialog_ms_iOffer, false, -1);
    }
    uvria_CFEPlayerOfferDialog_ms_iOffer = uvria_CCompFinance_GetConvertedMoneyValue(convertida, true, -1);
}

/* _ZN20CFEPlayerOfferDialog7ProcessEv @001ffbc8

 * ret(uvria_FTSstring)@0x746=texto:%d ret(uvria_FTSstring)@0x805=texto:%s */
int32_t uvria_CFEPlayerOfferDialog_Process(void)
{
    uvria_letra texto[TEXTO], nome[TEXTO];
    uvria_CFEPlayerInfoDialog_Show3DPlayer();
    if (uvria_CFEPlayerOfferDialog_ms_pMenu) processa_menu();
    uvria_CFEComponent *ficha = uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog;
    if (ficha) ficha->vt->Process(ficha);
    if (uvria_CFEPlayerOfferDialog_ms_pCancelButton->vt->Process(uvria_CFEPlayerOfferDialog_ms_pCancelButton)) return true;
    if (!uvria_CFEPlayerOfferDialog_ms_pOfferButton->vt->Process(uvria_CFEPlayerOfferDialog_ms_pOfferButton)) return false;
    if (uvria_CTeamLineup_GetNumPlayers(uvria_CTeamManagement_GetLineup(uvria_CSeason_GetTeamManagement())) == ELENCO_CHEIO) {
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x746), ELENCO_CHEIO);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x68d), texto, 0, NULL, 0, 128, false);
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        return false;
    }
    if (uvria_CFEPlayerInfoDialog_ms_eMode != UVRIA_FICHA_EMPRESTIMO && uvria_CFEPlayerOfferDialog_ms_iOffer > 0
        && uvria_CFEPlayerOfferDialog_ms_iOffer > uvria_CSeason_GetBalance()) {
        /* A original monta o aviso de saldo e não mostra: quem avisa é a confirmação da oferta. */
        const uvria_letra *formato = uvria_FTSstring(0x805);
        uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetPlayerName(nome, &uvria_CFEPlayerOfferDialog_ms_tPlayer, 300.0f));
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    }
    uvria_CFEPlayerOfferDialog_ms_pMessageBox->selecao = 0;
    return true;
}

static void mostra_titulo(const uvria_TRect *quadro, float desvio)
{
    uvria_letra texto[TEXTO];
    const uvria_letra *jogador = uvria_CFEPlayerOfferDialog_ms_tPlayer.nomes[1];
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    if (uvria_CFEPlayerInfoDialog_ms_eMode == UVRIA_FICHA_EMPRESTIMO) uvria_xsnprintf(texto, TEXTO, u"%s - %s", uvria_FTSstring(0xa7c), jogador);
    else uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x992), jogador);
    uvria_FESU_Capitalize(texto, texto, TEXTO);         /* em cima do próprio texto, como na original */
    float altura = uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y;
    uvria_XGSFont_PrintfUnicode(quadro->x + quadro->largura * 0.5f, desvio + (quadro->y + (20.0f - altura) * 0.5f), u"%s", texto);
    uvria_XGSFont_SetColour(UVRIA_CINZA, 0);
}

static void mostra_ficha(const uvria_TRect *quadro, float desvio)
{
    bool com_valor = uvria_CFEPlayerOfferDialog_ms_iOffer > 0;
    uvria_TRect area = { quadro->x + 3.0f, desvio + 5.0f + quadro->y, quadro->largura, quadro->altura + (com_valor ? -140.0f : -110.0f) };
    uvria_CFEPlayerInfoDialog_RenderDefaultInfo(uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog, &area);
    if (!uvria_CFEPlayerOfferDialog_ms_pMessageBox || !uvria_CMessageBoxHandler_IsTopMessage(uvria_CFEPlayerOfferDialog_ms_pMessageBox)) return;
    area.y += 20.0f;
    uvria_CFEPlayerOfferDialog_ms_t3DPlayerRect = area;
}

static void mostra_valor(const uvria_TRect *quadro, float desvio)
{
    uvria_CFEComponent *menu = uvria_CFEPlayerOfferDialog_ms_pMenu;
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(UVRIA_CINZA, 0);
    uvria_CFEComponent_SetManualOffset(menu, 0.0f, desvio);
    uvria_CFEPlayerOfferDialog_ms_pMenu->vt->Render(uvria_CFEPlayerOfferDialog_ms_pMenu);
    uvria_XGSFont_SetAlign(0);
    float x = uvria_CFEComponent_GetDrawX(uvria_CFEPlayerOfferDialog_ms_pMenu) + 10.0f;
    float y = uvria_CFEComponent_GetDrawY(uvria_CFEPlayerOfferDialog_ms_pMenu) - 18.0f;
    bool emprestimo = uvria_CFEPlayerInfoDialog_ms_eMode == UVRIA_FICHA_EMPRESTIMO;
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", uvria_FTSstring(emprestimo ? 0x7e7 : 0x8b3));
    uvria_XGSFont_SetAlign(2);
    if (emprestimo) {
        x = uvria_CFEComponent_GetDrawX(uvria_CFEPlayerOfferDialog_ms_pMenu);
        x += uvria_CFEComponent_GetDrawW(uvria_CFEPlayerOfferDialog_ms_pMenu) * 3.0f * 0.25f;
        y = uvria_CFEComponent_GetDrawY(uvria_CFEPlayerOfferDialog_ms_pMenu) - 18.0f;
        uvria_XGSFont_PrintfUnicode(x - 2.0f, y, u"%s", uvria_FTSstring(0x7e8));
    } else {
        y = uvria_CFEComponent_GetDrawY(uvria_CFEPlayerOfferDialog_ms_pMenu) - 18.0f;
        uvria_XGSFont_PrintfUnicode(quadro->x + quadro->largura * 3.0f * 0.25f - 2.0f, y, u"%s", uvria_FESU_GetMoneyString(uvria_CSeason_GetBalance(), -1, -1, -1, true));
    }
}

/* Jogador sem clube: não há valor a escolher. */
static void mostra_sem_valor(const uvria_TRect *quadro, float desvio)
{
    uvria_letra texto[TEXTO];
    uvria_XGSFont_SetColour(UVRIA_CINZA, 0);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x90c), uvria_CFEPlayerOfferDialog_ms_tPlayer.nomes[1]);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintWrapfUnicode(quadro->x + quadro->largura * 0.5f, desvio + (quadro->y + quadro->altura - 60.0f), 2, quadro->largura, 18.0f, u"%s", texto);
}

static void mostra_botao(uvria_CFEComponent *const *botao, float desvio)
{
    uvria_CFEComponent_SetManualOffset(*botao, 0.0f, desvio);
    (*botao)->vt->Render(*botao);
}

/* _ZN20CFEPlayerOfferDialog6RenderEPv @00200688

 * ret(uvria_FTSstring)@0x992,0x90c=texto:%s */
void uvria_CFEPlayerOfferDialog_Render(void *dados)
{
    (void)dados;
    const uvria_TRect *quadro = &uvria_CFEPlayerOfferDialog_retangulo;
    uvria_CFEComponent *caixa = (uvria_CFEComponent *)(void *)uvria_CFEPlayerOfferDialog_ms_pMessageBox;
    float desvio = caixa->vt->GetYOffset(caixa);
    uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)(void *)uvria_CFEPlayerOfferDialog_ms_pMessageBox);
    mostra_titulo(quadro, desvio);
    if (uvria_CFEPlayerOfferDialog_ms_pPlayerInfoDialog) mostra_ficha(quadro, desvio);
    if (uvria_CFEPlayerOfferDialog_ms_pMenu) mostra_valor(quadro, desvio);
    else mostra_sem_valor(quadro, desvio);
    mostra_botao(&uvria_CFEPlayerOfferDialog_ms_pOfferButton, desvio);
    mostra_botao(&uvria_CFEPlayerOfferDialog_ms_pCancelButton, desvio);
}
