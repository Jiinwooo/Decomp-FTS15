#include "uvria_CXGSMem.h"
UVRIA_JOGO(dado_00932310) extern bool uvria_memoria_automatica_ativa;
UVRIA_JOGO(dado_00932314) extern int uvria_heaps_total;
UVRIA_JOGO(dado_00932318) extern void *uvria_mem_reserva;
UVRIA_JOGO(dado_0093231c) extern void *uvria_fim_alocacoes;
UVRIA_JOGO(dado_00932344) extern uvria_HeapCfg uvria_heaps[8];
UVRIA_JOGO(dado_009322f8) extern uvria_PoolRedimensionavel uvria_pool_alocacoes;
UVRIA_JOGO(dado_006d00a4) extern int uvria_mem_reserva_atual;
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern void *uvria_CXGSMemPool_Resizing_Allocate(void *);

/* _ZN7CXGSMem10InitialiseEiPK20CXGSMem_HeapSettings @003b4528
*/
void uvria_CXGSMem_Initialise(int total,const uvria_HeapCfg *configuracoes)
{
    uvria_heaps_total=total;
    for(int i=0;i<total;i++)uvria_heaps[i]=configuracoes[i];
    uvria_mem_reserva=uvria_CXGSMemPool_Resizing_Allocate(&uvria_pool_alocacoes);
    uvria_fim_alocacoes=uvria_CXGSMemPool_Resizing_Allocate(&uvria_pool_alocacoes);
    uvria_mem_reserva_atual=-1; uvria_memoria_automatica_ativa=true;
}

/* _ZN7CXGSMem8ShutdownEv @003b45d4 */
void uvria_CXGSMem_Shutdown(void)
{
    uvria_memoria_automatica_ativa=false;
}


