/* Ajusta a opacidade preservando os três componentes de cor. */
#include "uvria_fts15_tipos.h"
/* _Z28XGSColour_AddPercentileAlphajf @003ab04c
*/
uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb,float fator)
{
    if(fator<0.0f)fator=0.0f;else if(fator>1.0f)fator=1.0f;
    unsigned a=__builtin_isnan(fator)?0:(unsigned)((float)(argb>>24)*fator);
    return (argb&0xffffffu)|(a<<24);
}
