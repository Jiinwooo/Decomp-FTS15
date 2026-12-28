/* Mistura as quatro componentes de ARGB com o viés usado pelo jogo. */
#include "uvria_fts15_tipos.h"
/* _Z7XMixColjjf @0018e80c
*/
uint32_t uvria_XMixCol(uint32_t a,uint32_t b,float t)
{
    if(t<0)t=0;else if(t>1)t=1;
    if(__builtin_isnan(t))return 0;
    uint32_t cor=0;
    for(unsigned passo=0;passo<32;passo+=8){
        float x=(float)((a>>passo)&255u),y=(float)((b>>passo)&255u);
        uint32_t misto=(uint32_t)(y*t+x*(1.0f-t)+0.05f);cor|=(misto&255u)<<passo;
    }
    return cor;
}
