/* Remoção de uma repetição nomeada e funções de vídeo vazias do port. */
#include "uvria_CXGSFileSystem.h"
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *raiz);
/* _Z15MR_DeleteReplayPKc @0031e174
*/
void uvria_MR_DeleteReplay(const char *arquivo)
{
    uvria_CXGSFileSystem *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS:");if(fs)fs->vt->Delete(fs,arquivo);
}
/* _Z19MR_InitXVIDEncodingv @0031e6e8 */
void uvria_MR_InitXVIDEncoding(void)
{
}
/* _Z16MR_SaveXVIDFramev @0031e744 */
void uvria_MR_SaveXVIDFrame(void)
{
}
