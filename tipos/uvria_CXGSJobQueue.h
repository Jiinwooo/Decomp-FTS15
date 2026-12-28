#ifndef UVRIA_JOBS_FILA_H
#define UVRIA_JOBS_FILA_H
#include "uvria_CXGSHttpDownload.h"
typedef struct {uintptr_t capacidade; uvria_JobHTTP *primeiro; uvria_JobHTTP **insercao; void *trabalhadores; uint8_t semaforo[48 + UVRIA_PONTEIROS(4)]; uint8_t thread[52 + UVRIA_PONTEIROS(5)]; bool parar;} uvria_FilaJobs;
UVRIA_LAYOUT32(uvria_FilaJobs,semaforo,16);
UVRIA_LAYOUT32(uvria_FilaJobs,parar,116);
#endif
