/* Dispara a busca de jogadores numa fila de trabalho, com a caixa de espera na frente. */
#include "uvria_CXGSJobQueue.h"

typedef struct { int32_t tipo; } uvria_CriteriosBusca_13;
/* A fila guarda semáforo e thread nativos: cresce em 64 bits. */
typedef struct {
    void *livres, *primeiro, **fim, *reserva;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX == UINT32_MAX ? 48 : 64];
    _Alignas(void *) uint8_t thread[UINTPTR_MAX == UINT32_MAX ? 52 : 72];
    uint8_t termina, desconhecido_75[3];
} uvria_FilaBusca_13;
UVRIA_TAMANHO32(uvria_FilaBusca_13, 0x78);

UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(uint32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, bool a);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CXGSJobC2EPFvPS_PvES1_P14CXGSAsyncEventIS0_E) extern uvria_JobHTTP *uvria_CXGSJob_cria(uvria_JobHTTP *este,void (*acao)(uvria_JobHTTP *,void *),void *dados,void *evento);
UVRIA_JOGO(_ZN10CTransfers18ms_tSearchCriteriaE) extern uvria_CriteriosBusca_13 uvria_CTransfers_ms_tSearchCriteria;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults14ms_eSearchTypeE) extern int32_t uvria_CFESTransfersSearchResults_ms_eSearchType;
UVRIA_JOGO(_ZN19CFESTransfersSearch12ms_pJobQueueE) extern uvria_FilaBusca_13 *uvria_CFESTransfersSearch_ms_pJobQueue;
UVRIA_JOGO(_ZN19CFESTransfersSearch16SearchFinishedCBEv) extern void uvria_CFESTransfersSearch_SearchFinishedCB(void);
UVRIA_JOGO(_ZN10CTransfers22StartAsyncPlayerSearchEP7CXGSJobPv) extern void uvria_CTransfers_StartAsyncPlayerSearch(uvria_JobHTTP *trabalho, void *dados);
UVRIA_JOGO(_ZN16CFELoadingDialog19SetShutdownCallbackEPFvvE) extern void uvria_CFELoadingDialog_SetShutdownCallback(void (*acao)(void));
UVRIA_JOGO(_ZN12CXGSJobQueueD2Ev) extern void *uvria_CXGSJobQueue_destroi(uvria_FilaBusca_13 *este);
UVRIA_JOGO(_ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc) extern uvria_FilaBusca_13 *uvria_CXGSJobQueue_cria(uvria_FilaBusca_13 *este, int32_t total, int32_t prioridade, int32_t pilha, const char *nome);
UVRIA_JOGO(_ZN12CXGSJobQueue9InsertJobEP7CXGSJob) extern void uvria_CXGSJobQueue_InsertJob(uvria_FilaBusca_13 *este, uvria_JobHTTP *trabalho);

/* _ZN19CFESTransfersSearch6SearchEv @00260db8
*/
void uvria_CFESTransfersSearch_Search(void)
{
    uvria_CFESTransfersSearchResults_ms_eSearchType = uvria_CTransfers_ms_tSearchCriteria.tipo;
    uvria_CFELoadingDialog_Init(2, uvria_FTSstring(0x692), NULL, false);
    uvria_CFELoadingDialog_SetShutdownCallback(uvria_CFESTransfersSearch_SearchFinishedCB);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    if (uvria_CFESTransfersSearch_ms_pJobQueue) uvria_apaga(uvria_CXGSJobQueue_destroi(uvria_CFESTransfersSearch_ms_pJobQueue));
    uvria_FilaBusca_13 *fila = uvria_novo(sizeof *fila, 0, 0);
    uvria_CFESTransfersSearch_ms_pJobQueue = uvria_CXGSJobQueue_cria(fila, 0, 8, 0, NULL);
    uvria_JobHTTP *trabalho = uvria_novo(sizeof *trabalho, 0, 0);
    uvria_CXGSJob_cria(trabalho, uvria_CTransfers_StartAsyncPlayerSearch, NULL, NULL);
    uvria_CXGSJobQueue_InsertJob(uvria_CFESTransfersSearch_ms_pJobQueue, trabalho);
}
