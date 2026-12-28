/* Atualização do estado MT do gerador de números de jogo. */
#include "uvria_fts15_tipos.h"
typedef struct {uint32_t estado[624];uint32_t *cursor;} uvria_RNG_2;
UVRIA_LAYOUT32(uvria_RNG_2,cursor,0x9c0);
UVRIA_TAMANHO32(uvria_RNG_2,0x9c4);
static uint32_t mistura(uint32_t atual,uint32_t seguinte)
{
    uint32_t par=(atual&0x80000000u)|(seguinte&0x7fffffffu);
    return (par>>1)^((seguinte&1u)?0x9908b0dfu:0u);
}
/* _ZN25CXGSRandomNumberGenerator6ReloadEv @003b58b4 */
void uvria_CXGSRandomNumberGenerator_Reload(uvria_RNG_2 *este)
{
    for(size_t i=0;i<227;i++)
        este->estado[i]=este->estado[i+397]^mistura(este->estado[i],este->estado[i+1]);
    for(size_t i=227;i<623;i++)
        este->estado[i]=este->estado[i-227]^mistura(este->estado[i],este->estado[i+1]);
    este->estado[623]=este->estado[396]^mistura(este->estado[623],este->estado[0]);
    este->cursor=este->estado;
}
