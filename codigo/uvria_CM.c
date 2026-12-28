/* Data e ciclo de vida do arquivo da partida atual. */
#include "uvria_CXGSFileSystem.h"
typedef struct { uint8_t desc[16]; int32_t data; } uvria_Status_cm;
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_Status_cm uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_CXGSFileSystem *uvria_CXGSFileSystem_FindFileSystem(const char *raiz);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int diretorio);
/* _Z15CM_SetStartDatel @0031a194 */
void uvria_CM_SetStartDate(int32_t data)
{
    uvria_CM_tSaveMatchStatus.data=(int32_t)data;
}
/* _Z26CM_DeleteCurrentMatchStatev @0031ac1c */
void uvria_CM_DeleteCurrentMatchState(void)
{
    uvria_SYSCORE_SetGameDirectory(2); uvria_CXGSFileSystem *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if(fs)fs->vt->Delete(fs,"DOCS:CurrentMatch.dat");uvria_SYSCORE_SetGameDirectory(0);
}
