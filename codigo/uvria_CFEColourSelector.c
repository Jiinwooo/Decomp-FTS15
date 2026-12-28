/* Modo Editar: a paleta em que se arrasta o dedo para escolher uma cor. */
#include "uvria_CFEComponent.h"
#include "uvria_CXGSTexture.h"

typedef struct {
    uvria_CFEComponent peca;
    uint32_t cor;                       /* 0xa4: a cor debaixo do cursor */
    bool arrastando, tocado;            /* 0xa8 */
    float x, y;                         /* 0xac: onde está o cursor */
    uvria_CXGSTexture *paleta, *cursor; /* 0xb4 */
    int32_t lado;                       /* 0xbc: ESwatchAlignment; 0 mostra a amostra acima e à esquerda do dedo */
} uvria_CFEColourSelector;
UVRIA_LAYOUT32(uvria_CFEColourSelector, cor, 0xa4);
UVRIA_LAYOUT32(uvria_CFEColourSelector, paleta, 0xb4);
UVRIA_LAYOUT32(uvria_CFEColourSelector, lado, 0xbc);
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTextura padrao; } uvria_OpcoesGlobais_cor;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb, float fator);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t v, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float v, float minimo, float maximo);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTexturet) extern void uvria_XGS2D_SetTexture(uvria_CXGSTexture *textura, uint16_t opcoes);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x, float y, float largura, float altura, uint32_t cor, float angulo, float cx, float cy);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern void *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *este, int coluna, int linha);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *arquivo, const uvria_OpcoesTextura *opcoes, bool a, bool b);
UVRIA_JOGO(_ZN11CXGSTexture9LoadPixelEPhib) extern uint32_t uvria_CXGSTexture_LoadPixel(uvria_CXGSTexture *este, void *ponto, int32_t a, bool b);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *este);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawWEf) extern void uvria_CFEComponent_SetDrawW(uvria_CFEComponent *este, float largura);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchWEf) extern void uvria_CFEComponent_SetTouchW(uvria_CFEComponent *este, float largura);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *pos);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpcoesGlobais_cor uvria_g_tGlobalTexLoadOptions;
typedef struct { void *base, *tipo; uvria_CFEComponent_vt vt; } uvria_Tabela_CFEColourSelector;
UVRIA_JOGO(_ZTV17CFEColourSelector) extern const uvria_Tabela_CFEColourSelector uvria_vt_CFEColourSelector;

/* _ZN17CFEColourSelectorC2Eff16ESwatchAlignment @001dd200 */
uvria_CFEColourSelector *uvria_CFEColourSelector_cria(uvria_CFEColourSelector *este, float largura, float altura, int32_t lado)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = &uvria_vt_CFEColourSelector.vt;
    uvria_CFEComponent_SetDrawW(&este->peca, largura);
    uvria_CFEComponent_SetTouchW(&este->peca, largura);
    este->peca.vt->SetH(&este->peca, altura);
    este->lado = lado;
    este->arrastando = false;
    este->x = este->y = 0.0f;
    uvria_OpcoesTextura opcoes = uvria_g_tGlobalTexLoadOptions.padrao;
    opcoes.desconhecido_00 = opcoes.desconhecido_04 = 3;
    opcoes.opcao8 = 1;
    este->paleta = uvria_CXGSTexture_LoadName("PKG:Data/FE/ColourSelector/ColourSelector.png", &opcoes, true, false);
    este->cursor = uvria_CXGSTexture_LoadName("PKG:Data/FE/ColourSelector/ColourSelector_Cursor.tga", &opcoes, true, false);
    este->tocado = false;
    return este;
}

static void apaga_textura(uvria_CXGSTexture *textura)
{
    if (textura) {
        uvria_CXGSTexture_destroi(textura);
        uvria_apaga(textura);
    }
}

static void desmonta(uvria_CFEColourSelector *este)
{
    este->peca.vt = &uvria_vt_CFEColourSelector.vt;
    apaga_textura(este->paleta);
    apaga_textura(este->cursor);
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN17CFEColourSelectorD2Ev @001dd30c */
uvria_CFEColourSelector *uvria_CFEColourSelector_destroi(uvria_CFEColourSelector *este)
{
    desmonta(este);
    return este;
}

/* _ZN17CFEColourSelectorD0Ev @001dd368 */
void uvria_CFEColourSelector_destroi_e_apaga(uvria_CFEColourSelector *este)
{
    desmonta(este);
    uvria_apaga(este);
}

/* _ZN17CFEColourSelector6RenderEv @001dd3cc : a original calcula uma segunda cor, meio transparente, e não usa
*/
void uvria_CFEColourSelector_Render(uvria_CFEColourSelector *este)
{
    if (!uvria_CFEComponent_IsOnScreen(&este->peca)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    uint32_t branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General * 0.5f);
    uvria_XGS2D_SetTexture(este->paleta, 0);
    float x = uvria_CFEComponent_GetDrawX(&este->peca);
    float y = uvria_CFEComponent_GetDrawY(&este->peca);
    float largura = uvria_CFEComponent_GetDrawW(&este->peca);
    float altura = uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_XGS2D_DrawTexturedRect(x, y, largura, altura, branco, 0.0f, -999999.0f, -999999.0f);
    if (!este->arrastando && este->tocado) uvria_FTS2D_DrawRectCol(este->x + -6.0f, este->y + -6.0f, 13.0f, 13.0f, este->cor);
    uvria_XGS2D_SetTexture(este->cursor, 0);
    if (este->lado == 0) {
        x = este->x + -13.0f + -48.0f + 4.0f;
        y = este->y + -26.0f + -26.0f;
    } else {
        x = este->x + -24.0f;
        y = este->y + -48.0f;
    }
    if (este->arrastando) {
        uvria_FTS2D_DrawRectCol(x + 11.0f, y + 11.0f, 26.0f, 26.0f, este->cor);
        uvria_XGS2D_DrawTexturedRect(x, y, 48.0f, 48.0f, branco, 0.0f, -999999.0f, -999999.0f);
    }
}

void uvria_CFEColourSelector_UpdateCurrentColour(uvria_CFEColourSelector *este);

static bool dentro_da_paleta(uvria_CFEColourSelector *este, uvria_TPoint dedo)
{
    if (!((float)dedo.x >= uvria_CFEComponent_GetDrawX(&este->peca))) return false;
    float inicio = uvria_CFEComponent_GetDrawX(&este->peca);
    if (!((float)dedo.x <= inicio + uvria_CFEComponent_GetDrawW(&este->peca))) return false;
    if (!((float)dedo.y >= uvria_CFEComponent_GetDrawY(&este->peca))) return false;
    inicio = uvria_CFEComponent_GetDrawY(&este->peca);
    return (float)dedo.y <= inicio + uvria_CFEComponent_GetDrawH(&este->peca);
}

/* o dedo saiu da paleta: o cursor fica na beira */
static void prende_na_beira(uvria_CFEColourSelector *este)
{
    float inicio = uvria_CFEComponent_GetDrawX(&este->peca);
    float fim = uvria_CFEComponent_GetDrawX(&este->peca);
    fim += uvria_CFEComponent_GetDrawW(&este->peca);
    este->x = uvria_XMATH_ClampFloat(este->x, inicio, fim);
    inicio = uvria_CFEComponent_GetDrawY(&este->peca);
    fim = uvria_CFEComponent_GetDrawY(&este->peca);
    fim += uvria_CFEComponent_GetDrawH(&este->peca);
    este->y = uvria_XMATH_ClampFloat(este->y, inicio, fim);
}

/* _ZN17CFEColourSelector7ProcessEv @001dd5a8 : devolve true quando o dedo solta a cor escolhida
*/
bool uvria_CFEColourSelector_Process(uvria_CFEColourSelector *este)
{
    if (!uvria_CFETouchPointer_HeldDown()) {
        bool soltou = este->arrastando;
        este->tocado = este->arrastando = false;
        return soltou;
    }
    uvria_TPoint dedo;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&dedo);
    bool dentro = dentro_da_paleta(este, dedo);
    if (!dentro && !este->arrastando) return false;
    este->x = (float)dedo.x;
    este->y = (float)dedo.y;
    if (dentro) este->arrastando = este->tocado = true;
    else prende_na_beira(este);
    uvria_CFEColourSelector_UpdateCurrentColour(este);
    return false;
}

/* _ZN17CFEColourSelector19UpdateCurrentColourEv @001dd780
*/
void uvria_CFEColourSelector_UpdateCurrentColour(uvria_CFEColourSelector *este)
{
    float dx = (este->x - uvria_CFEComponent_GetDrawX(&este->peca)) * (float)este->paleta->largura;
    float largura = uvria_CFEComponent_GetDrawW(&este->peca);
    float dy = (este->y - uvria_CFEComponent_GetDrawY(&este->peca)) * (float)este->paleta->altura;
    float altura = uvria_CFEComponent_GetDrawH(&este->peca);
    int32_t coluna = uvria_XMATH_Clamp((int32_t)(dx / largura), 2, este->paleta->largura - 4);
    int32_t linha = uvria_XMATH_Clamp((int32_t)(dy / altura), 2, este->paleta->altura - 4);
    uint32_t cor = uvria_CXGSTexture_LoadPixel(este->paleta, uvria_CXGSTexture_GetPixel(este->paleta, coluna, linha), 0, false);
    este->cor = 0xff000000 | (cor & 0xff) << 16 | (cor & 0xff00) | (cor >> 16 & 0xff);    /* troca o vermelho e o azul de lugar */
}
