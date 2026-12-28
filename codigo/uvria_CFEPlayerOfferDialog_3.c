/* Preparação local da caixa de proposta de transferência. */
#include "uvria_CFEPlayerContractDialog_3.h"
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEPlayerOfferDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9ms_iOfferE) extern int32_t uvria_CFEPlayerOfferDialog_ms_iOffer;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_iCurrentValueE) extern int32_t uvria_CFEPlayerOfferDialog_valor_atual;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog14ms_iIncrementsE) extern int32_t uvria_CFEPlayerOfferDialog_incrementos;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ms_tRectE) extern uvria_TRect uvria_CFEPlayerOfferDialog_retangulo;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8ms_pMenuE) extern uvria_Menu_contrato_3 *uvria_CFEPlayerOfferDialog_ms_pMenu;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog15ms_pOfferButtonE) extern uvria_CFEButton *uvria_CFEPlayerOfferDialog_ms_pOfferButton;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog16ms_pCancelButtonE) extern uvria_CFEButton *uvria_CFEPlayerOfferDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern uvria_TPlayerInfo *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN12CCompFinance31GetIncrementsFromConvertedValueEi) extern int32_t uvria_CCompFinance_GetIncrementsFromConvertedValue(int32_t valor);
UVRIA_JOGO(_Z20XMATH_CountNumDigitsi) extern int32_t uvria_XMATH_CountNumDigits(int32_t valor);
UVRIA_JOGO(dado_00606d44) extern int32_t uvria_rotulo_contrato_oferta[2];
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *area,float x,float y,float largura,float altura);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float largura,float altura,uint32_t cor,bool a,bool b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_Menu_contrato_3 *uvria_CFEMenu_cria(uvria_Menu_contrato_3 *este,int32_t total,int32_t *itens,int32_t a,int32_t b,int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_Menu_contrato_3 *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,const int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor,bool converter,int32_t time);
UVRIA_JOGO(_ZN12CCompFinance5RoundERi) extern void uvria_CCompFinance_Round(int32_t *valor);
UVRIA_JOGO(_ZN12CCompFinance30GetIncrementsFromConvertedWageEi) extern int32_t uvria_CCompFinance_GetIncrementsFromConvertedWage(int32_t salario);
UVRIA_JOGO(_ZN7CFEMenu19SetOptionIncrementsEii) extern void uvria_CFEMenu_SetOptionIncrements(uvria_Menu_contrato_3 *este,int32_t i,int32_t passo);
UVRIA_JOGO(_ZN7CFEMenu20SetOptionProcessHoldEib) extern void uvria_CFEMenu_SetOptionProcessHold(uvria_Menu_contrato_3 *este,int32_t i,bool repetir);
UVRIA_JOGO(_ZN7CFEMenu10SetTextColEj) extern void uvria_CFEMenu_SetTextCol(uvria_Menu_contrato_3 *este,uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu11SetArrowColEj) extern void uvria_CFEMenu_SetArrowCol(uvria_Menu_contrato_3 *este,uint32_t cor);
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static int32_t largura_caixa(void)
{
    float w=uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp(trunca(w-160.0f),trunca(w*0.5f),trunca(uvria_CContext_s_fViewportHeight));
}
static void posiciona_caixa(uvria_CMessageBox *caixa)
{
    uvria_CFEComponent *p=&caixa->peca;
    void (*set_w)(uvria_CFEComponent*,float)=p->vt->SetW;
    uvria_CFEPlayerOfferDialog_ms_pMessageBox=caixa;
    set_w(p,(float)largura_caixa());
    p=&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca;
    p->vt->SetH(p,uvria_CFEPlayerOfferDialog_ms_iOffer<1?250.0f:280.0f);
    p=&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca;
    float meio=uvria_CContext_s_fViewportWidth*0.5f;
    float x=meio-(float)(largura_caixa()/2);
    uvria_CFEComponent_SetDrawX(p,x);
    uvria_CFEComponent_SetTouchX(p,x);
    p=&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca;
    float h=uvria_CContext_s_fViewportHeight;
    float altura=uvria_CFEComponent_GetDrawH(p);
    float y=(h-altura)*0.5f;
    uvria_CFEComponent_SetDrawY(p,y);
    uvria_CFEComponent_SetTouchY(p,y);
    x=uvria_CFEComponent_GetDrawX(&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca);
    y=uvria_CFEComponent_GetDrawY(&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca);
    float w=uvria_CFEComponent_GetDrawW(&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca);
    h=uvria_CFEComponent_GetDrawH(&uvria_CFEPlayerOfferDialog_ms_pMessageBox->peca);
    uvria_XMATH_SetupRect(&uvria_CFEPlayerOfferDialog_retangulo,x,y,w,h);
}
static void cria_botoes(void)
{
    uvria_TRect *r=&uvria_CFEPlayerOfferDialog_retangulo;
    float x=r->x,w=r->largura;
    uvria_CFEButton *b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEPlayerOfferDialog_ms_pOfferButton=b;
    b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEPlayerOfferDialog_ms_pCancelButton=b;
    const uvria_letra *rotulo=uvria_FTSstring(0xe7);
    float metade=(w-8.0f)*0.5f;
    float y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(b,rotulo,x+2.0f,y,metade,30.0f,0xff1c619fu,false,false);
    b=uvria_CFEPlayerOfferDialog_ms_pOfferButton;
    x=r->x+r->largura;
    rotulo=uvria_FTSstring(uvria_CFEPlayerOfferDialog_ms_iOffer==0?0x6d6:0x998);
    y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(b,rotulo,(x-2.0f)-metade,y,metade,30.0f,0xff1c619fu,false,false);
}
static void prepara_valor(void)
{
    uvria_CFEPlayerOfferDialog_valor_atual=uvria_CFEPlayerOfferDialog_ms_iOffer;
    int32_t convertido=uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerOfferDialog_ms_iOffer,false,-1);
    if (uvria_CFEPlayerOfferDialog_ms_iOffer<1) return;
    uvria_CCompFinance_Round(&convertido);
    if (uvria_XMATH_CountNumDigits(uvria_CFEPlayerOfferDialog_ms_iOffer)==3) uvria_CFEPlayerOfferDialog_ms_iOffer=1000;
    bool salario=uvria_CFEPlayerInfoDialog_ms_eMode==3;
    int32_t minimo,maximo;
    int32_t *rotulo;
    if(salario) {
        static const int32_t minimos[]={6000,8000,8000,9000},maximos[]={121000,171000,211000,231000};
        uint32_t setor=(uint32_t)uvria_CFEPlayerInfoDialog_jogador->setor;
        minimo=-1000;maximo=0;
        if(setor<4){minimo=minimos[setor];maximo=maximos[setor];}
        rotulo=uvria_rotulo_contrato_oferta;
    } else {
        (void)uvria_CCompFinance_GetConvertedMoneyValue(0x8f25820,false,-1);
        minimo=100000;maximo=0x8f25820;
        rotulo=uvria_rotulo_contrato_oferta+1;
    }
    uvria_Menu_contrato_3 *menu=uvria_novo(sizeof *menu,0,0);
    uvria_CFEPlayerOfferDialog_ms_pMenu=uvria_CFEMenu_cria(menu,1,rotulo,1,0,0);
    uvria_CFEMenu_SetOption(uvria_CFEPlayerOfferDialog_ms_pMenu,0,1,false,NULL,minimo,maximo,&uvria_CFEPlayerOfferDialog_ms_iOffer,1.0f,NULL,4);
    uvria_CFEPlayerOfferDialog_incrementos=salario?uvria_CCompFinance_GetIncrementsFromConvertedWage(convertido):uvria_CCompFinance_GetIncrementsFromConvertedValue(convertido);
    uvria_CFEPlayerOfferDialog_incrementos=uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerOfferDialog_incrementos,salario,-1);
    uvria_TRect *r=&uvria_CFEPlayerOfferDialog_retangulo;
    uvria_CFEComponent_SetPosition(&uvria_CFEPlayerOfferDialog_ms_pMenu->peca,r->x+2.0f,(r->y+r->altura)-64.0f,0,NULL);
    uvria_CFEMenu_SetOptionIncrements(uvria_CFEPlayerOfferDialog_ms_pMenu,0,uvria_CFEPlayerOfferDialog_incrementos);
    uvria_CFEMenu_SetOptionProcessHold(uvria_CFEPlayerOfferDialog_ms_pMenu,0,true);
    uvria_CFEPlayerOfferDialog_ms_pMenu->largura=r->largura+r->largura;
    uvria_CFEMenu_SetTextCol(uvria_CFEPlayerOfferDialog_ms_pMenu,0xff242424u);
    uvria_CFEMenu_SetArrowCol(uvria_CFEPlayerOfferDialog_ms_pMenu,0xff1c619fu);
}
/* _ZN20CFEPlayerOfferDialog4InitEP11CMessageBox @0020002c
*/
void uvria_CFEPlayerOfferDialog_Init(uvria_CMessageBox *caixa)
{
    posiciona_caixa(caixa);
    cria_botoes();
    prepara_valor();
}
