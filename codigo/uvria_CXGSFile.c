/* Interface de arquivo do motor e delegação ao manipulador assíncrono. */
#include "uvria_CXGSFile.h"

/* _ZNK8CXGSFile18GetMemoryMappedPosEv @003a0b50 */
const void *uvria_CXGSFile_GetMemoryMappedPos(const uvria_CXGSFile *este)
{
    (void)este;
    return NULL;
}

/* _ZN8CXGSFile9ReadAsyncEPvxxS0_P14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003ad948 */
bool uvria_CXGSFile_ReadAsync(uvria_CXGSFile *este, void *destino, int64_t tamanho,
                              int64_t posicao, void *contexto, void *evento)
{
    if (!este->vt->aberto(este)) return false;
    uvria_FilaArquivo *fila = este->vt->fila(este);
    return fila && fila->vt->ler(fila, este, destino, tamanho, posicao, contexto, evento);
}

/* _ZN8CXGSFile10WriteAsyncEPKvxxPvP14CXGSAsyncEventI22TXGSFileAsyncEventDataE @003ad9e0 */
bool uvria_CXGSFile_WriteAsync(uvria_CXGSFile *este, const void *origem, int64_t tamanho,
                               int64_t posicao, void *contexto, void *evento)
{
    if (!este->vt->aberto(este)) return false;
    uvria_FilaArquivo *fila = este->vt->fila(este);
    return fila && fila->vt->escrever(fila, este, origem, tamanho, posicao, contexto, evento);
}
