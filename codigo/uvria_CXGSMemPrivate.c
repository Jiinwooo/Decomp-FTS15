/* API de alocação da plataforma: a escolha de malloc/memalign usa a comparação sem sinal original. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(free) extern void uvria_free(void *);

/* _ZN14CXGSMemPrivate32Platform_GetSystemAllocAlignmentEj @003c3430 */
unsigned uvria_CXGSMemPrivate_Platform_GetSystemAllocAlignment(unsigned bytes)
{
    (void)bytes; return 8;
}

/* _ZN14CXGSMemPrivate19Platform_SystemFreeEPv10EAllocType @003c343c */
void uvria_CXGSMemPrivate_Platform_SystemFree(void *dados,int tipo)
{
    (void)tipo; uvria_free(dados);
}


