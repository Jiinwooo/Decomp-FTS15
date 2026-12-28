/* Especialização do evento: a carga é um ponteiro para o trabalho concluído. */
#ifndef UVRIA_CXGSASYNCEVENT_JOB_H
#define UVRIA_CXGSASYNCEVENT_JOB_H
#include "uvria_CXGSAsyncEvent_arquivo.h"
typedef struct uvria_CXGSJob uvria_CXGSJob;
typedef uvria_CXGSJob *uvria_PtrJob;
typedef struct uvria_CXGSAsyncEvent_job uvria_CXGSAsyncEvent_job;
typedef struct uvria_NoAvisoJob {
    void (*chamar)(uvria_CXGSAsyncEvent_job *, const uvria_PtrJob *, void *);
    void *usuario;
    struct uvria_NoAvisoJob *proximo;
} uvria_NoAvisoJob;
struct uvria_CXGSAsyncEvent_job {
    uint8_t concluido, retira_avisos, chama_sob_mutex;
    int32_t tipo;
    uvria_Semaforo_async semaforo;
    uvria_NoAvisoJob *avisos;
    uvria_PtrJob dados;
    volatile uint32_t esperas;
};
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_job, avisos, 0x38);
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_job, dados, 0x3c);
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_job, esperas, 0x40);
#endif
