/* Rótulo de cada uma das três barras de desempenho do time. */
#include "uvria_CFEStatsBars.h"
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);

/* _ZN12CFEStatsBars12DrawStatTextEffffi @0020deac : devolve a altura ocupada. Com outra barra a original mostraria um texto que ninguém preencheu; aqui fica vazio
*/
float uvria_CFEStatsBars_DrawStatText(uvria_CFEStatsBars *este, float x, float y, float largura, float altura, int32_t barra)
{
    static const int32_t rotulos[3] = { 0x163, 0x162, 0x161 };
    uvria_letra texto[32] = { 0 };
    (void)largura;
    (void)altura;
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_SetAlign(este->esquerda ? 0 : 1);
    if (barra >= 0 && barra < 3) uvria_FESU_Capitalize(texto, uvria_FTSstring(rotulos[barra]), 32);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    return uvria_XGSFont_GetUnicodeTextDimensions(texto).y + 2.0f;
}
