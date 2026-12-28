/* Relógio de quadro do motor, com preservação da aritmética legada. */
#include "uvria_fts15_tipos.h"
typedef struct {
#if UINTPTR_MAX==UINT32_MAX
    int32_t segundos,nanos;
#else
    int64_t segundos,nanos;
#endif
} uvria_TempoQuadro_2;
UVRIA_JOGO(clock_gettime) extern int uvria_clock_gettime(int,uvria_TempoQuadro_2 *tempo);
UVRIA_JOGO(dado_00932490) extern uint64_t uvria_tempo_anterior;
UVRIA_JOGO(_ZN8CXGSTime14s_uFrameNumberE) extern uint32_t uvria_CXGSTime_s_uFrameNumber;
UVRIA_JOGO(_ZN8CXGSTime15s_uUnscaledTimeE) extern uint64_t uvria_tempo_bruto;
UVRIA_JOGO(_ZN8CXGSTime13s_uScaledTimeE) extern uint64_t uvria_CXGSTime_s_uScaledTime;
UVRIA_JOGO(_ZN8CXGSTime20s_uUnscaledTimeSliceE) extern uint64_t uvria_fatia_bruta;
UVRIA_JOGO(_ZN8CXGSTime18s_uScaledTimeSliceE) extern uint64_t uvria_fatia_escalada;
UVRIA_JOGO(_ZN8CXGSTime20s_fUnscaledTimeSliceE) extern float uvria_segundos_brutos;
UVRIA_JOGO(_ZN8CXGSTime18s_fScaledTimeSliceE) extern float uvria_segundos_escalados;

/* _ZN8CXGSTime12UpdateTimersEv @003b6390
 * Defeito original: ignora segundos, multiplica ns em 32 bits e
 * estende o sinal do resultado; a diferença é sem sinal e limitada.
 * Os dois mutantes de 0.2 para 0.7f são equivalentes: delta já está
 * limitado a 200000, portanto segundos nunca ultrapassa 0.2f.
*/
void uvria_CXGSTime_UpdateTimers(void)
{
    uvria_TempoQuadro_2 tempo;
    uvria_clock_gettime(1,&tempo);
    uint32_t quadro=uvria_CXGSTime_s_uFrameNumber;
    uint64_t agora=(uint64_t)(int64_t)(int32_t)((uint32_t)tempo.nanos*1000u);
    uint64_t delta=quadro?agora-uvria_tempo_anterior:0;
    if(delta>200000u)delta=200000u;
    uvria_tempo_anterior=agora;
    uvria_tempo_bruto+=delta;
    uvria_fatia_bruta=delta;
    float segundos=(float)((double)delta/1000000.0);
    uvria_segundos_brutos=segundos;
    uvria_segundos_escalados=segundos>0.2f?0.2f:segundos;
    uvria_CXGSTime_s_uScaledTime+=delta;
    uvria_fatia_escalada=delta;
    uvria_CXGSTime_s_uFrameNumber=quadro+1;
}
