/* Desenho do controle nas opções, com uma linha vermelha ligando cada botão à sua legenda. */
#include "uvria_CFEControl.h"
#include "uvria_FTS2D.h"

UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z9FTSstringi) extern uvria_letra *uvria_FTSstring(int32_t texto);
static const uint32_t COR_DA_LINHA = 0xffe6293b;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z13FTS2D_DrawBoxffffjf) extern void uvria_FTS2D_DrawBox(float x, float y, float w, float h, uint32_t cor, float esp);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x, float y, int modo, float largura, float altura, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(void *este);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);

/* _ZN10CFEControl17RenderControlTextE6TImagefffiiiii @001deef4
 * escala, x, y = onde a imagem está; botao = ponto dentro dela; legenda = centro do texto. A imagem não é usada
*/
void uvria_CFEControl_RenderControlText(uvria_CFEControl *este, uvria_Imagem_2d imagem, float escala, float x, float y, int32_t botao_x, int32_t botao_y, int32_t legenda_x, int32_t legenda_y, int32_t texto)
{
    (void)este; (void)imagem;
    const float xl = (float)legenda_x, yl = (float)legenda_y;
    const float dx = (float)botao_x * escala + x - xl, dy = (float)botao_y * escala + y - yl;
    const float grossura_x = dx >= 0.0f ? 2.0f : -2.0f, grossura_y = dy >= 0.0f ? 2.0f : -2.0f;
    uvria_letra *legenda = uvria_FTSstring(texto);
    uint32_t cor = uvria_XGSColour_AddPercentileAlpha(COR_DA_LINHA, uvria_CFEComponent_s_fAlpha_General);
    uvria_FTS2D_DrawRectCol(xl - grossura_x * 0.5f, yl - grossura_y * 0.5f, dx + grossura_x * 0.5f, grossura_y, cor);
    cor = uvria_XGSColour_AddPercentileAlpha(COR_DA_LINHA, uvria_CFEComponent_s_fAlpha_General);
    uvria_FTS2D_DrawRectCol(xl + dx, yl - grossura_y * 0.5f, grossura_x, dy + grossura_y * 0.5f, cor);

    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_FESU_SetFontScale(0.8f, -1.0f);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_FESU_Capitalize(legenda, legenda, 256);
    const float h_texto = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, 110.0f, legenda).y, h = h_texto + 5.0f;
    const float x_caixa = xl - 55.0f, y_caixa = yl - h * 0.5f;
    uvria_FTS2D_DrawRectCol(x_caixa, y_caixa, 110.0f, h, uvria_XGSColour_AddPercentileAlpha(0xff3c3c3c, uvria_CFEComponent_s_fAlpha_General));
    uvria_FTS2D_DrawBox(x_caixa, y_caixa, 110.0f, h, uvria_XGSColour_AddPercentileAlpha(0xffc8c8c8, uvria_CFEComponent_s_fAlpha_General), 1.0f);
    uvria_XGSFont_PrintWrapfUnicode(x_caixa + 55.0f, y_caixa + (h - h_texto) * 0.5f, 2, 110.0f, uvria_CContext_s_fViewportHeight, u"%s", legenda);
}

/* altura de uma legenda dentro do painel */
static int32_t altura_no_painel(const uvria_CFEPanel *painel, float parte)
{
    const float y = uvria_CFEComponent_GetDrawY((void *)painel);
    return (int32_t)(y + uvria_CFEComponent_GetDrawH((void *)painel) * parte);
}

static int32_t coluna_no_painel(const uvria_CFEPanel *painel, float parte)
{
    const float x = uvria_CFEComponent_GetDrawX((void *)painel);
    return (int32_t)(x + uvria_CFEComponent_GetDrawW((void *)painel) * parte);
}

/* _ZN10CFEControl6RenderEv @001deb10 : a original passa a imagem sem preencher, porque a legenda não a usa
*/
void uvria_CFEControl_Render(uvria_CFEControl *este)
{
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    uvria_XGSColour_AddPercentileAlpha(COR_DA_LINHA, uvria_CFEComponent_s_fAlpha_General);
    const uint32_t branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
    uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem, "PKG:/Data/FE/android_controls.png", 0, -1, 0, 0);
    const float escala = 0.9f, w = (float)imagem.meia_largura * escala, h = (float)imagem.meia_altura * escala;
    const float x = uvria_CFEComponent_GetDrawX(&este->peca) - w * 0.5f, y = uvria_CFEComponent_GetDrawY(&este->peca) - h * 0.5f;
    const float x_imagem = uvria_CFEComponent_GetDrawX(&este->peca) - w * 0.5f;
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x_imagem, uvria_CFEComponent_GetDrawY(&este->peca) - h * 0.5f, w, h, branco);
    const uvria_CFEPanel *painel = este->peca.painel;
    if (!painel) return;
    const bool completo = este->modo != 0;

    int32_t coluna = coluna_no_painel(painel, 0.16f);
    uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 30, 11, coluna, altura_no_painel(painel, 0.1f), 0x14f);
    uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 47, 66, coluna, altura_no_painel(painel, 0.5f), 0x9d);
    uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 139, 82, coluna, altura_no_painel(painel, 0.84f), completo ? 0x154 : 0x54d);
    coluna = coluna_no_painel(painel, 0.84f);
    uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 163, 59, coluna, altura_no_painel(painel, 0.5f), completo ? 0x9e : 0x54f);
    const int32_t altura = altura_no_painel(painel, 0.1f);
    if (completo) uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 163, 59, coluna, altura, 0xa1);
    else uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 133, 27, coluna, altura, 0x1d5);
    uvria_CFEControl_RenderControlText(este, imagem, escala, x, y, 160, 80, coluna, altura_no_painel(painel, 0.84f), completo ? 0x155 : 0x54e);
}
