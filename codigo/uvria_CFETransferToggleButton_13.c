/* Botão de marcar da busca de jogadores: a cor diz se está marcado, apertado ou solto, e o texto encolhe até caber. */
#include "uvria_CFEEmailReader_13.h"

enum { TEXTO = 256 };

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo,float largura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);

/* _ZN23CFETransferToggleButton6RenderEv @00225120
 * Se o texto nunca couber, a original encolhe a letra para sempre; a nossa para quando a escala chega a zero.
*/
void uvria_CFETransferToggleButton_Render(uvria_CFEButton_13 *este)
{
    uvria_CFEComponent *peca = &este->peca;
    float x = uvria_CFEComponent_GetDrawX(peca);
    float y = uvria_CFEComponent_GetDrawY(peca);
    float largura = uvria_CFEComponent_GetDrawW(peca);
    float altura = uvria_CFEComponent_GetDrawH(peca);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uint32_t fundo = 0xff1e1e1eu;
    if (este->selecionado) {
        uvria_XGSFont_SetColour(0xff242424u, 0);
        fundo = 0xfff0f0f0u;
    }
    if (este->pressionado) {
        uvria_XGSFont_SetColour(0xff383838u, 0);
        fundo = 0xffc8c8c8u;
    }
    if (!este->selecionado && !este->pressionado) uvria_XGSFont_SetColour(0xff8c8c8cu, 0);
    float fx = uvria_CFEComponent_GetDrawX(peca);
    float fy = uvria_CFEComponent_GetDrawY(peca);
    float fl = uvria_CFEComponent_GetDrawW(peca);
    uvria_FTS2D_DrawRectCol(fx, fy, fl, uvria_CFEComponent_GetDrawH(peca), fundo);
    uvria_FESU_Capitalize(este->texto, este->texto, TEXTO);             /* em cima do próprio texto, como na original */
    float linha = largura - 2.0f, escala = 1.0f;
    float ocupa = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, linha, este->texto).y;
    while ((!(ocupa <= altura) || ocupa == 0.0f) && escala > 0.0f) {
        escala -= 0.01f;
        uvria_FESU_SetFontScale(escala, -1.0f);
        ocupa = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, linha, este->texto).y;
    }
    uvria_XGSFont_PrintWrapfUnicode(x + largura * 0.5f, y + (altura - ocupa) * 0.5f, 2, linha, altura + altura, u"%s", este->texto);
}
