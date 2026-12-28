#include "uvria_fts15_tipos.h"
/* timespec adota a largura nativa no Android; o dado é do sistema, não do arquivo FTS15. */
typedef struct {intptr_t segundos,nanos;} uvria_Instante;
UVRIA_JOGO(clock_gettime) extern int uvria_clock_gettime(int relogio,uvria_Instante *saida);

/* _ZN8CXGSTime13GetSystemTimeEv @003b6888
*/
uint32_t uvria_CXGSTime_GetSystemTime(void)
{
    uvria_Instante t; uvria_clock_gettime(0,&t);
    double ms=(double)t.segundos*1000.0+(double)t.nanos/1000000.0;
    if(ms<=0) return 0;
    return ms>=4294967295.0 ? UINT32_MAX:(uint32_t)ms;
}

/* _ZN8CXGSTime25GetSystemTimeMicroSecondsEv @003b68e0
*/
int64_t uvria_CXGSTime_GetSystemTimeMicroSeconds(void)
{
    uvria_Instante t; uvria_clock_gettime(0,&t);
    return (int64_t)t.segundos*1000000+(int64_t)t.nanos/1000;
}


