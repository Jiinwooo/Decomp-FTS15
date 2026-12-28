#include "uvria_CXGSMemPool_Resizing.h"
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void libera(uvria_PaginaPool *p){ if(p->propria) uvria_CXGSMem_Free_Internal(p->memoria,0); uvria_apaga(p); }

/* _ZN20CXGSMemPool_Resizing10DeallocateEPv @0039cf84 */
void uvria_CXGSMemPool_Resizing_Deallocate(uvria_PoolRedimensionavel *este,uvria_CelulaPool *objeto)
{
    uvria_PaginaPool **anterior=&este->primeira;
    for(uvria_PaginaPool *p=*anterior;p;p=p->seguinte){
        uintptr_t pos=(uintptr_t)objeto,base=(uintptr_t)p->memoria;
        if(pos>=base && pos-base<p->passo*p->capacidade){
            objeto->seguinte=p->livre; p->livre=objeto;
            if(--p->usados==0){*anterior=p->seguinte; libera(p);} return;
        }
        anterior=&p->seguinte;
    }
}

/* _ZN20CXGSMemPool_ResizingD2Ev @003b0cac */
uvria_PoolRedimensionavel *uvria_CXGSMemPool_Resizing_destroi(uvria_PoolRedimensionavel *este)
{
    while(este->primeira){ uvria_PaginaPool *p=este->primeira; este->primeira=p->seguinte; libera(p); } return este;
}

/* Célula do tamanho usado na prova: 16 bytes nas duas ABIs. */
typedef struct {uvria_CelulaPool *seguinte;uint8_t resto[16-sizeof(void *)];} uvria_Celula16;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN7CXGSMem17Allocate_InternalE13EXGSMemHeapIDjj16EXGSMemAllocMode) extern uvria_Celula16 *uvria_CXGSMem_Allocate_Internal(int32_t heap,uint32_t bytes,uint32_t alinhamento,int32_t modo);

static uvria_CelulaPool *retira(uvria_PaginaPool *p)
{
    uvria_CelulaPool *c=p->livre;
    if(c){p->livre=c->seguinte;p->usados++;}
    return c;
}

/* _ZN20CXGSMemPool_Resizing8AllocateEv @0039d028
 * A célula é arredondada para caber e alinhar um ponteiro: 4 bytes na original.
*/
void *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolRedimensionavel *este)
{
    for(uvria_PaginaPool *p=este->primeira;p;p=p->seguinte)if(p->livre)return retira(p);
    uvria_PaginaPool *p=uvria_novo(sizeof *p,0,0);
    uint32_t alinha=(uint32_t)sizeof(void *)-1,passo=(este->configuracao[0]+alinha)&~alinha,total=este->configuracao[1];
    p->capacidade=passo;
    p->passo=total;
    p->usados=0;
    p->memoria=(uint8_t *)uvria_CXGSMem_Allocate_Internal(0,passo*total,0,0);
    p->propria=true;
    p->livre=(uvria_CelulaPool *)p->memoria;
    for(uint32_t i=0;i+1<total;i++)((uvria_CelulaPool *)(p->memoria+i*passo))->seguinte=(uvria_CelulaPool *)(p->memoria+(i+1)*passo);
    ((uvria_CelulaPool *)(p->memoria+(total-1)*passo))->seguinte=NULL;
    p->seguinte=este->primeira;
    este->primeira=p;
    return retira(p);
}
