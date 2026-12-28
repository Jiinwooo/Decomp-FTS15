/* Controle de transferência em segundo plano. */
#include "uvria_CXGSHttpDownload.h"
UVRIA_JOGO(_ZTV16CXGSHttpDownload) extern const void *const uvria_vt_CXGSHttpDownload[];
UVRIA_JOGO(_ZN8XGSMutexD1Ev) extern void *uvria_XGSMutex_destroi(uvria_MutexHTTP *);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_MutexHTTP *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_MutexHTTP *);
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern void *uvria_CXGSJobQueue_destroi(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern void uvria_UnicodeToUTF8(char *,const uvria_letra *,uint32_t);
UVRIA_JOGO(_ZN16CXGSHttpDownload18StartAsyncDownloadEP7CXGSJobPv) extern void uvria_CXGSHttpDownload_StartAsyncDownload(uvria_JobHTTP *,void *);
UVRIA_JOGO(_ZN7CXGSJobC2EPFvPS_PvES1_P14CXGSAsyncEventIS0_E) extern uvria_JobHTTP *uvria_CXGSJob_cria(uvria_JobHTTP *,void (*)(uvria_JobHTTP *,void *),void *,void *);
UVRIA_JOGO(_ZN12CXGSJobQueue9InsertJobEP7CXGSJob) extern void uvria_CXGSJobQueue_InsertJob(void *,uvria_JobHTTP *);
UVRIA_JOGO(curl_version) extern const char *uvria_curl_version(void);
void uvria_CXGSHttpDownload_Cleanup(uvria_CXGSHttpDownload *);
static void liberar_dados(uvria_CXGSHttpDownload *este)
{
    if(este->dados){ uvria_apaga_vetor(este->dados); este->dados=NULL; }
    este->bytes=0;
}
static void finalizar(uvria_CXGSHttpDownload *este)
{
    este->vt=(const uvria_CXGSHttpDownload_vt *)(uvria_vt_CXGSHttpDownload+2);
    uvria_CXGSHttpDownload_Cleanup(este);
    uvria_XGSMutex_destroi(&este->mutex);
}

/* _ZN16CXGSHttpDownload4InitEv @00454b58 */
void uvria_CXGSHttpDownload_Init(uvria_CXGSHttpDownload *este)
{
    este->progresso=0;
}

/* _ZN16CXGSHttpDownload7CleanupEv @00454ba8 */
void uvria_CXGSHttpDownload_Cleanup(uvria_CXGSHttpDownload *este)
{
    if(este->fila){ uvria_apaga(uvria_CXGSJobQueue_destroi(este->fila)); este->fila=NULL; }
    liberar_dados(este);
    if(este->campos){ uvria_apaga_vetor(este->campos); este->campos=NULL; }
    este->total_campos=0;
    if(este->auxiliar) uvria_apaga_vetor(este->auxiliar);
    este->auxiliar=NULL;
}

/* _ZN16CXGSHttpDownload8FreeDataEv @00454c6c */
void uvria_CXGSHttpDownload_FreeData(uvria_CXGSHttpDownload *este)
{
    liberar_dados(este);
}

/* _ZN16CXGSHttpDownload16ProgressCallbackEPvdddd @0045539c */
int uvria_CXGSHttpDownload_ProgressCallback(uvria_CXGSHttpDownload *este,double total_down,double recebidos,double total_up,double enviados)
{
    este->total_down=total_down; este->recebidos=recebidos; este->total_up=total_up; este->enviados=enviados;
    return -(este->cancelado&1);
}

/* _ZN16CXGSHttpDownload13StartDownloadEPKwjib @004555a0
*/
bool uvria_CXGSHttpDownload_StartDownload(uvria_CXGSHttpDownload *este,const uvria_letra *url,unsigned flags,int limite,bool opcao)
{
    (void)flags;
    este->contexto.url=uvria_novo_vetor(limite<0 ? UINT32_MAX : (uint32_t)limite,0,0);
    uvria_UnicodeToUTF8(este->contexto.url,url,limite);
    este->cancelado=0; este->terminado=0; este->opcao=opcao; este->progresso=0; este->contexto.download=este;
    uvria_JobHTTP *job=uvria_novo(sizeof *job,0,0);
    uvria_CXGSJob_cria(job,uvria_CXGSHttpDownload_StartAsyncDownload,&este->contexto,NULL);
    uvria_CXGSJobQueue_InsertJob(este->fila,job); return true;
}

/* _ZN16CXGSHttpDownload6CancelEv @00455648 */
void uvria_CXGSHttpDownload_Cancel(uvria_CXGSHttpDownload *este)
{
    este->cancelado=1;
}

/* _ZN16CXGSHttpDownload19GetDownloadProgressEv @00455654 */
int uvria_CXGSHttpDownload_GetDownloadProgress(uvria_CXGSHttpDownload *este)
{
    return este->progresso;
}

/* _ZN16CXGSHttpDownload7GetDataEv @0045565c */
void * uvria_CXGSHttpDownload_GetData(uvria_CXGSHttpDownload *este)
{
    uvria_XGSMutex_Lock(&este->mutex); void *resultado=este->dados;
    uvria_XGSMutex_Unlock(&este->mutex); return resultado;
}

/* _ZN16CXGSHttpDownload11GetDataSizeEv @00455688 */
int uvria_CXGSHttpDownload_GetDataSize(uvria_CXGSHttpDownload *este)
{
    uvria_XGSMutex_Lock(&este->mutex); int resultado=este->bytes;
    uvria_XGSMutex_Unlock(&este->mutex); return resultado;
}

/* _ZN16CXGSHttpDownload19GetExpectedDataSizeEv @004556b4 */
int uvria_CXGSHttpDownload_GetExpectedDataSize(uvria_CXGSHttpDownload *este)
{
    uvria_XGSMutex_Lock(&este->mutex); double n=este->total_down;
    uvria_XGSMutex_Unlock(&este->mutex);
    int tamanho = n>=2147483647.0 ? INT32_MAX : n<=-2147483648.0 ? INT32_MIN : n==n ? (int)n : 0;
    return tamanho ? tamanho : -1;
}

/* _ZN16CXGSHttpDownload16PrintVersionInfoEv @00455810 */
void uvria_CXGSHttpDownload_PrintVersionInfo(void)
{
    (void)uvria_curl_version();
}

/* _ZN16CXGSHttpDownloadD1Ev @00454b64 */
uvria_CXGSHttpDownload * uvria_CXGSHttpDownload_destroi(uvria_CXGSHttpDownload *este)
{
    finalizar(este); return este;
}

/* _ZN16CXGSHttpDownloadD0Ev @00454c24 */
void uvria_CXGSHttpDownload_destroi_e_apaga(uvria_CXGSHttpDownload *este)
{
    finalizar(este); uvria_apaga(este);
}

