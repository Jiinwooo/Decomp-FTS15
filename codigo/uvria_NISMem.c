/* Avanço do cursor do armazenamento temporário de cenas. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(NISMem_pPointer) extern uint8_t *uvria_NISMem_pPointer;
/* _Z13NISMem_Mallocj @002df9c4
*/
uint8_t *uvria_NISMem_Malloc(unsigned tamanho)
{
    uint8_t *inicio=uvria_NISMem_pPointer;uvria_NISMem_pPointer+=tamanho;return inicio;
}
