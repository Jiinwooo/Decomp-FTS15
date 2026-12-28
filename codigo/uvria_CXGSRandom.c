#include "uvria_CXGSRandomNumberGenerator.h"
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_SorteioJogo *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6ReloadEv) extern void uvria_CXGSRandomNumberGenerator_Reload(uvria_SorteioJogo *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN10CXGSRandom10InitialiseEj @003b6208
*/
void uvria_CXGSRandom_Initialise(uint32_t semente)
{
    uvria_SorteioJogo *j=uvria_novo(sizeof *j,0,0); j->estado[0]=semente;
    for(uint32_t i=1;i<624;i++){semente=1812433253u*(semente^(semente>>30))+i; j->estado[i]=semente;}
    uvria_CXGSRandomNumberGenerator_Reload(j); uvria_CXGSRandom_s_pDefaultRNG=j;
}

/* _ZN10CXGSRandom8ShutdownEv @003b6284 */
void uvria_CXGSRandom_Shutdown(void)
{
    if(uvria_CXGSRandom_s_pDefaultRNG) uvria_apaga(uvria_CXGSRandom_s_pDefaultRNG); uvria_CXGSRandom_s_pDefaultRNG=NULL;
}


