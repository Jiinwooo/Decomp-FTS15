/* Fim da fila de trabalhos: espera esvaziar, acorda a thread e a encerra. */
#include "uvria_CXGSJobQueue.h"
typedef struct { uint32_t tamanho, quantos; uint8_t itens[4]; } uvria_VetorTrabalhadores_3;
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t periodo);
UVRIA_JOGO(_ZN12XGSSemaphore10SignalSemaEi) extern void uvria_XGSSemaphore_SignalSema(void *este, int quantidade);
UVRIA_JOGO(_ZN12XGSSemaphoreD2Ev) extern void *uvria_XGSSemaphore_destroi(void *este);
UVRIA_JOGO(_ZN9XGSThread11GetExitCodeEPi) extern bool uvria_XGSThread_GetExitCode_objeto(void *este, int32_t *codigo);
UVRIA_JOGO(_ZN9XGSThreadD2Ev) extern void *uvria_XGSThread_destroi(void *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

uvria_FilaJobs *uvria_CXGSJobQueue_destroi(uvria_FilaJobs *este)
{
    while (este->primeiro) uvria_XGSThread_Sleep(1);
    este->parar = true;
    uvria_XGSSemaphore_SignalSema(este->semaforo, 1);
    int32_t codigo;
    if (uvria_XGSThread_GetExitCode_objeto(este->thread, &codigo) == 0) {
        do uvria_XGSThread_Sleep(1);
        while (uvria_XGSThread_GetExitCode_objeto(este->thread, &codigo) != 1);
    }
    uvria_XGSThread_destroi(este->thread);
    uvria_XGSSemaphore_destroi(este->semaforo);
    if (este->trabalhadores) uvria_apaga_vetor(UVRIA_DONO_DE(este->trabalhadores, uvria_VetorTrabalhadores_3, itens));
    return este;
}
