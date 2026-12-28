/* Versão com limite do formatador de texto do motor. */
#include "uvria_fts15_tipos.h"
#include <stdarg.h>
UVRIA_JOGO(_Z10xvsnprintfPwjPKwSt9__va_list) extern int uvria_xvsnprintf(uvria_letra *,unsigned,const uvria_letra *,va_list);
/* _Z9xsnprintfPwjPKwz @003b8d6c
*/
int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...)
{
    va_list va;va_start(va,formato);int n=uvria_xvsnprintf(destino,limite,formato,va);va_end(va);return n;
}
