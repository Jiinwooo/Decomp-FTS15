/* Mensagem de diagnóstico de uma cena. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(sErrorTypes) extern const char *uvria_sErrorTypes[5];
UVRIA_JOGO(printf) extern int uvria_printf(const char *formato,...);
/* _Z14NISError_Print13ENISErrorTypePKc @002f11cc
*/
void uvria_NISError_Print(int tipo,const char *mensagem)
{
    uvria_printf("NISERROR: %s:%s/n",uvria_sErrorTypes[tipo],mensagem);
}
