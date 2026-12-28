/* Seleção de diretório, avisos de arquivo e relógio de quadros. */
#include "uvria_CMyProfile.h"
UVRIA_JOGO(g_pIPhoneDocsFileSystem) extern void *uvria_g_pIPhoneDocsFileSystem;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern void *uvria_g_pXGSFileSystemPKG;
UVRIA_JOGO(_ZN14CXGSFileSystem8RegisterEPS_PKc) extern void uvria_CXGSFileSystem_Register(void *,const char *);
UVRIA_JOGO(SYSCORE_pDiskErrorNotifier) extern bool *uvria_SYSCORE_pDiskErrorNotifier;
UVRIA_JOGO(SYSCORE_iBaseTick) extern uint64_t uvria_SYSCORE_iBaseTick;
UVRIA_JOGO(_ZN8CXGSTime25GetSystemTimeMicroSecondsEv) extern int64_t uvria_CXGSTime_GetSystemTimeMicroSeconds(void);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_LAYOUT32(uvria_CMyProfile,teclado.viu_tutorial,0x8a68);

/* _Z24SYSCORE_SetGameDirectory13EFTSDirectory @00157310
*/
void uvria_SYSCORE_SetGameDirectory(int diretorio)
{
    if(diretorio==2) uvria_CXGSFileSystem_Register(uvria_g_pIPhoneDocsFileSystem,"XGS");
    else if(diretorio==0 || diretorio==1) uvria_CXGSFileSystem_Register(uvria_g_pXGSFileSystemPKG,"XGS");
}

/* _Z20SYSCORE_CheckMemHeapi @001588bc */
int uvria_SYSCORE_CheckMemHeap(int heap){return heap;}

/* _Z28SYSCORE_SetDiskErrorNotifierPb @001589b8 */
void uvria_SYSCORE_SetDiskErrorNotifier(bool *aviso){uvria_SYSCORE_pDiskErrorNotifier=aviso;}

/* _Z31SYSCORE_FileSystemErrorCallbackP14CXGSFileSystem9EXGSErroriP8CXGSFilePKc @001589d8 */
int uvria_SYSCORE_FileSystemErrorCallback(void *sistema,int erro,int detalhe,void *arquivo,const char *nome)
{
    (void)sistema;(void)detalhe;(void)arquivo;(void)nome;
    if(uvria_SYSCORE_pDiskErrorNotifier) *uvria_SYSCORE_pDiskErrorNotifier=true;
    return erro;
}

/* _Z15SYSCORE_GetTickv @00158c04
*/
uint64_t uvria_SYSCORE_GetTick(void)
{
    uint64_t milissegundos=(uint64_t)(uvria_CXGSTime_GetSystemTimeMicroSeconds()/1000);
    if(!uvria_SYSCORE_iBaseTick || milissegundos<uvria_SYSCORE_iBaseTick) uvria_SYSCORE_iBaseTick=milissegundos;
    return milissegundos-uvria_SYSCORE_iBaseTick;
}

/* _Z25SYSCORE_SetTutorialPlayedv @0033e934 */
void uvria_SYSCORE_SetTutorialPlayed(void)
{
    uvria_MP_cMyProfile.teclado.viu_tutorial=true;
    (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}
