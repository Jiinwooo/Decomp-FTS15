/* Avaliação e separação de expressões nos roteiros de cenas. */
#include "uvria_CNISExpression.h"

UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo, const char *texto);
UVRIA_JOGO(_ZN12CXGSVector3213s_vZeroVectorE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vZeroVector;
UVRIA_JOGO(_ZN14CNISExpression13GetReturnTypeEv) extern int uvria_CNISExpression_GetReturnType(const uvria_CNISExpression *este);
UVRIA_JOGO(_ZN14CNISStringUtil19RemoveOuterBracketsEPc) extern bool uvria_CNISStringUtil_RemoveOuterBrackets(char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil7ISALNUMEc) extern bool uvria_CNISStringUtil_ISALNUM(char c);
UVRIA_JOGO(_ZN18CNISRelativeConsts8GetIndexEPKc) extern int uvria_CNISRelativeConsts_GetIndex(const char *nome);

/* _ZNK14CNISExpression8GetFloatEPK9CNISScene @002ec670
*/
float uvria_CNISExpression_GetFloat(const uvria_CNISExpression *este, const uvria_CNISScene *cena)
{
    if (este->total == 1)
        return este->partes[0]->vt->GetFloat(este->partes[0], cena);
    if (este->total == 2) {
        const uvria_CNISExpression *esquerda = este->partes[0], *direita = este->partes[1];
        float a = esquerda->vt->GetFloat(esquerda, cena);
        float b = direita->vt->GetFloat(direita, cena);
        switch (este->operador) {
        case 0: return a / b;
        case 1: return a * b;
        case 2: return a + b;
        case 3: return a - b;
        default: uvria_NISError_Print(2, "Operation not valid"); return 0.0f;
        }
    }
    uvria_NISError_Print(2, "Invalid Expression");
    return 0.0f;
}

enum { UVRIA_OPERADORES = 5 };

static int operador_da_letra(char letra)
{
    switch (letra) {
    case '/': return 0;
    case '*': return 1;
    case '+': return 2;
    case '-': return 3;
    default: return -1;
    }
}

/* _ZN14CNISExpression16GetExpressionEndEPKcRiS2_ @002eb57c
 * A posição reservada 4 da tabela nunca é preenchida: as duas letras sem operador (vírgula e ponto) são excluídas antes da consulta.
*/
const char *uvria_CNISExpression_GetExpressionEnd(const char *texto, int *comprimento, int *operador)
{
    int primeiro[UVRIA_OPERADORES] = {-1, -1, -1, -1, -1};
    int parenteses = 0, colchetes = 0;
    *comprimento = 0;
    for (; texto[*comprimento]; ++*comprimento) {
        char c = texto[*comprimento];
        if (c == '(') ++parenteses;
        else if (c == ')') --parenteses;
        else if (c == '[') ++colchetes;
        else if (c == ']') --colchetes;
        else if (!parenteses && !colchetes) {
            int op = operador_da_letra(c);
            if (op < 0) continue;
            if (c == '-' && *comprimento > 0 && operador_da_letra(texto[*comprimento - 1]) >= 0) continue;
            if (primeiro[op] == -1) primeiro[op] = *comprimento;
        }
    }
    if (parenteses || colchetes) {
        uvria_NISError_Print(2, "Bracket miss match");
        return NULL;
    }
    if (*operador != -1) {
        if (primeiro[*operador] != -1) *comprimento = primeiro[*operador];
    } else {
        for (int op = 4; op >= 0; --op) {
            if (primeiro[op] != -1) {
                *operador = op;
                *comprimento = primeiro[op];
                break;
            }
        }
    }
    return texto + *comprimento;
}

/* _ZNK14CNISExpression9GetVectorEPK9CNISScene @002ec3d4
*/
uvria_CXGSVector32 uvria_CNISExpression_GetVector(const uvria_CNISExpression *este, const uvria_CNISScene *cena)
{
    uvria_CXGSVector32 resultado = uvria_CXGSVector32_s_vZeroVector;
    if (este->total == 1) return este->partes[0]->vt->GetVector(este->partes[0], cena);
    if (este->total != 2) {
        uvria_NISError_Print(2, "Invalid Expression");
        return resultado;
    }
    int tipo_a = uvria_CNISExpression_GetReturnType(este->partes[0]);
    int tipo_b = uvria_CNISExpression_GetReturnType(este->partes[1]);
    if (tipo_a == tipo_b) {
        uvria_CXGSVector32 a = este->partes[0]->vt->GetVector(este->partes[0], cena);
        uvria_CXGSVector32 b = este->partes[1]->vt->GetVector(este->partes[1], cena);
        switch (este->operador) {
        case 1: return (uvria_CXGSVector32){a.x * b.x, a.y * b.y, a.z * b.z};
        case 2: return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z};
        case 3: return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z};
        default: break;
        }
    } else {
        const uvria_CNISExpression *escalar = este->partes[tipo_a != 0];
        const uvria_CNISExpression *vetor = este->partes[tipo_a == 0];
        float f = escalar->vt->GetFloat(escalar, cena);
        uvria_CXGSVector32 v = vetor->vt->GetVector(vetor, cena);
        if (este->operador == 0) return (uvria_CXGSVector32){v.x / f, v.y / f, v.z / f};
        if (este->operador == 1) return (uvria_CXGSVector32){f * v.x, f * v.y, f * v.z};
    }
    uvria_NISError_Print(2, "Operation not valid");
    return uvria_CXGSVector32_s_vZeroVector;
}

/* _ZN14CNISExpression7GetInfoEPKcRiS2_RNS_9EOperatorE @002eb76c
 * A saída de __stack_chk_fail só pode ocorrer se o texto exceder a pilha da original; não é uma expressão válida.
 * versão segura: a original copia com strcpy um texto sobre ele mesmo, o que só dá certo quando a cópia vai byte a byte.
 * A terminação extra da original é redundante: GetExpressionEnd devolve um sufixo do texto copiado, e RemoveOuterBrackets não aumenta seu tamanho. O strcpy já termina esse sufixo antes de tamanho-consumido ou nesse índice.
*/
int uvria_CNISExpression_GetInfo(const char *texto, int *expressoes, int *operadores, int *operador)
{
    (void)strlen(texto);
    int consumido = 0, op = -1;
    char parte[512];
    *expressoes = *operadores = 0;
    while (*texto) {
        if (operador_da_letra(*texto) >= 0) {
            if (*expressoes == 0) {
                if (*texto != '+' && *texto != '-') {
                    uvria_NISError_Print(2, "Operator before expression");
                    return 0;
                }
            } else if (*expressoes > 0) ++*operadores;
            ++texto;
            ++consumido;
        }
        memmove(parte, texto, strlen(texto) + 1);       /* da segunda volta em diante, o texto já é um pedaço de "parte" */
        uvria_CNISStringUtil_RemoveOuterBrackets(parte);
        texto = uvria_CNISExpression_GetExpressionEnd(parte, &consumido, &op);
        if (!texto) return 0;                           /* guarda: parênteses que não fecham; a original lê do endereço nulo */
        ++*expressoes;
    }
    if (*expressoes == *operadores + 1) {
        *operador = op;
        return 1;
    }
    uvria_NISError_Print(2, "Expression/Operator miss match");
    return 0;
}

/* _ZN14CNISExpression15GetRelativeTypeEPKcRa @002ebeb8
 * __stack_chk_fail não ocorre em nomes válidos, limitados ao buffer de 512 bytes.
*/
int uvria_CNISExpression_GetRelativeType(const char *texto, int8_t *numero)
{
    *numero = 0;
    if (strstr(texto, "NISPLAYER")) {
        if (uvria_CNISStringUtil_ISALNUM(texto[9])) {
            *numero = (int8_t)atoi(texto + 9);
            if (*numero > 32) {
                uvria_NISError_Print(2, "Invalid Index for relative type");
                return 2;
            }
        }
        return 0;
    }
    if (strchr(texto, '.') && strlen(texto) > 2) {
        char nome[512];
        strcpy(nome, texto);
        nome[strlen(texto) - 2] = '\0';
        int16_t indice = (int16_t)uvria_CNISRelativeConsts_GetIndex(nome);
        if (indice != -1) {
            *numero = (int8_t)indice;
            return 1;
        }
    }
    return 3;
}
