#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN17CXGSXmlMemWrapper8MemAllocEj @0044909c
*/
void * uvria_CXGSXmlMemWrapper_MemAlloc(unsigned tamanho)
{
    return uvria_novo_vetor(tamanho,0,0);
}

/* _ZN17CXGSXmlMemWrapper7MemFreeEPv @004490a8 */
void uvria_CXGSXmlMemWrapper_MemFree(void *dados)
{
    if(dados) uvria_apaga_vetor(dados);
}


