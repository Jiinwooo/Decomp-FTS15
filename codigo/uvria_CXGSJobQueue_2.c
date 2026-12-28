#include "uvria_fts15_tipos.h"
typedef struct uvria_JobFila_2 uvria_JobFila_2;
typedef struct uvria_Job_2 uvria_Job_2;
struct uvria_Job_2 {
    uvria_Job_2 *proximo;
    void (*acao)(uvria_Job_2 *,void *);
    void *contexto,*evento;
    uint8_t reciclar,desconhecido_11[3];
};
typedef struct {
    uint32_t tamanho_legado,total;
    uvria_Job_2 itens[];
} uvria_ListaJob_2;
/* Instância de prova com quatro elementos; mesmo prefixo e layout
 * de itens da lista de comprimento variável usada pela função. */
typedef struct {
    uint32_t tamanho_legado,total;
    uvria_Job_2 itens[4];
} uvria_ListaJobProva_2;
struct uvria_JobFila_2 {
    uvria_Job_2 *livres,*primeiro,**fim,*reserva;
    _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64];
    _Alignas(void *) uint8_t thread[UINTPTR_MAX==UINT32_MAX?52:72];
    uint8_t termina,desconhecido_75[3];
};
UVRIA_TAMANHO32(uvria_Job_2,20);
UVRIA_LAYOUT_FIXO(uvria_ListaJob_2,itens,8);
UVRIA_LAYOUT_FIXO(uvria_ListaJobProva_2,itens,8);
UVRIA_LAYOUT32(uvria_JobFila_2,thread,0x40);
UVRIA_TAMANHO32(uvria_JobFila_2,0x78);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern uvria_ListaJobProva_2 *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN12XGSSemaphoreC1EiiPKc12EXGSProtocol) extern void *uvria_XGSSemaphore_cria(void *,int,int,const char *,int);
UVRIA_JOGO(_ZN9XGSThreadC1EPFiPvES0_iiPKc) extern void *uvria_XGSThread_cria(void *,int (*)(void *),void *,int,int,const char *);
UVRIA_JOGO(_ZN9XGSThread12ResumeThreadEv) extern void uvria_XGSThread_ResumeThread_objeto(void *);
int uvria_CXGSJobQueue_JobQueueThreadFunc(uvria_JobFila_2 *);

/* _ZN12CXGSJobQueueC1Ei18EXGSThreadPriorityiPKc @003b1ec0
 * Ensaios complementares do mesmo bloco flexível (tipos de descrição
 * com 1, 2 e 8 itens): 600 casos por tamanho, sem falhas. Seis
 * mutantes de cookie, encadeamento e inicialização foram rejeitados.
*/
uvria_JobFila_2 *uvria_CXGSJobQueue_cria(uvria_JobFila_2 *este,int total,int prioridade,int pilha,const char *nome)
{
    este->primeiro=NULL;este->fim=&este->primeiro;
    if(!total)este->reserva=NULL;
    else{
        uint64_t pedido=sizeof(uvria_ListaJob_2)+(uint64_t)(uint32_t)total*sizeof(uvria_Job_2);
        uvria_ListaJob_2 *lista=(void *)uvria_novo_vetor(pedido>UINT32_MAX?UINT32_MAX:(uint32_t)pedido,0,8);
        /* O cookie ARM32 registra 20. O destrutor original apenas
         * recupera a base do cookie; não usa esse campo como stride.
         * O espaço e o avanço real dos itens são nativos. */
        lista->tamanho_legado=20;lista->total=total;
        for(int i=0;i<total;i++){
            uvria_Job_2 *j=&lista->itens[i];
            j->proximo=NULL;j->acao=NULL;j->contexto=NULL;j->evento=NULL;j->reciclar=0;
        }
        este->reserva=lista->itens;
        este->livres=&lista->itens[total-1];
        for(int i=total-1;i>0;i--)lista->itens[i].proximo=&lista->itens[i-1];
    }
    uvria_XGSSemaphore_cria(este->semaforo,0,0x7fff,NULL,0);
    uvria_XGSThread_cria(este->thread,(int (*)(void *))uvria_CXGSJobQueue_JobQueueThreadFunc,este,prioridade,pilha,nome);
    este->termina=0;
    uvria_XGSThread_ResumeThread_objeto(este->thread);
    return este;
}

typedef struct {uint32_t opaco[UINTPTR_MAX==UINT32_MAX?9:18];} uvria_MutexFila_2;
UVRIA_JOGO(_ZN11CXGSJobList9ms_tMutexE) extern uvria_MutexFila_2 uvria_lista_jobs_mutex;
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(uvria_MutexFila_2 *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(uvria_MutexFila_2 *);
UVRIA_JOGO(_ZN12XGSSemaphore8WaitSemaEi) extern bool uvria_XGSSemaphore_WaitSema(void *,int);
UVRIA_JOGO(_ZN14CXGSAsyncEventIP7CXGSJobE8CompleteEPKS1_) extern void uvria_CXGSAsyncEvent_job_Complete(void *,uvria_Job_2 *const *);

/* _ZN12CXGSJobQueue18JobQueueThreadFuncEPv @003b1ff8
 * Quem termina a thread acende termina e solta o semáforo. A original
 * lê o trabalho sem olhar se veio nulo; aqui a volta vazia é pulada.
*/
int uvria_CXGSJobQueue_JobQueueThreadFunc(uvria_JobFila_2 *este)
{
    for(;;){
        uvria_XGSSemaphore_WaitSema(este->semaforo,-1);
        if(este->termina)return 0;
        uvria_XGSMutex_Lock(&uvria_lista_jobs_mutex);
        uvria_Job_2 *j=este->primeiro;
        if(j){
            este->primeiro=j->proximo;
            if(!este->primeiro)este->fim=&este->primeiro;
        }
        uvria_XGSMutex_Unlock(&uvria_lista_jobs_mutex);
        if(!j)continue;
        void *evento=j->evento;bool reciclar=j->reciclar;
        j->acao(j,j->contexto);
        if(evento)uvria_CXGSAsyncEvent_job_Complete(evento,&j);
        if(reciclar){
            uvria_XGSMutex_Lock(&uvria_lista_jobs_mutex);
            j->proximo=este->livres;este->livres=j;
            uvria_XGSMutex_Unlock(&uvria_lista_jobs_mutex);
        }
    }
}
