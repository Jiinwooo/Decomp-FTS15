/* Prepara a caixa e as propostas da interface de contrato de jogador. */
#include "uvria_CFEPlayerContractDialog_3.h"
UVRIA_JOGO(_ZN23CFEPlayerContractDialog10ms_pPlayerE) extern uvria_TPlayerInfo *uvria_CFEPlayerContractDialog_ms_pPlayer;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15ms_pPlayerStateE) extern uvria_Estado_contrato_3 *uvria_CFEPlayerContractDialog_ms_pPlayerState;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog13ms_iWageOfferE) extern int32_t uvria_CFEPlayerContractDialog_salario;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog9ms_iYearsE) extern int32_t uvria_CFEPlayerContractDialog_anos;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15ms_iCurrentWageE) extern int32_t uvria_CFEPlayerContractDialog_salario_atual;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog14ms_iIncrementsE) extern int32_t uvria_CFEPlayerContractDialog_incrementos;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog19ms_bContractOfferedE) extern bool uvria_CFEPlayerContractDialog_oferta_feita;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ms_tRectE) extern uvria_TRect uvria_CFEPlayerContractDialog_ms_tRect;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ms_pMenuE) extern uvria_Menu_contrato_3 *uvria_CFEPlayerContractDialog_ms_pMenu;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog23ms_pOfferContractButtonE) extern uvria_CFEButton *uvria_CFEPlayerContractDialog_ms_pOfferContractButton;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog16ms_pCancelButtonE) extern uvria_CFEButton *uvria_CFEPlayerContractDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEPlayerContractDialog_ms_pMessageBox;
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
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_Menu_contrato_3 *uvria_CFEMenu_cria(uvria_Menu_contrato_3 *este,int32_t total,int32_t *itens,int32_t a,int32_t b,int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_Menu_contrato_3 *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,const int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CCompFinance14GetDesiredWageEP11TPlayerInfoi) extern int32_t uvria_CCompFinance_GetDesiredWage(uvria_TPlayerInfo *jogador,int32_t tipo);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor,bool converter,int32_t time);
UVRIA_JOGO(_ZN12CCompFinance5RoundERi) extern void uvria_CCompFinance_Round(int32_t *valor);
UVRIA_JOGO(_ZN12CCompFinance30GetIncrementsFromConvertedWageEi) extern int32_t uvria_CCompFinance_GetIncrementsFromConvertedWage(int32_t salario);
UVRIA_JOGO(_ZN7CFEMenu19SetOptionIncrementsEii) extern void uvria_CFEMenu_SetOptionIncrements(uvria_Menu_contrato_3 *este,int32_t i,int32_t passo);
UVRIA_JOGO(_ZN7CFEMenu20SetOptionProcessHoldEib) extern void uvria_CFEMenu_SetOptionProcessHold(uvria_Menu_contrato_3 *este,int32_t i,bool repetir);
UVRIA_JOGO(_ZN7CFEMenu10SetTextColEj) extern void uvria_CFEMenu_SetTextCol(uvria_Menu_contrato_3 *este,uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu11SetArrowColEj) extern void uvria_CFEMenu_SetArrowCol(uvria_Menu_contrato_3 *este,uint32_t cor);
UVRIA_JOGO(dado_00606cd4) extern const int32_t uvria_rotulos_anos_contrato[5];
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
static void cria_botoes(void)
{
    uvria_CFEButton *b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEPlayerContractDialog_ms_pOfferContractButton=b;
    b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEPlayerContractDialog_ms_pCancelButton=b;
}
static void posiciona_caixa(uvria_CMessageBox *caixa)
{
    uvria_CFEPlayerContractDialog_ms_pMessageBox=caixa;
    float meio=uvria_CContext_s_fViewportWidth*0.5f;
    float x=meio-(float)(largura_caixa()/2);
    uvria_CFEComponent_SetDrawX(&caixa->peca,x);
    uvria_CFEComponent_SetTouchX(&caixa->peca,x);
    uvria_CFEComponent *p=&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca;
    uvria_CFEComponent_SetDrawY(p,64.0f);
    uvria_CFEComponent_SetTouchY(p,64.0f);
    p=&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca;
    void (*set_w)(uvria_CFEComponent*,float)=p->vt->SetW;
    set_w(p,(float)largura_caixa());
    p=&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca;
    p->vt->SetH(p,220.0f);
    x=uvria_CFEComponent_GetDrawX(&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca);
    float y=uvria_CFEComponent_GetDrawY(&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca);
    float w=uvria_CFEComponent_GetDrawW(&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca);
    float h=uvria_CFEComponent_GetDrawH(&uvria_CFEPlayerContractDialog_ms_pMessageBox->peca);
    uvria_XMATH_SetupRect(&uvria_CFEPlayerContractDialog_ms_tRect,x,y,w,h);
}
static void rotula_botoes(void)
{
    uvria_TRect *r=&uvria_CFEPlayerContractDialog_ms_tRect;
    float x=r->x,w=r->largura;
    uvria_CFEButton *b=uvria_CFEPlayerContractDialog_ms_pCancelButton;
    const uvria_letra *rotulo=uvria_FTSstring(0xe7);
    float metade=(w-8.0f)*0.5f;
    float y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(b,rotulo,x+2.0f,y,metade,30.0f,0xff1c619fu,false,false);
    b=uvria_CFEPlayerContractDialog_ms_pOfferContractButton;
    x=r->x+r->largura;
    rotulo=uvria_FTSstring(uvria_CFEPlayerContractDialog_ms_pPlayerState?0x7ed:0xa7c);
    y=(r->y+r->altura)-34.0f;
    uvria_CFEButton_Setup(b,rotulo,(x-2.0f)-metade,y,metade,30.0f,0xff1c619fu,false,false);
}
static void cria_menu(void)
{
    uvria_CFEEffects_StopAllAnimations();
    uvria_Estado_contrato_3 *estado=uvria_CFEPlayerContractDialog_ms_pPlayerState;
    uvria_CFEPlayerContractDialog_anos=estado?estado->anos:0;
    static const int32_t minimos[]={6000,8000,8000,9000},maximos[]={121000,171000,211000,231000};
    uint32_t setor=(uint32_t)uvria_CFEPlayerContractDialog_ms_pPlayer->setor;
    int32_t minimo=-1000,maximo=0;
    if(setor<4){minimo=minimos[setor];maximo=maximos[setor];}
    uvria_Menu_contrato_3 *menu=uvria_novo(sizeof *menu,0,0);
    uvria_CFEPlayerContractDialog_ms_pMenu=uvria_CFEMenu_cria(menu,2,NULL,1,0,0);
    uvria_TRect *r=&uvria_CFEPlayerContractDialog_ms_tRect;
    uvria_CFEComponent_SetPosition(&uvria_CFEPlayerContractDialog_ms_pMenu->peca,r->x+3.0f,(r->y+r->altura)-110.0f,0,NULL);
    uvria_CFEMenu_SetOption(uvria_CFEPlayerContractDialog_ms_pMenu,0,2,false,uvria_rotulos_anos_contrato,uvria_CFEPlayerContractDialog_anos,estado?5:1,&uvria_CFEPlayerContractDialog_anos,1.0f,NULL,0);
    estado=uvria_CFEPlayerContractDialog_ms_pPlayerState;
    uvria_CFEPlayerContractDialog_salario_atual=estado?estado->salario:uvria_CCompFinance_GetDesiredWage(uvria_CFEPlayerContractDialog_ms_pPlayer,1);
    int32_t convertido=uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerContractDialog_salario_atual,false,-1);
    uvria_CCompFinance_Round(&convertido);
    uvria_CFEMenu_SetOption(uvria_CFEPlayerContractDialog_ms_pMenu,1,2,false,NULL,minimo,maximo,&uvria_CFEPlayerContractDialog_salario,1.0f,NULL,4);
    uvria_CFEPlayerContractDialog_incrementos=uvria_CCompFinance_GetIncrementsFromConvertedWage(convertido);
    uvria_CFEPlayerContractDialog_incrementos=uvria_CCompFinance_GetConvertedMoneyValue(uvria_CFEPlayerContractDialog_incrementos,true,-1);
    uvria_CFEMenu_SetOptionIncrements(uvria_CFEPlayerContractDialog_ms_pMenu,1,uvria_CFEPlayerContractDialog_incrementos);
    uvria_CFEMenu_SetOptionProcessHold(uvria_CFEPlayerContractDialog_ms_pMenu,1,true);
    uvria_CFEPlayerContractDialog_ms_pMenu->altura=20.0f;
    uvria_CFEPlayerContractDialog_ms_pMenu->largura=r->largura-6.0f;
    uvria_CFEMenu_SetTextCol(uvria_CFEPlayerContractDialog_ms_pMenu,0xff242424u);
    uvria_CFEMenu_SetArrowCol(uvria_CFEPlayerContractDialog_ms_pMenu,0xff1c619fu);
    uvria_CFEPlayerContractDialog_oferta_feita=false;
}
/* _ZN23CFEPlayerContractDialog4InitEP11CMessageBox @001fd3a8
*/
void uvria_CFEPlayerContractDialog_Init(uvria_CMessageBox *caixa)
{
    cria_botoes();
    posiciona_caixa(caixa);
    rotula_botoes();
    cria_menu();
}
