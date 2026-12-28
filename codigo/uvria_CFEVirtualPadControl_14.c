/* Diálogo dos controles virtuais: mede a ajuda para a caixa caber na tela e a desenha. */
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"

enum { UVRIA_TEXTO_ABERTURA = 0xa2c, UVRIA_PRIMEIRA_DICA = 0xa2d, UVRIA_ULTIMA_DICA = 0xa32, UVRIA_TEXTO_FECHO = 0xa33 };

UVRIA_JOGO(_ZN20CFEVirtualPadControl14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEVirtualPadControl_caixa;
UVRIA_JOGO(_ZN20CFEVirtualPadControl12m_fFontScaleE) extern float uvria_CFEVirtualPadControl_m_fFontScale;
UVRIA_JOGO(_ZN20CFEVirtualPadControl7m_tRectE) extern uvria_TRect uvria_CFEVirtualPadControl_m_tRect;
UVRIA_JOGO(_ZN20CFEVirtualPadControl27m_pViewControlOptionsButtonE) extern uvria_CFEButton *uvria_CFEVirtualPadControl_opcoes;
UVRIA_JOGO(_ZN20CFEVirtualPadControl17m_pContinueButtonE) extern uvria_CFEButton *uvria_CFEVirtualPadControl_continuar;
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern uvria_CFEButton *uvria_CFEButton_cria(uvria_CFEButton *este);

static const uvria_letra marcador[] = u"\x2022";      /* a bolinha de cada dica */

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
/* A caixa ocupa a tela menos 160, nunca menos que a metade. */
static int32_t largura_da_caixa(void)
{
    float largura = uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp((int32_t)(largura + -160.0f), (int32_t)(largura * 0.5f), (int32_t)uvria_CContext_s_fViewportHeight);
}

static float largura_do_texto(void)
{
    return (float)(largura_da_caixa() - 30);
}

UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t,float,const uvria_letra *,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static float altura_do_texto(int32_t texto, float recuo)
{
    float largura = largura_do_texto();
    if (texto >= UVRIA_PRIMEIRA_DICA && texto <= UVRIA_ULTIMA_DICA) largura = largura - recuo + -5.0f;
    return uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura, uvria_FTSstring(texto)).y;
}

UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
static float mede_ajuda(void)
{
    uvria_FESU_SetFontScale(uvria_CFEVirtualPadControl_m_fFontScale, -1.0f);
    float recuo = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura_do_texto(), marcador).x;
    float total = altura_do_texto(UVRIA_TEXTO_ABERTURA, 0.0f) + 4.0f;
    for (int32_t dica = UVRIA_PRIMEIRA_DICA; dica <= UVRIA_ULTIMA_DICA; ++dica)
        total = total + altura_do_texto(dica, recuo) + (dica == UVRIA_ULTIMA_DICA ? 4.0f : 2.0f);
    return total + altura_do_texto(UVRIA_TEXTO_FECHO, 0.0f);
}

UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este,float x);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este,float valor);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z15XMATH_SetupRectP5TRectffff) extern void uvria_XMATH_SetupRect(uvria_TRect *r,float x,float y,float largura,float altura);
static void ajusta_caixa(float altura)
{
    uvria_CFEComponent *caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    caixa->vt->SetW(caixa, (float)largura_da_caixa());
    float meio = uvria_CContext_s_fViewportWidth * 0.5f;
    caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    float x = meio - (float)(largura_da_caixa() / 2);
    uvria_CFEComponent_SetDrawX(caixa, x);
    uvria_CFEComponent_SetTouchX(caixa, x);
    caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    caixa->vt->SetH(caixa, altura);
    caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    float y = uvria_CContext_s_fViewportHeight * 0.5f;
    y = y - uvria_CFEComponent_GetDrawH(caixa) * 0.5f;
    uvria_CFEComponent_SetDrawY(caixa, y);
    uvria_CFEComponent_SetTouchY(caixa, y);

    x = uvria_CFEComponent_GetDrawX(&uvria_CFEVirtualPadControl_caixa->peca);
    y = uvria_CFEComponent_GetDrawY(&uvria_CFEVirtualPadControl_caixa->peca);
    float largura = uvria_CFEComponent_GetDrawW(&uvria_CFEVirtualPadControl_caixa->peca);
    uvria_XMATH_SetupRect(&uvria_CFEVirtualPadControl_m_tRect, x, y, largura, uvria_CFEComponent_GetDrawH(&uvria_CFEVirtualPadControl_caixa->peca));
}

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_CFEButton *novo_botao(void)
{
    return uvria_CFEButton_cria(uvria_novo(sizeof(uvria_CFEButton), 0, 0));
}

UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float largura,float altura,uint32_t cor,bool a,bool b);
static void poe_botao(uvria_CFEButton *botao, const uvria_letra *texto, float x, float largura)
{
    const uvria_TRect *r = &uvria_CFEVirtualPadControl_m_tRect;
    uvria_CFEButton_Setup(botao, texto, x, r->y + r->altura + -30.0f + -2.0f + -2.0f, largura, 30.0f, 0xff1c619f, false, false);
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
/* _ZN20CFEVirtualPadControl4InitEP11CMessageBox @00225708 : diminui a letra até a ajuda caber e põe os dois botões no rodapé.
 * trecho morto 0x225768..0x22576c: só com uma tela de mais de 100 mil pontos de altura a primeira medida seria pulada.
*/
void uvria_CFEVirtualPadControl_Init(uvria_CMessageBox *caixa)
{
    uvria_CFEVirtualPadControl_caixa = caixa;
    uvria_CFEVirtualPadControl_m_fFontScale = 1.0f;
    uvria_FESU_SetFont(2);
    float altura = 99999.0f, sobra = uvria_CContext_s_fViewportHeight + -96.0f;
    while (altura >= sobra) {
        altura = mede_ajuda();
        sobra = uvria_CContext_s_fViewportHeight + -96.0f;
        if (altura > sobra) uvria_CFEVirtualPadControl_m_fFontScale = sobra / altura * uvria_CFEVirtualPadControl_m_fFontScale;
    }
    ajusta_caixa(altura + 70.0f + 4.0f);

    const uvria_TRect *r = &uvria_CFEVirtualPadControl_m_tRect;
    float x = r->x, largura = r->largura;
    uvria_CFEButton *botao = novo_botao();
    uvria_CFEVirtualPadControl_opcoes = botao;
    float metade = (largura + -8.0f) * 0.5f;
    poe_botao(botao, uvria_FTSstring(0xa2b), x + 2.0f, metade);
    x = r->x;
    largura = r->largura;
    botao = novo_botao();
    uvria_CFEVirtualPadControl_continuar = botao;
    poe_botao(botao, uvria_FTSstring(0x36), x + largura + -2.0f - metade, metade);
}

UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float,float,int32_t,float,float,const uvria_letra *,...);
static void escreve_no_centro(int32_t texto, float x, float largura_total, float y)
{
    float largura = largura_do_texto();
    uvria_XGSFont_PrintWrapfUnicode(largura_total * 0.5f + x, y, 2, largura, 40.0f, uvria_FTSstring(texto));
}

UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);
/* O botão acompanha a rolagem da caixa. */
static void desenha_botao(uvria_CFEButton *const *lugar)
{
    uvria_CFEComponent *botao = (uvria_CFEComponent *)*lugar;
    if (!botao) return;
    uvria_CFEComponent *caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    uvria_CFEComponent_SetManualOffset(botao, 0.0f, caixa->vt->GetYOffset(caixa));
    botao = (uvria_CFEComponent *)*lugar;
    botao->vt->Render(botao);
}

UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
/* _ZN20CFEVirtualPadControl6RenderEPv @00226008
*/
void uvria_CFEVirtualPadControl_Render(void *dados)
{
    (void)dados;
    uvria_FESU_SetFont(2);
    uvria_FESU_SetFontScale(uvria_CFEVirtualPadControl_m_fFontScale, -1.0f);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xff242424, 1.0f), 0);
    uvria_CFEComponent *caixa = &uvria_CFEVirtualPadControl_caixa->peca;
    float desvio = caixa->vt->GetYOffset(caixa);
    const uvria_TRect *r = &uvria_CFEVirtualPadControl_m_tRect;
    float x = r->x + 15.0f, y = desvio + r->y + 20.0f;
    float recuo = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, largura_do_texto(), marcador).x;
    uvria_XGSFont_SetAlign(2);
    escreve_no_centro(UVRIA_TEXTO_ABERTURA, r->x, r->largura, y);
    y = y + altura_do_texto(UVRIA_TEXTO_ABERTURA, 0.0f) + 4.0f;
    uvria_XGSFont_SetAlign(0);
    for (int32_t dica = UVRIA_PRIMEIRA_DICA; dica <= UVRIA_ULTIMA_DICA; ++dica) {
        uvria_XGSFont_PrintfUnicode(x, y, marcador);
        float largura = largura_do_texto() - recuo + -5.0f;
        uvria_XGSFont_PrintWrapfUnicode(x + recuo + 5.0f, y, 2, largura, 40.0f, uvria_FTSstring(dica));
        y = y + altura_do_texto(dica, recuo) + (dica == UVRIA_ULTIMA_DICA - 1 ? 4.0f : 2.0f);
    }
    uvria_XGSFont_SetAlign(2);
    escreve_no_centro(UVRIA_TEXTO_FECHO, r->x, r->largura, y);
    desenha_botao(&uvria_CFEVirtualPadControl_opcoes);
    desenha_botao(&uvria_CFEVirtualPadControl_continuar);
}
