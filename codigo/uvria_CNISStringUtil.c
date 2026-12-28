/* Ajudantes de texto dos roteiros de cena (NIS). */
#include "uvria_fts15_tipos.h"

UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino, const char *origem, uint32_t cabe);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

/* _ZN14CNISStringUtil15RemoveSubstringEPcii @002f1508
*/
bool uvria_CNISStringUtil_RemoveSubstring(char *texto, int32_t onde, int32_t quantas)
{
    int32_t total = strlen(texto);
    char *copia;
    if (!texto || onde + quantas > total || onde < 0 || onde > total || quantas < 0 || quantas > total) return false;
    copia = uvria_novo_vetor(total + 1, 0, 0);
    uvria_strlcpy(copia, texto, total + 1);
    uvria_strlcpy(texto + onde, copia + onde + quantas, total - quantas + 1);
    if (copia) uvria_apaga_vetor(copia);
    return true;
}

/* _ZN14CNISStringUtil16RemoveWhiteSpaceEPc @002f15ac : espaço seguido de espaço deixa um para trás, como na original */
bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto)
{
    if (!texto) return false;
    for (int i = 0; texto[i]; i++) {
        if (texto[i] != ' ') continue;
        for (int j = i;; j++) {
            texto[j] = texto[j + 1];
            if (!texto[j + 1]) break;
        }
    }
    return true;
}

/* _ZN14CNISStringUtil19RemoveOuterBracketsEPc @002f160c
*/
bool uvria_CNISStringUtil_RemoveOuterBrackets(char *texto)
{
    int32_t total = strlen(texto), abertos = 0;
    if (texto[0] != '(' || texto[total - 1] != ')') return false;
    for (int i = 0; i < total; i++) {
        if (texto[i] == ')') {
            if (--abertos == 0 && i != total - 1) return false;
        } else if (texto[i] == '(') {
            abertos++;
        }
    }
    return uvria_CNISStringUtil_RemoveSubstring(texto, 0, 1) && uvria_CNISStringUtil_RemoveSubstring(texto, total - 2, 1);
}

/* _ZN14CNISStringUtil7ISALNUMEc @002f16cc : na original letra devolve falso e só número devolve verdadeiro */
bool uvria_CNISStringUtil_ISALNUM(char c)
{
    return c >= '0' && c <= '9';
}

/* _ZN14CNISStringUtil15IsStringANumberEPKc @002f16fc */
bool uvria_CNISStringUtil_IsStringANumber(const char *texto)
{
    int total, pontos = 0;
    if (!texto) return false;
    total = strlen(texto);
    for (int i = 0; i < total; i++) {
        char c = texto[i];
        if (c >= '0' && c <= '9') continue;
        if (i == 0) {
            if (c != '+' && c != '-') return false;
        } else if (c != '.' || pontos++ > 0) {
            return false;
        }
    }
    return true;
}
