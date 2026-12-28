#include "uvria_pontos.h"
UVRIA_JOGO(_Z9XMATH_MagPK6TPoint) extern int uvria_XMATH_Mag(const uvria_TPoint *);
UVRIA_JOGO(_Z11XMATH_MagSqPK6TPoint) extern int uvria_XMATH_MagSq(const uvria_TPoint *);
UVRIA_JOGO(_Z15XMATH_NormalizeP6TPointi) extern void uvria_XMATH_Normalize(uvria_TPoint *,int);

/* _ZN6TPoint9MagnitudeEv @00157114 */
int uvria_TPoint_Magnitude(uvria_TPoint *este)
{
    return uvria_XMATH_Mag(este);
}

/* _ZN6TPoint15MagnitudeSquareEv @00157118 */
int uvria_TPoint_MagnitudeSquare(uvria_TPoint *este)
{
    return uvria_XMATH_MagSq(este);
}

/* _ZN6TPoint9NormalizeEi @0015711c */
void uvria_TPoint_Normalize(uvria_TPoint *este,int tamanho)
{
    uvria_XMATH_Normalize(este,tamanho);
}


