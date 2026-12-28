/* Sequência do gerador de jogo; não é uma fonte de aleatoriedade para segurança. */
#include "uvria_CXGSRandomNumberGenerator.h"
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator6ReloadEv) extern void uvria_CXGSRandomNumberGenerator_Reload(uvria_SorteioJogo *);
static uint32_t proxima(uvria_SorteioJogo *este){
    if(este->cursor==&este->estado[623]) uvria_CXGSRandomNumberGenerator_Reload(este);
    uint32_t x=*este->cursor++;
    x^=x>>11; x^=(x<<7)&0x9d2c5680u; x^=(x<<15)&0xefc60000u; return x^(x>>18);
}

/* _ZN25CXGSRandomNumberGenerator4SeedEj @003b56bc */
void uvria_CXGSRandomNumberGenerator_Seed(uvria_SorteioJogo *este,uint32_t semente)
{
    este->estado[0]=semente;
    for(unsigned i=1;i<624;i++){ semente=1812433253u*(semente^(semente>>30))+i; este->estado[i]=semente; }
    uvria_CXGSRandomNumberGenerator_Reload(este);
}
/* _ZN25CXGSRandomNumberGenerator6GetIntEv @003b5704 : cursor na última palavra provado em fixture dirigida; ver dúvidas da conta. */
uint32_t uvria_CXGSRandomNumberGenerator_GetInt(uvria_SorteioJogo *este){ return proxima(este); }
/* _ZN25CXGSRandomNumberGenerator6GetIntEii @003b57c4 : cursor na última palavra provado em fixture dirigida; ver dúvidas da conta.
*/
int uvria_CXGSRandomNumberGenerator_GetInt_intervalo(uvria_SorteioJogo *este,int minimo,int maximo){
    uint32_t faixa=(uint32_t)maximo-(uint32_t)minimo+1u;
    return (int)((uint32_t)minimo+proxima(este)%faixa);
}
/* _ZN25CXGSRandomNumberGenerator8GetFloatEff @003b59f4 : cursor na última palavra provado em fixture dirigida; ver dúvidas da conta. */
float uvria_CXGSRandomNumberGenerator_GetFloat(uvria_SorteioJogo *este,float minimo,float maximo){
    float unidade=(float)proxima(este)*0x1p-32f; return minimo+(maximo-minimo)*unidade;
}

