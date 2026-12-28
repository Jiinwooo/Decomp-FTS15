/* Minúsculas ASCII, preservando outros bytes. */
#include "uvria_fts15_tipos.h"
/* _Z6strlwrPc @003ab154 : ModelGet e ScanStadiumModelsDirectory passam o r0 devolvido adiante; a original mantém o ponteiro inicial em r0. */
char * uvria_strlwr(char *s)
{
    char *inicio=s;
    for(;*s;++s)if((unsigned char)*s>='A'&&(unsigned char)*s<='Z')*s=(char)(*s+('a'-'A'));
    return inicio;
}
