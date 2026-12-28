/* Contas escritas nos roteiros de cena. */
#include "uvria_CNISExpression.h"

UVRIA_JOGO(_ZTV14CNISExpression) extern const void *const uvria_vt_CNISExpression[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CNISExpression15GetRelativeTypeEPKcRa) extern int32_t uvria_CNISExpression_GetRelativeType(const char *texto, int8_t *numero);
UVRIA_JOGO(_ZN13CNISExpVector30HasComponentVectorInExpressionEPKc) extern bool uvria_CNISExpVector_HasComponentVectorInExpression(const char *texto);
UVRIA_JOGO(_ZN13CNISExpVector13GetVectorTypeEPKc) extern int32_t uvria_CNISExpVector_GetVectorType(const char *texto);
UVRIA_JOGO(_ZN16CNISConstVectors15IsConstInStringEPKc) extern bool uvria_CNISConstVectors_IsConstInString(const char *texto);
UVRIA_JOGO(_ZN18CNISRelativeConsts15IsConstInStringEPKc) extern bool uvria_CNISRelativeConsts_IsConstInString(const char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil7ISALNUMEc) extern bool uvria_CNISStringUtil_ISALNUM(char c);

/* _ZN14CNISExpressionC1ENS_15EExpressionTypeE @002eb400 */
uvria_CNISExpression *uvria_CNISExpression_cria(uvria_CNISExpression *este, int32_t tipo)
{
    este->vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpression + 2);
    este->tipo = tipo;
    este->desconhecido_8 = 3;
    este->operador = 4;
    este->desconhecido_10 = -1;
    este->total = 0;
    este->partes[0] = este->partes[1] = NULL;
    return este;
}

/* _ZN14CNISExpression7CleanUpEv @002eb4e8 : só esquece as partes, não apaga */
void uvria_CNISExpression_CleanUp(uvria_CNISExpression *este)
{
    este->partes[0] = este->partes[1] = NULL;
}

/* _ZN14CNISExpression15GetOperatorTypeEPKc @002eb540
*/
int uvria_CNISExpression_GetOperatorType(const char *texto)
{
    switch (*texto) {
    case '/': return 0;
    case '*': return 1;
    case '+': return 2;
    case '-': return 3;
    default: return 4;
    }
}

/* _ZN14CNISExpression16IsVectorInStringEPKc @002ebe08
*/
bool uvria_CNISExpression_IsVectorInString(const char *texto)
{
    int8_t numero;
    if (!uvria_CNISExpression_GetRelativeType(texto, &numero)) {
        texto += 9;
        while (uvria_CNISStringUtil_ISALNUM(*texto)) texto++;
        return *texto != '.' || uvria_CNISExpVector_GetVectorType(texto) != 7;
    }
    if (uvria_CNISExpVector_HasComponentVectorInExpression(texto) || uvria_CNISConstVectors_IsConstInString(texto)) return true;
    return uvria_CNISRelativeConsts_IsConstInString(texto) && !strchr(texto, '.');
}

/* _ZN14CNISExpression13GetReturnTypeEv @002ec00c : 1 = vetor
*/
int uvria_CNISExpression_GetReturnType(const uvria_CNISExpression *este)
{
    if (!este->tipo) return 1;
    for (int i = 0; i < este->total; i++)
        if (este->partes[i] && uvria_CNISExpression_GetReturnType(este->partes[i]) == 1) return 1;
    return 0;
}

/* _ZNK14CNISExpression10GetPoint3DEPK9CNISScene @002ec34c : o ponto do jogo é inteiro, com 15 bits depois da vírgula */
uvria_TPoint3D uvria_CNISExpression_GetPoint3D(const uvria_CNISExpression *este, const uvria_CNISScene *cena)
{
    uvria_CXGSVector32 v = este->vt->GetVector(este, cena);
    return (uvria_TPoint3D){(int32_t)(v.x * 32768.0f), (int32_t)(v.y * 32768.0f), (int32_t)(v.z * 32768.0f)};
}

/* _ZNK14CNISExpression6GetIntEPK9CNISScene @002ec3a8 */
int uvria_CNISExpression_GetInt(const uvria_CNISExpression *este, const uvria_CNISScene *cena)
{
    return (int32_t)(este->vt->GetFloat(este, cena) * 32768.0f);
}

/* _ZN14CNISExpressionD1Ev @002eb4a4 */
uvria_CNISExpression *uvria_CNISExpression_destroi(uvria_CNISExpression *este)
{
    este->vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpression + 2);
    if (este->partes[0]) este->partes[0] = NULL;
    if (este->partes[1]) este->partes[1] = NULL;
    return este;
}
/* _ZN14CNISExpressionD0Ev @002eb50c : antes de liberar, a original só limpa o primeiro filho. */
void uvria_CNISExpression_destroi_e_apaga(uvria_CNISExpression *este)
{
    este->vt = (const uvria_CNISExpression_vt *)(uvria_vt_CNISExpression + 2);
    if (este->partes[0]) este->partes[0] = NULL;
    uvria_apaga(este);
}
