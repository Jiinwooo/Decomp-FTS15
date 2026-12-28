/* De que tipo é a expressão vetorial escrita no roteiro da cena. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_ZN16CNISConstVectors7IsConstEPKc) extern bool uvria_CNISConstVectors_IsConst(const char *texto);
UVRIA_JOGO(_ZN18CNISRelativeConsts7IsConstEPKc) extern bool uvria_CNISRelativeConsts_IsConst(const char *texto);
enum { UVRIA_VETOR_FRENTE, UVRIA_VETOR_CIMA, UVRIA_VETOR_DIREITA, UVRIA_VETOR_POSICAO, UVRIA_VETOR_COMPONENTES, UVRIA_VETOR_CONSTANTE, UVRIA_VETOR_RELATIVO, UVRIA_VETOR_NENHUM };
enum { UVRIA_TEXTO_EXPRESSAO = 1024 };

/* _ZN13CNISExpVector13GetVectorTypeEPKc @002ecbe4 : o texto sem espaços não vale para o ponto, que é procurado no original
*/
int32_t uvria_CNISExpVector_GetVectorType(const char *texto)
{
    char limpo[UVRIA_TEXTO_EXPRESSAO];
    const char *ponto = strchr(texto, '.');
    memset(limpo, 0, sizeof limpo);
    strcpy(limpo, texto);
    uvria_CNISStringUtil_RemoveWhiteSpace(limpo);
    if (!strncmp("VEC[", limpo, 4) && limpo[strlen(limpo) - 1] == ']') return UVRIA_VETOR_COMPONENTES;
    if (ponto) {
        ponto++;
        if (!strncmp(ponto, "FORWARD", 7)) return UVRIA_VETOR_FRENTE;
        if (!strncmp(ponto, "UP", 2)) return UVRIA_VETOR_CIMA;
        return strncmp(ponto, "RIGHT", 5) ? UVRIA_VETOR_NENHUM : UVRIA_VETOR_DIREITA;
    }
    if (uvria_CNISConstVectors_IsConst(texto)) return UVRIA_VETOR_CONSTANTE;
    return uvria_CNISRelativeConsts_IsConst(texto) ? UVRIA_VETOR_RELATIVO : UVRIA_VETOR_POSICAO;
}

/* _ZN13CNISExpVector30HasComponentVectorInExpressionEPKc @002ed120
*/
bool uvria_CNISExpVector_HasComponentVectorInExpression(const char *texto)
{
    char limpo[UVRIA_TEXTO_EXPRESSAO];
    memset(limpo, 0, sizeof limpo);
    strcpy(limpo, texto);
    uvria_CNISStringUtil_RemoveWhiteSpace(limpo);
    return strstr(limpo, "VEC[") && strchr(limpo, ']');
}
