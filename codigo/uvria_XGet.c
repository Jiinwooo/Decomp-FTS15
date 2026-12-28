/* Cor de maior contraste entre branco e preto. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern unsigned uvria_XMATH_RGBDiff(unsigned a,unsigned b);
/* _Z17XGetContrastBWColj @0018e92c */
uint32_t uvria_XGetContrastBWCol(uint32_t cor)
{
    unsigned preto=uvria_XMATH_RGBDiff(cor,0xff000000u);unsigned branco=uvria_XMATH_RGBDiff(cor,0xffffffffu);
    return branco<preto?0xff000000u:0xffffffffu;
}
