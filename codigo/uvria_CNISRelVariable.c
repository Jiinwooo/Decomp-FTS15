/* Valores da cena expressos por uma posição composta ou por componentes separados. */
#include "uvria_CNISScene.h"
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZNK14CNISExpression6GetIntEPK9CNISScene) extern int uvria_CNISExpression_GetInt(const uvria_CNISExpression *este, const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN14CNISExpression13GetReturnTypeEv) extern int uvria_CNISExpression_GetReturnType(const uvria_CNISExpression *este);
UVRIA_JOGO(_ZNK14CNISExpression10GetPoint3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISExpression_GetPoint3D(const uvria_CNISExpression *este, const uvria_CNISScene *cena);

/* _ZN15CNISRelVariableD2Ev @002f35d4 */
uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *este)
{
    if (este->expressoes) este->expressoes = NULL;
    return este;
}
/* _ZNK15CNISRelVariable3GetEPK9CNISScene @002f35e8
*/
uvria_TPoint uvria_CNISRelVariable_Get(const uvria_CNISRelVariable *este, const uvria_CNISScene *cena)
{
    if (!este->expressoes) return (uvria_TPoint){uvria_g_vZero3.x, uvria_g_vZero3.y};
    if (este->total > 1) {
        int x = uvria_CNISExpression_GetInt(&este->expressoes[0], cena);
        int y = uvria_CNISExpression_GetInt(&este->expressoes[1], cena);
        return (uvria_TPoint){x,y};
    }
    uvria_TPoint3D ponto = uvria_CNISExpression_GetPoint3D(este->expressoes, cena);
    return (uvria_TPoint){ponto.x, ponto.y};
}
/* _ZNK15CNISRelVariable6GetIntEPK9CNISScenei @002f374c
*/
int uvria_CNISRelVariable_GetInt(const uvria_CNISRelVariable *este, const uvria_CNISScene *cena, int indice)
{
    if (!este->expressoes) return 0;
    if (este->total > 1) {
        if (indice >= este->total) return 0;
        return uvria_CNISExpression_GetInt(&este->expressoes[indice], cena);
    }
    if (indice >= 3) return 0;
    if (uvria_CNISExpression_GetReturnType(este->expressoes) == 0 && indice == 0)
        return uvria_CNISExpression_GetInt(este->expressoes, cena);
    if (uvria_CNISExpression_GetReturnType(este->expressoes) != 2) return 0;
    uvria_TPoint3D ponto = uvria_CNISExpression_GetPoint3D(este->expressoes, cena);
    const int componentes[3] = {ponto.x, ponto.y, ponto.z};
    return componentes[indice];
}
