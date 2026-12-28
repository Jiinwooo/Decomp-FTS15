/* Contas de direção do gramado. */
#include "uvria_pontos.h"

UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int32_t uvria_XMATH_ArcTan(int32_t y, int32_t x);

/* _Z12GU_IsRotWide6TPointS_i @00310f00 : a direção foge mais de 90 graus da linha entre os pontos? (0x4000 = volta inteira) */
bool uvria_GU_IsRotWide(uvria_TPoint a, uvria_TPoint b, int32_t rot)
{
    int32_t d = ((rot + 0x2000 - uvria_XMATH_ArcTan(a.y - b.y, b.x - a.x)) & 0x3fff) - 0x2000;
    return (d < 0 ? -d : d) < 0x1000;
}
