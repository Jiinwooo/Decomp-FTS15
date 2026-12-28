/* Atributos, modo e fila de operações do arquivo de documentos. */
#include "uvria_CXGSFile_AndroidDocs.h"
UVRIA_JOGO(_ZN22CXGSFileSystem_Android14ms_pAsyncQueueE) extern uvria_FilaFSAndroid *uvria_CXGSFileSystem_Android_fila;

/* _ZN20CXGSFile_AndroidDocs13GetAttributesEv @003c2e44 */
const uvria_AtributosArquivo * uvria_CXGSFile_AndroidDocs_GetAttributes(uvria_ArquivoDocs *este)
{
    return &este->atributos;
}

/* _ZN20CXGSFile_AndroidDocs6IsOpenEv @003c2e78 */
bool uvria_CXGSFile_AndroidDocs_IsOpen(uvria_ArquivoDocs *este)
{
    return este->aberto;
}

/* _ZN20CXGSFile_AndroidDocs15GetAsyncHandlerEv @003c2e80 */
uvria_FilaFSAndroid * uvria_CXGSFile_AndroidDocs_GetAsyncHandler(uvria_ArquivoDocs *este)
{
    (void)este; return uvria_CXGSFileSystem_Android_fila;
}

/* _ZN20CXGSFile_AndroidDocs12GetModeFlagsEv @003c2ea0 */
unsigned uvria_CXGSFile_AndroidDocs_GetModeFlags(uvria_ArquivoDocs *este)
{
    return este->modo;
}


