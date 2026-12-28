#include "uvria_fts15_tipos.h"
typedef struct uvria_NoMem_2 uvria_NoMem_2;
struct uvria_NoMem_2 {
    uvria_NoMem_2 *esq,*dir,*pai;
    void *endereco;
    int32_t cor,tipo;
    uint32_t tamanho;
};
typedef struct {uvria_NoMem_2 *esq,*dir,*pai;void *endereco;int32_t cor;} uvria_SentMem_2;
UVRIA_TAMANHO32(uvria_NoMem_2,28);
UVRIA_TAMANHO32(uvria_SentMem_2,20);
UVRIA_JOGO(dado_009322e0) extern uvria_NoMem_2 *uvria_mem_raiz;
UVRIA_JOGO(dado_009322e4) extern uvria_SentMem_2 uvria_mem_sentinela;
UVRIA_JOGO(dado_00932310) extern uint8_t uvria_memoria_automatica_ativa;
UVRIA_JOGO(dado_00932320) extern uint8_t uvria_mem_mutex[UINTPTR_MAX==UINT32_MAX?36:72];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern bool uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern void *uvria_CXGSMem_Allocate_Internal(int,uint32_t,uint32_t,int modo);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int modo);
UVRIA_JOGO(_ZN14CXGSMemPrivate22Platform_SystemReallocEPvjR10EAllocType) extern void *uvria_CXGSMemPrivate_Platform_SystemRealloc(void *,uint32_t,int *);
/* _ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj @003b5474
 * A original não prepara o último argumento modo de Allocate/Free;
 * ARM dos dois alocadores confirma que esse modo não é lido.
 * Provas complementares: bloco de 64 bytes com alias do endereço
 * registrado (800 casos), raiz sentinela (800) e encontro no filho
 * direito (600). A união com a prova geral cobre todas as instruções.
 * Mutantes de mínimo da cópia, cópia omitida, Free e filhos trocados
 * foram rejeitados.
*/
void *uvria_CXGSMem_Reallocate_Internal(void *memoria,int heap,uint32_t tamanho)
{
    if(!memoria)return uvria_CXGSMem_Allocate_Internal(heap,tamanho,0,0);
    if(!tamanho){uvria_CXGSMem_Free_Internal(memoria,0);return NULL;}
    if(uvria_memoria_automatica_ativa){
        uvria_XGSMutex_Lock(uvria_mem_mutex);
        uvria_NoMem_2 *no=uvria_mem_raiz;
        while((void *)no!=(void *)&uvria_mem_sentinela){
            if(no->endereco==memoria){
                uvria_XGSMutex_Unlock(uvria_mem_mutex);
                if(no){
                    uint32_t n=no->tamanho;
                    void *destino=uvria_CXGSMem_Allocate_Internal(heap,tamanho,0,0);
                    memcpy(destino,memoria,n<tamanho?n:tamanho);
                    uvria_CXGSMem_Free_Internal(memoria,0);
                    return destino;
                }
                int tipo=0;
                return uvria_CXGSMemPrivate_Platform_SystemRealloc(memoria,tamanho,&tipo);
            }
            /* A árvore é ordenada numericamente pelo endereço registrado. */
            no=(uintptr_t)no->endereco<(uintptr_t)memoria?no->dir:no->esq;
        }
        uvria_XGSMutex_Unlock(uvria_mem_mutex);
    }
    int tipo=0;
    return uvria_CXGSMemPrivate_Platform_SystemRealloc(memoria,tamanho,&tipo);
}
