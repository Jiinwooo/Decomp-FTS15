/* Copia até o limite e devolve o comprimento completo da origem. */
#include "uvria_fts15_tipos.h"
/* _Z8xstrlcpyPwPKwj @003b7420
*/
int uvria_xstrlcpy(uvria_letra *destino,const uvria_letra *origem,unsigned limite)
{
    const uvria_letra *s=origem;unsigned n=0;
    while(*s){if(n+1<limite)destino[n]=*s;++s;++n;}
    if(limite)destino[n<limite?n:limite-1]=0;return (int)n;
}
