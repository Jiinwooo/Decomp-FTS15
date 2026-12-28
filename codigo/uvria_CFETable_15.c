/* Tabela das telas: texto formatado numa célula e ordenação das linhas. */
#include <stdarg.h>
#include "uvria_CFETable_15.h"

UVRIA_JOGO(_Z9xvsprintfPwPKcSt9__va_list) extern int32_t uvria_xvsprintf_c(uvria_letra *destino, const char *formato, va_list valores);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(void *tab, int32_t coluna, int32_t linha, const uvria_letra *texto, bool copia, int32_t limite);
UVRIA_JOGO(_Z12FESU_IsAlNumc) extern bool uvria_FESU_IsAlNum(uint8_t c);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern bool uvria_UnicodeToUTF8(char *destino, const uvria_letra *origem, uint32_t capacidade);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);

/* _ZN8CFETable12SetCellLabelEiiPKcz @0021aec8 */
void uvria_CFETable_SetCellLabel_formato(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, const char *formato, ...)
{
    uvria_letra texto[2048];
    va_list valores;
    va_start(valores, formato);
    uvria_xvsprintf_c(texto, formato, valores);
    va_end(valores);
    uvria_CFETable_SetCellLabel(este, coluna, linha, texto, 0, 0);
}

/* coluna -1 é a dos títulos das linhas e linha -1 a dos títulos das colunas; fora da tabela vale a primeira célula */
static const uvria_letra *rotulo_da_celula(const uvria_CFETable_15 *este, int32_t coluna, int32_t linha)
{
    if (coluna == -1) coluna = este->colunas;
    if (linha == -1) linha = este->linhas;
    const int32_t i = (este->colunas + 1) * linha + coluna;
    return este->celulas[i < 0 || i >= este->total ? 0 : i]->rotulo;
}

/* o número entre parênteses. A original emenda o resto do texto a cada letra ou número, e só o primeiro conta quando o parêntese fecha */
static void guarda_parenteses(char *resto, const char *aberto)
{
    if (!aberto) return;
    resto[0] = 0;
    for (; *aberto; ++aberto)
        if (uvria_FESU_IsAlNum((uint8_t)*aberto)) strlcat(resto, aberto, 256);
}

/* números: a parte de fora decide; no empate, a de dentro dos parênteses, e quem não tem parênteses vem antes */
static bool numero_fora_de_ordem(const uvria_letra *a, const uvria_letra *b, bool crescente, char restos[2][256])
{
    uvria_letra texto[256];
    char lidos[2][128];
    uvria_xsnprintf(texto, 256, u"%s", a);
    uvria_UnicodeToUTF8(lidos[0], texto, 128);
    uvria_xsnprintf(texto, 256, u"%s", b);
    uvria_UnicodeToUTF8(lidos[1], texto, 128);
    const int32_t x = atoi(lidos[0]), y = atoi(lidos[1]);
    if (x != y) return crescente ? x > y : y > x;
    const char *aberto_a = strchr(lidos[0], '('), *aberto_b = strchr(lidos[1], '(');
    guarda_parenteses(restos[0], aberto_a);
    guarda_parenteses(restos[1], aberto_b);
    if (!aberto_a != !aberto_b) return crescente ? aberto_a != NULL : aberto_b != NULL;
    const int32_t p = atoi(restos[0]), q = atoi(restos[1]);     /* sem parênteses nos dois, valem os da comparação anterior, como na original */
    return crescente ? p > q : q > p;
}

static bool texto_fora_de_ordem(const uvria_letra *a, const uvria_letra *b, bool crescente)
{
    uvria_letra maiuscula_a[2048], maiuscula_b[2048];
    uvria_FESU_Capitalize(maiuscula_a, a ? a : u" ", 2048);
    uvria_FESU_Capitalize(maiuscula_b, b ? b : u" ", 2048);
    const int32_t c = uvria_xstrcmp(maiuscula_a, maiuscula_b);
    return crescente ? c > 0 : c < 0;
}

/* _ZN8CFETable4SortE10EGroupTypeibPi @0021bc78 : ordena as linhas por uma coluna (tipo 2) ou as colunas por uma linha (tipo 3)
*/
void uvria_CFETable_Sort(uvria_CFETable_15 *este, int32_t tipo, int32_t indice, bool crescente, int32_t *ordem)
{
    este->coluna_ordenada = indice;
    este->crescente = crescente;
    if (tipo == 2) {
        memset(este->setas, 0, (size_t)este->colunas * sizeof *este->setas);
        este->setas[indice] = crescente ? 1 : 2;
    } else if (tipo != 3) return;
    const bool por_linha = tipo == 3;
    const int32_t total = por_linha ? este->colunas : este->linhas;

    uvria_letra amostra[128];
    char inicio[128], restos[2][256] = { { 0 } };
    uvria_xsnprintf(amostra, 128, u"%s", rotulo_da_celula(este, por_linha ? 0 : indice, por_linha ? indice : 0));
    uvria_UnicodeToUTF8(inicio, amostra, 128);
    const bool numerica = uvria_FESU_IsAlNum((uint8_t)inicio[0]);       /* a primeira célula decide como comparar todas */
    for (bool trocou = true; trocou;) {
        trocou = false;
        for (int32_t i = 0; i < total - 1; ++i) {
            const int32_t coluna_a = por_linha ? i : indice, linha_a = por_linha ? indice : i;
            const int32_t coluna_b = por_linha ? i + 1 : indice, linha_b = por_linha ? indice : i + 1;
            const uvria_letra *a = rotulo_da_celula(este, coluna_a, linha_a), *b = rotulo_da_celula(este, coluna_b, linha_b);
            if (!(numerica ? numero_fora_de_ordem(a, b, crescente, restos) : texto_fora_de_ordem(a, b, crescente))) continue;
            este->vt->Swap(este, coluna_a, linha_a, coluna_b, linha_b, tipo);
            trocou = true;
            if (!ordem) continue;
            const int32_t guardado = ordem[i];
            ordem[i] = ordem[i + 1];
            ordem[i + 1] = guardado;
        }
    }
    if (numerica) return;
    este->coluna_ordenada = indice;
    este->crescente = !crescente;
}
