/* Botões simples: caixa com sombra, texto que encolhe até caber e, em um deles, um ícone. */
#include "uvria_CFEComponent.h"
#include "uvria_FTS2D.h"

static const uint32_t CINZA_ESCURO = 0xff303030, CINZA_CLARO = 0xffa0a0a0;
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z13XColCopyAlphajj) extern uint32_t uvria_XColCopyAlpha(uint32_t cor, uint32_t alfa);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float t);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x, float y, int modo, float largura, float altura, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);

/* diminui a letra até o texto caber na altura; devolve o tamanho final. Altura zero também tenta de novo, como na original */
static uvria_CXGSVector32x2 encolhe_ate_caber(uvria_letra *texto, float w, float h)
{
    float escala = 1.0f;
    uvria_CXGSVector32x2 area = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w - 2.0f, texto);
    while (!(area.y <= h) || area.y == 0.0f) {
        escala -= 0.01f;
        uvria_FESU_SetFontScale(escala, -1.0f);
        area = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w - 2.0f, texto);
    }
    return area;
}

static void prepara_texto(uvria_letra *texto, uint32_t cor)
{
    uvria_FESU_Capitalize(texto, texto, uvria_xstrlen(texto));
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(cor, 0);
}

/* _Z11FEBU_ButtonffffPwjbb @001ce3cc
*/
void uvria_FEBU_Button(float x, float y, float w, float h, uvria_letra *texto, uint32_t cor, bool apertado, bool desligado)
{
    if (desligado) cor = CINZA_ESCURO;
    float desce = desligado ? 1.0f : 0.0f;
    if (apertado && !desligado) {               /* afunda dois pontos e perde a borda */
        uvria_FTS2D_DrawRectCol(x, y + 2.0f, w, h, uvria_XColCopyAlpha(uvria_XMixCol(CINZA_ESCURO, cor, 0.8f), cor));
        desce = 2.0f;
    } else {
        uvria_FTS2D_DrawRectCol(x, y, w, h, cor);
        uvria_FTS2D_DrawRectCol(x, y + h, w, 2.0f, uvria_XColCopyAlpha(uvria_XMixCol(CINZA_ESCURO, cor, 0.5f), cor));
    }
    if (!texto || !uvria_xstrlen(texto)) return;
    prepara_texto(texto, desligado ? CINZA_CLARO : 0xffffffff);
    const uvria_CXGSVector32x2 area = encolhe_ate_caber(texto, w, h);
    uvria_XGSFont_PrintWrapfUnicode(w * 0.5f + x, desce + ((h - area.y) * 0.5f + y), 2, w - 2.0f, h + h, u"%s", texto);
}

/* _Z11FEBU_ButtonffffPwPcjbb @001ce5e0
*/
void uvria_FEBU_Button_imagem(float x, float y, float w, float h, uvria_letra *texto, char *icone, uint32_t cor, bool apertado, bool desligado)
{
    uvria_FEBU_Button(x, y, w, h, NULL, cor, apertado, desligado);
    uvria_Imagem_2d imagem;
    float w_icone = 0.0f, h_icone = 0.0f, desce = 0.0f, recuo = 0.0f;
    if (icone[0]) {
        uvria_FETU_GetImage(&imagem, icone, 0, -1, 0, 0);
        const float altura = (float)imagem.meia_altura, cabe = h - 2.0f > 20.0f ? 20.0f : h - 2.0f;
        h_icone = cabe < altura ? cabe : altura;
        w_icone = h_icone / altura * (float)imagem.meia_largura;
        desce = apertado ? 2.0f : 0.0f;
    }
    if (texto && uvria_xstrlen(texto)) {
        prepara_texto(texto, desligado ? CINZA_CLARO : 0xffffffff);
        const uvria_CXGSVector32x2 area = encolhe_ate_caber(texto, w, h);
        uvria_XGSFont_PrintWrapfUnicode(w * 0.5f + x + (w_icone * 0.5f + 2.0f), (float)desligado + ((h - area.y) * 0.5f + y), 2, w - 2.0f, h + h, u"%s", texto);
        recuo = area.x * 0.5f;
    }
    if (icone[0]) uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, (w - w_icone) * 0.5f + x - recuo, desce + ((h - h_icone) * 0.5f + y), w_icone, h_icone, desligado ? CINZA_CLARO : 0xffffffff);
}

/* _Z17FEBU_ToggleButtonffffPwjbbb @001ce21c : ligado parece botão; desligado fica só o texto num fundo escuro
*/
void uvria_FEBU_ToggleButton(float x, float y, float w, float h, uvria_letra *texto, uint32_t cor, bool apertado, bool desligado, bool ligado)
{
    if (desligado) cor = CINZA_ESCURO;
    const bool afunda = apertado && !desligado;
    if (afunda || ligado) {
        uvria_FEBU_Button(x, y, w, h, texto, cor, afunda, desligado);
        return;
    }
    uvria_FTS2D_DrawRectCol(x, y + 1.0f, w, h + 1.0f, uvria_XMixCol(CINZA_ESCURO, 0xff000000, 0.2f));
    if (!texto) return;
    prepara_texto(texto, cor);
    float escala = 1.01f;
    uvria_CXGSVector32x2 area;
    do {
        escala -= 0.01f;
        uvria_FESU_SetFontScale(escala, -1.0f);
        area = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(2, w - 2.0f, texto);
    } while (!(area.y <= h) || area.y == 0.0f);
    uvria_XGSFont_PrintWrapfUnicode(w * 0.5f + x, (h - area.y) * 0.5f + y + 2.0f, 2, w - 2.0f, h + h, u"%s", texto);
}
