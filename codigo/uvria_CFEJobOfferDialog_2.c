/* Preparação da caixa de proposta de trabalho. */
#include "uvria_CFEButton.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_CFEButton *uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float w,float h,uint32_t cor,bool flag1,bool flag2);
UVRIA_JOGO(_ZN17CFEJobOfferDialog16ms_pAcceptButtonE) extern uvria_CFEButton *uvria_CFEJobOfferDialog_ms_pAcceptButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog17ms_pDeclineButtonE) extern uvria_CFEButton *uvria_CFEJobOfferDialog_ms_pDeclineButton;
UVRIA_JOGO(_ZN17CFEJobOfferDialog14ms_pMessageBoxE) extern uvria_CFEComponent *uvria_CFEJobOfferDialog_ms_pMessageBox;
UVRIA_JOGO(_ZN17CFEJobOfferDialog8ms_tRectE) extern uvria_TRect uvria_CFEJobOfferDialog_ms_tRect;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float w,float h);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);

static int32_t largura_oferta(void)
{
    return uvria_XMATH_Clamp((int32_t)(uvria_CContext_s_fViewportWidth-160.0f),(int32_t)(uvria_CContext_s_fViewportWidth*0.5f),(int32_t)uvria_CContext_s_fViewportHeight);
}

/* _ZN17CFEJobOfferDialog4InitEP11CMessageBox @001eb0f0
*/
void uvria_CFEJobOfferDialog_Init(uvria_CFEComponent *caixa)
{
    uvria_CFEButton *b=uvria_novo(sizeof *b,0,0);
    uvria_CFEJobOfferDialog_ms_pAcceptButton=uvria_CFEButton_cria(b);
    b=uvria_novo(sizeof *b,0,0);
    uvria_CFEJobOfferDialog_ms_pDeclineButton=uvria_CFEButton_cria(b);
    float meio=uvria_CContext_s_fViewportWidth*0.5f;
    uvria_CFEJobOfferDialog_ms_pMessageBox=caixa;
    float x=meio-(float)(largura_oferta()/2);
    uvria_CFEComponent_SetDrawX(caixa,x);
    uvria_CFEComponent_SetTouchX(caixa,x);
    uvria_CFEComponent *c=uvria_CFEJobOfferDialog_ms_pMessageBox;
    uvria_CFEComponent_SetDrawY(c,64.0f);
    uvria_CFEComponent_SetTouchY(c,64.0f);
    c=uvria_CFEJobOfferDialog_ms_pMessageBox;
    c->vt->SetW(c,(float)largura_oferta());
    c=uvria_CFEJobOfferDialog_ms_pMessageBox;
    c->vt->SetH(c,210.0f);
    x=uvria_CFEComponent_GetDrawX(uvria_CFEJobOfferDialog_ms_pMessageBox);
    float y=uvria_CFEComponent_GetDrawY(uvria_CFEJobOfferDialog_ms_pMessageBox);
    float w=uvria_CFEComponent_GetDrawW(uvria_CFEJobOfferDialog_ms_pMessageBox);
    float h=uvria_CFEComponent_GetDrawH(uvria_CFEJobOfferDialog_ms_pMessageBox);
    uvria_TRect *r=&uvria_CFEJobOfferDialog_ms_tRect;
    uvria_XMATH_SetupRect(r,x,y,w,h);
    x=r->x;w=r->largura;
    const uvria_letra *texto=uvria_FTSstring(0xe7);
    float largura=(w-8.0f)*0.5f;
    y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(uvria_CFEJobOfferDialog_ms_pDeclineButton,texto,x+2.0f,y,largura,30.0f,0xff1c619fu,false,false);
    x=r->x;w=r->largura;
    texto=uvria_FTSstring(0x37);
    y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(uvria_CFEJobOfferDialog_ms_pAcceptButton,texto,((x+w)-2.0f)-largura,y,largura,30.0f,0xff1c619fu,false,false);
    uvria_CFEEffects_StopAllAnimations();
}
