/* Desenho do texto que aparece letra por letra. */
#include "uvria_CFETypeWriter.h"

UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto, ...);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);

/* _ZN13CFETypeWriter6RenderEv @00225450
*/
void uvria_CFETypeWriter_Render(uvria_CFETypeWriter *este)
{
    if (!este->ativo || !este->letras) return;
    const uint32_t bytes = ((uint32_t)uvria_xstrlen(este->texto) + 1) * (uint32_t)sizeof(uvria_letra);
    uvria_letra *visivel = uvria_novo_vetor(bytes, 0, 0);
    if (!visivel) return;
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xff000000, uvria_CFEComponent_s_fAlpha_General), 0);
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(este->escala, -1.0f);
    memset(visivel, 0, bytes);
    uvria_xstrlcpy(visivel, este->texto, este->letras);
    /* mede o texto inteiro, para a letra não mudar de tamanho no meio */
    const float w = uvria_XGSFont_GetUnicodeTextDimensionsf(este->texto).x;
    if (w > (float)este->largura) uvria_FESU_SetFontScale((float)este->largura * este->escala / w, -1.0f);
    uvria_XGSFont_PrintfUnicode((float)este->x, (float)este->y, u"%s", visivel);
    uvria_apaga_vetor(visivel);
}
