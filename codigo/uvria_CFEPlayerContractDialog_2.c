/* Desenho da proposta de contrato do jogador. */
#include "uvria_CFEComponent.h"
typedef struct {
    uint8_t desconhecido_0[0x24];
    uvria_letra nome[23];
    uint8_t desconhecido_52[0x74-0x52];
} uvria_PlayerContract_2;
UVRIA_LAYOUT_FIXO(uvria_PlayerContract_2,nome,0x24);
UVRIA_TAMANHO_FIXO(uvria_PlayerContract_2,0x74);
typedef struct {
    uint8_t desconhecido_0[0x2c];
    uint8_t duracao;
    uint8_t desconhecido_2d[3];
    int32_t salario;
    uint8_t desconhecido_34[12];
} uvria_StateContract_2;
UVRIA_TAMANHO_FIXO(uvria_StateContract_2,0x40);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog14ms_pMessageBoxE) extern uvria_CFEComponent *uvria_CFEPlayerContractDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog10ms_pPlayerE) extern uvria_PlayerContract_2 *uvria_CFEPlayerContractDialog_ms_pPlayer;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15ms_pPlayerStateE) extern uvria_StateContract_2 *uvria_CFEPlayerContractDialog_ms_pPlayerState;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ms_tRectE) extern uvria_TRect uvria_CFEPlayerContractDialog_ms_tRect;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ms_pMenuE) extern uvria_CFEComponent *uvria_CFEPlayerContractDialog_ms_pMenu;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog23ms_pOfferContractButtonE) extern uvria_CFEComponent *uvria_CFEPlayerContractDialog_ms_pOfferContractButton;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog16ms_pCancelButtonE) extern uvria_CFEComponent *uvria_CFEPlayerContractDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t modo);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t capacidade);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_Z28FESU_GetContractLengthStringi) extern const uvria_letra *uvria_FESU_GetContractLengthString(int32_t duracao);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *fmt,...);
UVRIA_JOGO(_ZN12CCompFinance14GetDesiredWageEP11TPlayerInfoi) extern int32_t uvria_CCompFinance_GetDesiredWage(uvria_PlayerContract_2 *jogador,int32_t tipo);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t opcao,bool flag);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
static float centro_contrato(void)
{
    return uvria_CFEPlayerContractDialog_ms_tRect.x+uvria_CFEPlayerContractDialog_ms_tRect.largura*0.5f;
}
static void desenha_contrato(uvria_CFEComponent *c,float y)
{
    if(c) {
        uvria_CFEComponent_SetManualOffset(c,0.0f,y-uvria_CFEPlayerContractDialog_ms_tRect.y);
        c->vt->Render(c);
    }
}

/* _ZN23CFEPlayerContractDialog6RenderEPv @001fd988
*/
void uvria_CFEPlayerContractDialog_Render(void *contexto)
{
    (void)contexto;
    uvria_CFEComponent *caixa=uvria_CFEPlayerContractDialog_ms_pMessageBox;
    (void)caixa->vt->GetYOffset(caixa);
    float y=uvria_CFEComponent_GetDrawY(caixa);
    uvria_FESU_SetFont(2); uvria_XGSFont_SetAlign(2); uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_letra nome[256],linha[256];
    uvria_FESU_Capitalize(nome,uvria_CFEPlayerContractDialog_ms_pPlayer->nome,256);
    uvria_CXGSVector32x2 medida=uvria_XGSFont_GetUnicodeTextDimensionsf(nome);
    uvria_XGSFont_PrintfUnicode(centro_contrato(),(y+10.0f)-medida.y*0.5f,nome);
    uvria_XGSFont_SetColour(0xff242424u,0);
    uvria_XGSFont_SetAlign(2);uvria_FESU_SetFont(3);
    float x=centro_contrato(),atual=y+22.0f;
    uvria_XGSFont_PrintfUnicode(x,atual,uvria_FTSstring(0x7ee));
    uvria_FESU_SetFont(2);
    atual+=22.0f;
    const uvria_letra *rotulo=uvria_FTSstring(0x7dd);
    const uvria_letra *valor=uvria_CFEPlayerContractDialog_ms_pPlayerState?
        uvria_FESU_GetContractLengthString(uvria_CFEPlayerContractDialog_ms_pPlayerState->duracao):uvria_FTSstring(0x717);
    uvria_xsprintf_c(linha,"%s: %s",rotulo,valor);
    uvria_XGSFont_PrintfUnicode(centro_contrato(),atual,linha);
    atual+=14.0f;
    rotulo=uvria_FTSstring(0x7d5);
    int32_t salario=uvria_CFEPlayerContractDialog_ms_pPlayerState?uvria_CFEPlayerContractDialog_ms_pPlayerState->salario:
        uvria_CCompFinance_GetDesiredWage(uvria_CFEPlayerContractDialog_ms_pPlayer,1);
    valor=uvria_FESU_GetMoneyString(salario,-1,-1,-1,true);
    uvria_xsprintf_c(linha,"%s: %s",rotulo,valor);
    uvria_XGSFont_PrintfUnicode(centro_contrato(),atual,linha);
    uvria_FESU_SetFont(3);
    x=centro_contrato();
    uvria_XGSFont_PrintfUnicode(x,atual+22.0f,uvria_FTSstring(0x7ef));
    desenha_contrato(uvria_CFEPlayerContractDialog_ms_pMenu,y);
    desenha_contrato(uvria_CFEPlayerContractDialog_ms_pOfferContractButton,y);
    desenha_contrato(uvria_CFEPlayerContractDialog_ms_pCancelButton,y);
}
