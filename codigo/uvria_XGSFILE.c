/* Montagem e desmontagem do sistema de arquivos do jogo. */
#include "uvria_CXGSFileSystem_Android.h"
#include "uvria_CXGSAsyncEvent_arquivo.h"
UVRIA_JOGO(g_pXGSFileSystem) extern uvria_FSAndroid *uvria_g_pXGSFileSystem;
UVRIA_JOGO(g_pIPhonePackageFileSystem) extern uvria_FSAndroid *uvria_g_pIPhonePackageFileSystem;
UVRIA_JOGO(g_pIPhoneTempFileSystem) extern uvria_FSAndroid *uvria_g_pIPhoneTempFileSystem;
UVRIA_JOGO(g_pIPhoneDocsFileSystem) extern uvria_FSAndroid *uvria_g_pIPhoneDocsFileSystem;
UVRIA_JOGO(g_pIPhoneCachesFileSystem) extern uvria_FSAndroid *uvria_g_pIPhoneCachesFileSystem;
UVRIA_JOGO(g_pIPhoneSupportFileSystem) extern uvria_FSAndroid *uvria_g_pIPhoneSupportFileSystem;
UVRIA_JOGO(_ZN17CXGSFile_Buffered9ms_pEventE) extern uvria_CXGSAsyncEvent_arquivo *uvria_CXGSFile_Buffered_ms_pEvent;
UVRIA_JOGO(_ZN13CXGSFile_ZLib14ms_pAsyncQueueE) extern uvria_FilaFSAndroid *uvria_CXGSFile_ZLib_ms_pAsyncQueue;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue13ms_tAsyncPoolE) extern uvria_PoolAvisoArquivo uvria_CXGSFile_AsyncQueue_ms_tAsyncPool;
UVRIA_JOGO(_ZN19CXGSFile_AsyncQueue16ms_pDummyAsyncOpE) extern void *uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN22CXGSFileSystem_AndroidC2EPKcS1_) extern uvria_FSAndroid *uvria_CXGSFileSystem_Android_cria(uvria_FSAndroid *,const char *,const char *);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android23AndroidGetExpansionPathEv) extern const char *uvria_CXGSFileSystem_Android_AndroidGetExpansionPath(void);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android8ShutdownEv) extern void uvria_CXGSFileSystem_Android_Shutdown(void);
UVRIA_JOGO(_ZN17CXGSFile_Buffered10InitialiseEv) extern void uvria_CXGSFile_Buffered_Initialise(void);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataED2Ev) extern uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_destroi(uvria_CXGSAsyncEvent_arquivo *);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing10DeallocateEPv) extern void uvria_CXGSMemPool_Resizing_Deallocate(uvria_PoolAvisoArquivo *,void *);
static uvria_FSAndroid *monta(const char *id){return uvria_CXGSFileSystem_Android_cria(uvria_novo(sizeof(uvria_FSAndroid),0,0),"",id);}
static void solta(uvria_FSAndroid *s){if(s)s->base.vt->apaga(s);}

/* _Z18XGSFILE_Initialisev @003ad434
*/
void uvria_XGSFILE_Initialise(void)
{
    uvria_g_pXGSFileSystem=monta("PKG");uvria_g_pIPhonePackageFileSystem=uvria_g_pXGSFileSystem;
    uvria_g_pIPhoneDocsFileSystem=monta("DOCS");uvria_g_pIPhoneSupportFileSystem=monta("SUPPORT");
    uvria_CXGSFileSystem_Android_AndroidGetExpansionPath();uvria_CXGSFile_Buffered_Initialise();
}

/* _Z15XGSFILE_Cleanupv @003ad644
*/
void uvria_XGSFILE_Cleanup(void)
{
    solta(uvria_g_pIPhonePackageFileSystem);solta(uvria_g_pIPhoneTempFileSystem);solta(uvria_g_pIPhoneDocsFileSystem);
    solta(uvria_g_pIPhoneCachesFileSystem);solta(uvria_g_pIPhoneSupportFileSystem);
    uvria_g_pIPhoneSupportFileSystem=NULL;uvria_g_pIPhoneDocsFileSystem=NULL;uvria_g_pIPhoneCachesFileSystem=NULL;
    uvria_g_pIPhoneTempFileSystem=NULL;uvria_g_pIPhonePackageFileSystem=NULL;uvria_g_pXGSFileSystem=NULL;
    if(uvria_CXGSFile_Buffered_ms_pEvent){uvria_apaga(uvria_CXGSAsyncEvent_arquivo_destroi(uvria_CXGSFile_Buffered_ms_pEvent));uvria_CXGSFile_Buffered_ms_pEvent=NULL;}
    if(uvria_CXGSFile_ZLib_ms_pAsyncQueue){uvria_FilaFSAndroid *f=uvria_CXGSFile_ZLib_ms_pAsyncQueue;f->vt->apaga(f);uvria_CXGSFile_ZLib_ms_pAsyncQueue=NULL;}
    uvria_CXGSFileSystem_Android_Shutdown();
    if(uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp){uvria_CXGSMemPool_Resizing_Deallocate(&uvria_CXGSFile_AsyncQueue_ms_tAsyncPool,uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp);uvria_CXGSFile_AsyncQueue_ms_pDummyAsyncOp=NULL;}
}
