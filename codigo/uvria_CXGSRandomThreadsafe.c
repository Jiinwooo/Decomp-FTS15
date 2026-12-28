#include "uvria_CXGSRandomNumberGenerator.h"
UVRIA_JOGO(_ZN20CXGSRandomThreadsafe23s_pDefaultThreadsafeRNGE) extern uvria_SorteioJogo *uvria_sorteio_threads;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6ReloadEv) extern void uvria_CXGSRandomNumberGenerator_Reload(uvria_SorteioJogo *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN20CXGSRandomThreadsafe10InitialiseEj @003b62cc
*/
void uvria_CXGSRandomThreadsafe_Initialise(uint32_t semente)
{
    uvria_SorteioJogo *j=uvria_novo(sizeof *j,0,0); j->estado[0]=semente;
    for(uint32_t i=1;i<624;i++){semente=1812433253u*(semente^(semente>>30))+i; j->estado[i]=semente;}
    uvria_CXGSRandomNumberGenerator_Reload(j); uvria_sorteio_threads=j;
}

/* _ZN20CXGSRandomThreadsafe8ShutdownEv @003b6348 */
void uvria_CXGSRandomThreadsafe_Shutdown(void)
{
    if(uvria_sorteio_threads) uvria_apaga(uvria_sorteio_threads); uvria_sorteio_threads=NULL;
}


