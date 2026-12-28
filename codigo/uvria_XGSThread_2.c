/* Gerência dos registros de thread e mutex do motor. Testes emulados
 * interceptam pthread/usleep; nenhum thread real é criado ou encerrado. */
#include "uvria_fts15_tipos.h"
typedef struct {
#if UINTPTR_MAX == UINT32_MAX
    int32_t reservado[1];
#else
    int32_t reservado[10];
#endif
} uvria_PthreadMutex_2;
typedef struct {int32_t valor;} uvria_PthreadMutexAttr_2;
typedef struct {
    uvria_PthreadMutex_2 mutex;
    int32_t proximo;
    char nome[32];
} uvria_MutexThread_2;
typedef struct {
    void *handle;
    int (*funcao)(void *);
    void *contexto;
    int32_t proximo;
    void *resultado;
    bool juntou;
    char nome[32];
    uint8_t desconhecido_35[3];
} uvria_RegistroThread_2;
typedef struct {
    bool pronto;
    uint8_t desconhecido_1[3];
    int32_t livre_thread;
    uvria_PthreadMutex_2 mutex;
    int32_t livre_mutex;
    uvria_PthreadMutexAttr_2 attr;
    uvria_MutexThread_2 mutexes[64];
} uvria_EstadoThread_2;
typedef struct {
    uint32_t flags;
#if UINTPTR_MAX != UINT32_MAX
    uint32_t folga;
#endif
    void *base;
#if UINTPTR_MAX == UINT32_MAX
    uint32_t tamanho,guarda;
#else
    uint64_t tamanho,guarda;
#endif
    int32_t politica,prioridade;
#if UINTPTR_MAX == UINT64_MAX
    uint8_t reservado[16];
#endif
} uvria_PthreadAttr_2;
UVRIA_TAMANHO32(uvria_MutexThread_2,0x28);
UVRIA_TAMANHO32(uvria_RegistroThread_2,0x38);
UVRIA_LAYOUT32(uvria_RegistroThread_2,proximo,0xc);
UVRIA_LAYOUT32(uvria_RegistroThread_2,juntou,0x14);
UVRIA_LAYOUT32(uvria_EstadoThread_2,mutexes,0x14);
UVRIA_TAMANHO32(uvria_PthreadAttr_2,0x18);

UVRIA_JOGO(dado_009329e0) extern uvria_EstadoThread_2 uvria_estado_threads;
UVRIA_JOGO(dado_00933400) extern uvria_RegistroThread_2 uvria_registros_threads[64];
UVRIA_JOGO(XGSThread_tInvalidThread) extern int uvria_XGSThread_tInvalidThread;
UVRIA_JOGO(XGSThread_tInvalidMutex) extern int uvria_XGSThread_tInvalidMutex;
UVRIA_JOGO(usleep) extern int uvria_usleep(uint32_t);
UVRIA_JOGO(pthread_mutex_lock) extern int uvria_pthread_mutex_lock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_unlock) extern int uvria_pthread_mutex_unlock(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_destroy) extern int uvria_pthread_mutex_destroy(uvria_PthreadMutex_2 *);
UVRIA_JOGO(pthread_mutex_init) extern int uvria_pthread_mutex_init(uvria_PthreadMutex_2 *,const uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_init) extern int uvria_pthread_mutexattr_init(uvria_PthreadMutexAttr_2 *);
UVRIA_JOGO(pthread_mutexattr_settype) extern int uvria_pthread_mutexattr_settype(uvria_PthreadMutexAttr_2 *,int);
UVRIA_JOGO(pthread_self) extern void *uvria_pthread_self(void);
UVRIA_JOGO(pthread_detach) extern int uvria_pthread_detach(void *);
UVRIA_JOGO(pthread_join) extern int uvria_pthread_join(void *,void **);
UVRIA_JOGO(pthread_attr_init) extern int uvria_pthread_attr_init(uvria_PthreadAttr_2 *);
UVRIA_JOGO(pthread_attr_setstacksize) extern int uvria_pthread_attr_setstacksize(uvria_PthreadAttr_2 *,uint32_t);
/* O attr é opaco para o motor. O pthread recebe o mesmo objeto nativo
 * inicializado pelas duas chamadas anteriores; não interpreta seu conteúdo em C. */
UVRIA_JOGO(pthread_create) extern int uvria_pthread_create(void **,const void *atributos,void *(*)(void *),void *);
UVRIA_JOGO(func_003c37e8) extern void *uvria_XGSThread_entrada(void *);

static void inicializa_threads(void)
{
    if(uvria_estado_threads.pronto)return;
    memset(uvria_estado_threads.mutexes,0,sizeof uvria_estado_threads.mutexes);
    for(int i=0;i<64;i++)uvria_estado_threads.mutexes[i].proximo=i==63?-1:i+1;
    uvria_estado_threads.livre_mutex=0;
    memset(uvria_registros_threads,0,sizeof uvria_registros_threads);
    for(int i=0;i<64;i++)uvria_registros_threads[i].proximo=i==63?-1:i+1;
    uvria_estado_threads.livre_thread=0;
    uvria_pthread_mutexattr_init(&uvria_estado_threads.attr);
    uvria_pthread_mutexattr_settype(&uvria_estado_threads.attr,1);
    uvria_estado_threads.pronto=true;
}

/* _Z15XGSThread_Sleepi @003c39bc
*/
void uvria_XGSThread_Sleep(int ms)
{
    uvria_usleep(ms?(uint32_t)ms*1000u:50u);
}

/* _Z21XGSThread_UnlockMutexi @003c3d20
*/
void uvria_XGSThread_UnlockMutex(int id)
{
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutexes[id].mutex);
}

/* _Z19XGSThread_LockMutexi @003c3cac
*/
bool uvria_XGSThread_LockMutex(int id)
{
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutexes[id].mutex);
    return true;
}

/* _Z21XGSThread_DeleteMutexi @003c3c58
*/
void uvria_XGSThread_DeleteMutex(int id)
{
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutex);
    uvria_MutexThread_2 *m=&uvria_estado_threads.mutexes[id];
    m->proximo=uvria_estado_threads.livre_mutex;
    uvria_estado_threads.livre_mutex=id;
    uvria_pthread_mutex_destroy(&m->mutex);
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutex);
}

/* _Z26XGSThread_GetCurrentThreadv @003c3810
 * Limite derivado do tamanho real do vetor para não ler um 65º registro.
 * No ensaio com limite literal, o mutante 65 não mudou a resposta do
 * fixture zerado além do objeto, porém seria leitura fora do vetor.
 * Prova complementar Clang/ASan com tabela vazia e pthread_self dublê:
 * base termina 0; mutante +1 elemento reprova global-buffer-overflow.
 * A prova ARM32/ARM64 cobre tanto encontrar quanto não encontrar o handle.
*/
int uvria_XGSThread_GetCurrentThread(void)
{
    void *atual=uvria_pthread_self();
    for(size_t i=0;i<sizeof uvria_registros_threads/sizeof *uvria_registros_threads;i++){
        uvria_RegistroThread_2 *r=&uvria_registros_threads[i];
        if(r->proximo==-2&&r->handle==atual)return (int)i;
    }
    return -1;
}

/* _Z22XGSThread_DeleteThreadi @003c3880
 * Defeito original: pthread_detach recebe o índice, não o handle nativo.
*/
void uvria_XGSThread_DeleteThread(int id)
{
    uvria_RegistroThread_2 *r=&uvria_registros_threads[id];
    if(!r->juntou)uvria_pthread_detach((void *)(uintptr_t)(uint32_t)id);
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutex);
    int32_t antigo=uvria_estado_threads.livre_thread;
    uvria_estado_threads.livre_thread=id;r->proximo=antigo;
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutex);
}

/* _Z21XGSThread_GetExitCodeiPi @003c390c
 * O código inteiro legado é a palavra baixa do retorno de pthread_join.
*/
bool uvria_XGSThread_GetExitCode(int id,int *codigo)
{
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutex);
    uvria_RegistroThread_2 *r=&uvria_registros_threads[id];
    if(!r->juntou){
        r->juntou=true;uvria_pthread_join(r->handle,&r->resultado);
    }
    *codigo=(int32_t)(uintptr_t)r->resultado;
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutex);
    return true;
}

/* _Z21XGSThread_CreateMutexbPKc @003c3a90
*/
int uvria_XGSThread_CreateMutex(bool bloqueado,const char *nome)
{
    inicializa_threads();
    if(uvria_estado_threads.livre_mutex==-1)return uvria_XGSThread_tInvalidMutex;
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutex);
    int id=uvria_estado_threads.livre_mutex;
    uvria_MutexThread_2 *m=&uvria_estado_threads.mutexes[id];
    uvria_estado_threads.livre_mutex=m->proximo;
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutex);
    uvria_pthread_mutex_init(&m->mutex,&uvria_estado_threads.attr);
    m->proximo=-2;
    if(nome)strncpy(m->nome,nome,32);else m->nome[0]=0;
    if(bloqueado)uvria_pthread_mutex_lock(&m->mutex);
    return id;
}

/* _Z22XGSThread_CreateThreadPFiPvES_iiPKc @003c35b4
 * Defeito original: a prioridade é ignorada e o registro não é devolvido
 * à lista livre se pthread_create falhar.
*/
int uvria_XGSThread_CreateThread(int (*funcao)(void *),void *contexto,int prioridade,int tamanho,const char *nome)
{
    (void)prioridade;
    inicializa_threads();
    if(uvria_estado_threads.livre_thread==-1)return uvria_XGSThread_tInvalidThread;
    uvria_pthread_mutex_lock(&uvria_estado_threads.mutex);
    int id=uvria_estado_threads.livre_thread;
    uvria_RegistroThread_2 *r=&uvria_registros_threads[id];
    uvria_estado_threads.livre_thread=r->proximo;
    uvria_pthread_mutex_unlock(&uvria_estado_threads.mutex);
    uvria_PthreadAttr_2 attr;
    uvria_pthread_attr_init(&attr);
    uvria_pthread_attr_setstacksize(&attr,tamanho?(uint32_t)tamanho:0x20000);
    r->proximo=-2;r->juntou=false;
    if(nome)strncpy(r->nome,nome,32);else r->nome[0]=0;
    r->funcao=funcao;r->contexto=contexto;
    return uvria_pthread_create(&r->handle,&attr,uvria_XGSThread_entrada,r)==0?id:uvria_XGSThread_tInvalidThread;
}

/* O objeto C++ mantém seu próprio registro, distinto do vetor usado
 * pelas funções livres. O handle e o resultado de join são nativos. */
typedef struct {
    void *handle;
    int (*funcao)(void *);
    void *contexto;
    bool juntou;
    uint8_t desconhecido_d[3];
    void *resultado;
    char nome[32];
} uvria_ThreadObjeto_2;
UVRIA_LAYOUT32(uvria_ThreadObjeto_2,juntou,0xc);
UVRIA_LAYOUT32(uvria_ThreadObjeto_2,resultado,0x10);
UVRIA_TAMANHO32(uvria_ThreadObjeto_2,0x34);
UVRIA_JOGO(_ZN9XGSThread13ThreadWrapperEPv) extern void *uvria_XGSThread_ThreadWrapper(void *);

/* _ZN9XGSThread11SleepThreadEi @003c3588
*/
void uvria_XGSThread_SleepThread(int ms)
{
    uvria_usleep(ms?(uint32_t)ms*1000u:50u);
}
/* _ZN9XGSThreadD2Ev @003c34fc */
uvria_ThreadObjeto_2 *uvria_XGSThread_destroi(uvria_ThreadObjeto_2 *este)
{
    if(!este->juntou)uvria_pthread_detach(este->handle);
    return este;
}
/* _ZN9XGSThread11GetExitCodeEPi @003c3540
 * A API entrega código inteiro, não endereço: palavra baixa do join.
*/
bool uvria_XGSThread_GetExitCode_objeto(uvria_ThreadObjeto_2 *este,int *codigo)
{
    if(!este->juntou){este->juntou=true;uvria_pthread_join(este->handle,&este->resultado);}
    *codigo=(int32_t)(uintptr_t)este->resultado;
    return true;
}
/* _ZN9XGSThreadC1EPFiPvES0_iiPKc @003c3440
*/
uvria_ThreadObjeto_2 *uvria_XGSThread_cria(uvria_ThreadObjeto_2 *este,int (*funcao)(void *),void *contexto,int prioridade,int tamanho,const char *nome)
{
    (void)prioridade;
    uvria_PthreadAttr_2 attr;
    uvria_pthread_attr_init(&attr);
    uvria_pthread_attr_setstacksize(&attr,tamanho?(uint32_t)tamanho:0x20000);
    este->juntou=false;
    if(nome)strncpy(este->nome,nome,sizeof este->nome);else este->nome[0]=0;
    este->funcao=funcao;este->contexto=contexto;
    uvria_pthread_create(&este->handle,&attr,uvria_XGSThread_ThreadWrapper,este);
    return este;
}
