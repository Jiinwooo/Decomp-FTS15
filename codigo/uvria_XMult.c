/* Multiplicação de cada canal RGBA sobre 255, com arredondamento ao inteiro mais próximo. */
#include "uvria_fts15_tipos.h"
static uint32_t canal_produto(uint32_t a,uint32_t b)
{
    return ((a&255u)*(b&255u)+127u)/255u;
}
/* _Z8XMultColjj @0018e758
*/
uint32_t uvria_XMultCol(uint32_t a,uint32_t b)
{
    return canal_produto(a,b) | (canal_produto(a>>8,b>>8)<<8)
         | (canal_produto(a>>16,b>>16)<<16) | (canal_produto(a>>24,b>>24)<<24);
}
