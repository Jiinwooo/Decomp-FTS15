/* Consultas do arquivo e rejeição de toda escrita em assets. */
#include "uvria_CXGSFile_Android.h"
UVRIA_JOGO(_ZN22CXGSFileSystem_Android14ms_pAsyncQueueE) extern uvria_FilaFSAndroid *uvria_CXGSFileSystem_Android_fila;

/* _ZN16CXGSFile_Android5WriteEPKvx @003c1334 */
int64_t uvria_CXGSFile_Android_Write(uvria_ArquivoAsset *este,const void *origem,int64_t bytes)
{
    (void)este; (void)origem; (void)bytes; return -1;
}

/* _ZN16CXGSFile_Android13GetAttributesEv @003c13a4 */
const uvria_AtributosArquivo * uvria_CXGSFile_Android_GetAttributes(uvria_ArquivoAsset *este)
{
    return &este->atributos;
}

/* _ZN16CXGSFile_Android6IsOpenEv @003c13d8 */
bool uvria_CXGSFile_Android_IsOpen(uvria_ArquivoAsset *este)
{
    return este->aberto;
}

/* _ZN16CXGSFile_Android15GetAsyncHandlerEv @003c13e0 */
uvria_FilaFSAndroid * uvria_CXGSFile_Android_GetAsyncHandler(uvria_ArquivoAsset *este)
{
    (void)este; return uvria_CXGSFileSystem_Android_fila;
}

/* _ZN16CXGSFile_Android12GetModeFlagsEv @003c1400 */
unsigned uvria_CXGSFile_Android_GetModeFlags(uvria_ArquivoAsset *este)
{
    return este->modo;
}


