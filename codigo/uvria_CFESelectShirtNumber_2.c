/* Seleção de número de camisa. */
#include "uvria_CFEButton.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_CFEButton *uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float w,float h,uint32_t cor,bool flag1,bool flag2);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float y);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float w,float h);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);

UVRIA_JOGO(_ZN20CFESelectShirtNumber14ms_pMessageBoxE) extern uvria_CFEComponent *uvria_CFESelectShirtNumber_ms_pMessageBox;
UVRIA_JOGO(_ZN20CFESelectShirtNumber13ms_tArrowRectE) extern uvria_TRect uvria_CFESelectShirtNumber_ms_tArrowRect[4];
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pCancelE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pCancel;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pAcceptE) extern uvria_CFEButton *uvria_CFESelectShirtNumber_ms_pAccept;
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;

/* _ZN20CFESelectShirtNumber4InitEP11CMessageBox @0020c8dc
*/
void uvria_CFESelectShirtNumber_Init(uvria_CFEComponent *caixa)
{
    uvria_CFEEffects_StopAllAnimations();
    float w=(float)uvria_XMATH_Clamp((int32_t)(uvria_CContext_s_fViewportWidth-160.0f),(int32_t)(uvria_CContext_s_fViewportWidth*0.5f),(int32_t)uvria_CContext_s_fViewportHeight);
    uvria_CFESelectShirtNumber_ms_pMessageBox=caixa;
    uvria_TRect r;
    uvria_XMATH_SetupRect(&r,(uvria_CContext_s_fViewportWidth-w)*0.5f,(uvria_CContext_s_fViewportHeight-260.0f)*0.5f,w,260.0f);
    uvria_CFEComponent *c=uvria_CFESelectShirtNumber_ms_pMessageBox;
    uvria_CFEComponent_SetDrawX(c,r.x);uvria_CFEComponent_SetTouchX(c,r.x);
    c=uvria_CFESelectShirtNumber_ms_pMessageBox;
    uvria_CFEComponent_SetDrawY(c,r.y);uvria_CFEComponent_SetTouchY(c,r.y);
    c=uvria_CFESelectShirtNumber_ms_pMessageBox;c->vt->SetW(c,r.largura);
    c=uvria_CFESelectShirtNumber_ms_pMessageBox;c->vt->SetH(c,r.altura);
    float centro=r.x+r.largura*0.5f;
    float x0=(centro-25.0f)-7.0f,x1=centro+6.0f;
    float y=r.y+((r.altura-40.0f)-25.0f)*0.5f+20.0f;
    uvria_CFESelectShirtNumber_ms_tArrowRect[0]=(uvria_TRect){x0,y-50.0f,25.0f,25.0f};
    uvria_CFESelectShirtNumber_ms_tArrowRect[1]=(uvria_TRect){x1,y-50.0f,25.0f,25.0f};
    uvria_CFESelectShirtNumber_ms_tArrowRect[2]=(uvria_TRect){x0,y+35.0f,25.0f,25.0f};
    uvria_CFESelectShirtNumber_ms_tArrowRect[3]=(uvria_TRect){x1,y+35.0f,25.0f,25.0f};
    float largura=(r.largura-8.0f)*0.5f;
    uvria_CFEButton *b=uvria_novo(sizeof *b,0,0);
    (void)uvria_CFEButton_cria(b);
    uvria_CFESelectShirtNumber_ms_pCancel=b;
    const uvria_letra *texto=uvria_FTSstring(0xe7);
    float by=(((r.y+r.altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(b,texto,r.x+2.0f,by,largura,30.0f,0xff1c619fu,false,false);
    b=uvria_novo(sizeof *b,0,0);
    (void)uvria_CFEButton_cria(b);
    uvria_CFESelectShirtNumber_ms_pAccept=b;
    texto=uvria_FTSstring(0xe6);
    uvria_CFEButton_Setup(b,texto,((r.x+r.largura)-2.0f)-largura,by,largura,30.0f,0xff1c619fu,false,false);
    uvria_CFESelectShirtNumber_numero=-1;
}
