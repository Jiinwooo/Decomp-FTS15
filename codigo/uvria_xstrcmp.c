/* Compara unidades de dezesseis bits com um resultado normalizado. */
#include "uvria_fts15_tipos.h"
/* _Z7xstrcmpPKwS0_ @003b755c
*/
int uvria_xstrcmp(const uvria_letra *a,const uvria_letra *b)
{
    while(*b && *a==*b){++a;++b;}
    return *a<*b?-1:*a>*b?1:0;
}
