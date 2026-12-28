/* Encaminha a lista de argumentos para o formatador de texto de 16 bits. */
#include "uvria_fts15_tipos.h"
#include <stdarg.h>
UVRIA_JOGO(_Z9xvsprintfPwPKcSt9__va_list) extern int uvria_xvsprintf_c(uvria_letra *,const char *,va_list);
UVRIA_JOGO(_Z9xvsprintfPwPKwSt9__va_list) extern int uvria_xvsprintf(uvria_letra *,const uvria_letra *,va_list);

/* _Z8xsprintfPwPKcz @003b8a30 */
int uvria_xsprintf_c(uvria_letra *destino,const char *formato,...)
{
    va_list argumentos;va_start(argumentos,formato);
    int n=uvria_xvsprintf_c(destino,formato,argumentos);va_end(argumentos);return n;
}

/* _Z8xsprintfPwPKwz @003b8a60 */
int uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...)
{
    va_list argumentos;va_start(argumentos,formato);
    int n=uvria_xvsprintf(destino,formato,argumentos);va_end(argumentos);return n;
}
