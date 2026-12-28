/* Avaliação tridimensional de uma variável relativa da cena. */
#include "uvria_CNISScene.h"
UVRIA_JOGO(g_vZero3) extern const uvria_TPoint3D uvria_g_vZero3;
UVRIA_JOGO(_ZNK14CNISExpression6GetIntEPK9CNISScene) extern int uvria_CNISExpression_GetInt(const uvria_CNISExpression *este,const uvria_CNISScene *cena);
UVRIA_JOGO(_ZNK14CNISExpression10GetPoint3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISExpression_GetPoint3D(const uvria_CNISExpression *este,const uvria_CNISScene *cena);

/* _ZNK15CNISRelVariable5Get3DEPK9CNISScene @002f3680
 * Uma variável geométrica válida tem no máximo três componentes.
*/
uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *este,const uvria_CNISScene *cena)
{
    if(!este->expressoes)return uvria_g_vZero3;
    if(este->total<2)return uvria_CNISExpression_GetPoint3D(este->expressoes,cena);
    int32_t v[3]={0};
    for(int i=0;i<este->total;i++)v[i]=uvria_CNISExpression_GetInt(&este->expressoes[i],cena);
    return (uvria_TPoint3D){v[0],v[1],v[2]};
}
