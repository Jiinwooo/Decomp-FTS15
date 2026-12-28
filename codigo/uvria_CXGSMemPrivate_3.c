/* Realocação da plataforma: repassa direto ao realloc do sistema. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(realloc) extern void *uvria_realloc(void *memoria, size_t bytes);

/* _ZN14CXGSMemPrivate22Platform_SystemReallocEPvjR10EAllocType @003c3438 : o tipo de alocação não é alterado */
void *uvria_CXGSMemPrivate_Platform_SystemRealloc(void *memoria, uint32_t bytes, int32_t *tipo)
{
    (void)tipo;
    return uvria_realloc(memoria, bytes);
}
