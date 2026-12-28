/* Bloco único de memória das cenas: nasce, morre e volta ao começo. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(NISMem_iPoolSize) extern uint32_t uvria_NISMem_iPoolSize;
UVRIA_JOGO(NISMem_pMemPool) extern uint8_t *uvria_NISMem_pMemPool;
UVRIA_JOGO(NISMem_pPointer) extern uint8_t *uvria_NISMem_pPointer;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
typedef struct { void *espaco; } uvria_CelulaNIS;
/* _Z11NISMem_Initj @002df8e0 : em 64 bits o bloco dobra, porque o que se guarda nele é quase todo de ponteiros
*/
void uvria_NISMem_Init(uint32_t tamanho)
{
    uvria_NISMem_iPoolSize = tamanho;
    uvria_NISMem_pMemPool = uvria_novo_vetor((uint32_t)(tamanho / 4 * sizeof(uvria_CelulaNIS)), 0, 0);
    uvria_NISMem_pPointer = uvria_NISMem_pMemPool;
    memset(uvria_NISMem_pMemPool, 0, tamanho / 4 * sizeof(uvria_CelulaNIS));
}
/* _Z15NISMem_Shutdownv @002df93c */
void uvria_NISMem_Shutdown(void)
{
    if (uvria_NISMem_pMemPool) uvria_apaga_vetor(uvria_NISMem_pMemPool);
    uvria_NISMem_pMemPool = NULL;
    uvria_NISMem_pPointer = NULL;
}
/* _Z12NISMem_Clearv @002df994 */
void uvria_NISMem_Clear(void)
{
    uvria_NISMem_pPointer = uvria_NISMem_pMemPool;
}
