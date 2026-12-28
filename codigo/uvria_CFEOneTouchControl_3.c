/* Apresentação da ajuda de controle por um toque. */
#include "uvria_CFEOneTouchControl_3.h"
UVRIA_JOGO(_ZN18CFEOneTouchControl27m_pViewControlOptionsButtonE) extern uvria_CFEButton *uvria_CFEOneTouchControl_opcoes;
UVRIA_JOGO(_ZN18CFEOneTouchControl17m_pContinueButtonE) extern uvria_CFEButton *uvria_CFEOneTouchControl_continuar;
UVRIA_JOGO(_ZN18CFEOneTouchControl14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEOneTouchControl_caixa;
UVRIA_JOGO(_ZN18CFEOneTouchControl12m_fFontScaleE) extern float uvria_CFEOneTouchControl_escala;
UVRIA_JOGO(_ZN18CFEOneTouchControl7m_tRectE) extern uvria_TRect uvria_CFEOneTouchControl_retangulo;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo,float largura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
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

static const uvria_letra marcador_um_toque[]={0x2022,0};
static int32_t trunca(float x)
{
    if (x!=x) return 0;
    if (x>=2147483648.0f) return INT32_MAX;
    if (x<=-2147483648.0f) return INT32_MIN;
    return (int32_t)x;
}
static int32_t largura_caixa(void)
{
    float w=uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp(trunca(w-160.0f),trunca(w*0.5f),trunca(uvria_CContext_s_fViewportHeight));
}
static float largura_texto(void){return (float)(int32_t)((uint32_t)largura_caixa()-30u);}
static uvria_CXGSVector32x2 mede_texto(int32_t id,float recuo)
{
    float largura=largura_texto();
    if (recuo!=0.0f) largura=(largura-recuo)-5.0f;
    const uvria_letra *texto=uvria_FTSstring(id);
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,texto);
}
static float ajusta_escala(void)
{
    if (!(uvria_CContext_s_fViewportHeight-96.0f<=99999.0f)) return 100073.0f;
    float altura,limite;
    do {
        uvria_FESU_SetFontScale(uvria_CFEOneTouchControl_escala,-1.0f);
        uvria_CXGSVector32x2 sinal=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura_texto(),marcador_um_toque);
        uvria_CXGSVector32x2 med=mede_texto(0xa25,0.0f);
        altura=med.y+0.0f+4.0f;
        for(int32_t id=0xa26;id<=0xa2a;id++) {
            float largura=(largura_texto()-sinal.x)-5.0f;
            const uvria_letra *rotulo=uvria_FTSstring(id);
            med=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,rotulo);
            altura+=med.y;
            if(id!=0xa2a) altura+=2.0f;
        }
        med=mede_texto(0xa33,0.0f);
        altura=(altura+4.0f)+med.y;
        limite=uvria_CContext_s_fViewportHeight-96.0f;
        if (altura>limite) uvria_CFEOneTouchControl_escala=(limite/altura)*uvria_CFEOneTouchControl_escala;
    } while (altura>=limite);
    return altura+70.0f+4.0f;
}
static void posiciona_caixa(float altura)
{
    uvria_CFEComponent *p=&uvria_CFEOneTouchControl_caixa->peca;
    void (*set_w)(uvria_CFEComponent *,float)=p->vt->SetW;
    set_w(p,(float)largura_caixa());
    float meio=uvria_CContext_s_fViewportWidth*0.5f;
    p=&uvria_CFEOneTouchControl_caixa->peca;
    float x=meio-(float)(largura_caixa()/2);
    uvria_CFEComponent_SetDrawX(p,x);
    uvria_CFEComponent_SetTouchX(p,x);
    p=&uvria_CFEOneTouchControl_caixa->peca;
    p->vt->SetH(p,altura);
    p=&uvria_CFEOneTouchControl_caixa->peca;
    meio=uvria_CContext_s_fViewportHeight;
    float h=uvria_CFEComponent_GetDrawH(p);
    float y=meio*0.5f-h*0.5f;
    uvria_CFEComponent_SetDrawY(p,y);
    uvria_CFEComponent_SetTouchY(p,y);
    x=uvria_CFEComponent_GetDrawX(&uvria_CFEOneTouchControl_caixa->peca);
    y=uvria_CFEComponent_GetDrawY(&uvria_CFEOneTouchControl_caixa->peca);
    float w=uvria_CFEComponent_GetDrawW(&uvria_CFEOneTouchControl_caixa->peca);
    h=uvria_CFEComponent_GetDrawH(&uvria_CFEOneTouchControl_caixa->peca);
    uvria_XMATH_SetupRect(&uvria_CFEOneTouchControl_retangulo,x,y,w,h);
}
static void cria_botoes(void)
{
    uvria_TRect *r=&uvria_CFEOneTouchControl_retangulo;
    float x=r->x,w=r->largura;
    uvria_CFEButton *b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEOneTouchControl_opcoes=b;
    const uvria_letra *texto=uvria_FTSstring(0xa2b);
    float y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    float metade=(w-8.0f)*0.5f;
    uvria_CFEButton_Setup(b,texto,x+2.0f,y,metade,30.0f,0xff1c619fu,false,false);
    x=r->x;w=r->largura;
    b=uvria_novo(sizeof *b,0,0);
    uvria_CFEButton_cria(b);
    uvria_CFEOneTouchControl_continuar=b;
    texto=uvria_FTSstring(0x36);
    y=(((r->y+r->altura)-30.0f)-2.0f)-2.0f;
    uvria_CFEButton_Setup(b,texto,((x+w)-2.0f)-metade,y,metade,30.0f,0xff1c619fu,false,false);
}
/* _ZN18CFEOneTouchControl4InitEP11CMessageBox @001f69d8
*/
void uvria_CFEOneTouchControl_Init(uvria_CMessageBox *caixa)
{
    uvria_CFEOneTouchControl_caixa=caixa;
    uvria_CFEOneTouchControl_escala=1.0f;
    uvria_FESU_SetFont(2);
    posiciona_caixa(ajusta_escala());
    cria_botoes();
}

UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *rotulo,...);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);

static void renderiza_botao(uvria_CFEButton **slot)
{
    uvria_CFEButton *b=*slot;
    if (!b) return;
    uvria_CFEComponent *p=&uvria_CFEOneTouchControl_caixa->peca;
    float dy=p->vt->GetYOffset(p);
    uvria_CFEComponent_SetManualOffset(&b->peca,0.0f,dy);
    p=&(*slot)->peca;
    p->vt->Render(p);
}
static float renderiza_linha(int32_t id,float x,float y,float recuo)
{
    uvria_XGSFont_PrintfUnicode(x,y,marcador_um_toque);
    float largura=(largura_texto()-recuo)-5.0f;
    const uvria_letra *rotulo=uvria_FTSstring(id);
    uvria_XGSFont_PrintWrapfUnicode((x+recuo)+5.0f,y,2,largura,40.0f,rotulo);
    largura=(largura_texto()-recuo)-5.0f;
    rotulo=uvria_FTSstring(id);
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura,rotulo).y;
}
/* _ZN18CFEOneTouchControl6RenderEPv @001f7250
*/
void uvria_CFEOneTouchControl_Render(void *dados)
{
    (void)dados;
    uvria_FESU_SetFont(2);
    uvria_FESU_SetFontScale(uvria_CFEOneTouchControl_escala,-1.0f);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xff242424u,1.0f);
    uvria_XGSFont_SetColour(cor,0);
    uvria_CFEComponent *p=&uvria_CFEOneTouchControl_caixa->peca;
    float dy=p->vt->GetYOffset(p);
    uvria_TRect *r=&uvria_CFEOneTouchControl_retangulo;
    float x=r->x,y=r->y;
    uvria_CXGSVector32x2 sinal=uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2,largura_texto(),marcador_um_toque);
    uvria_XGSFont_SetAlign(2);
    float cx=r->x,w=r->largura;
    float largura=largura_texto();
    const uvria_letra *rotulo=uvria_FTSstring(0xa25);
    y=(dy+y)+20.0f;
    uvria_XGSFont_PrintWrapfUnicode(cx+w*0.5f,y+2.0f,2,largura,40.0f,rotulo);
    uvria_CXGSVector32x2 med=mede_texto(0xa25,0.0f);
    uvria_XGSFont_SetAlign(0);
    x+=15.0f;
    y=(y+med.y)+4.0f;
    float altura=0.0f;
    for(int32_t id=0xa26;id<=0xa2a;id++) {
        altura=renderiza_linha(id,x,y,sinal.x);
        if(id!=0xa2a) y=(y+altura)+2.0f;
    }
    uvria_XGSFont_SetAlign(2);
    cx=r->x;w=r->largura;
    largura=largura_texto();
    rotulo=uvria_FTSstring(0xa33);
    uvria_XGSFont_PrintWrapfUnicode(cx+w*0.5f,(y+altura)+4.0f,2,largura,40.0f,rotulo);
    renderiza_botao(&uvria_CFEOneTouchControl_opcoes);
    renderiza_botao(&uvria_CFEOneTouchControl_continuar);
}
