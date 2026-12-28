#ifndef UVRIA_FILA_ASYNC_H
#define UVRIA_FILA_ASYNC_H
#include "uvria_CXGSFile.h"
typedef struct { uvria_CXGSFile *arquivo; void *dados; int64_t posicao,bytes; void *contexto; bool escrita; int64_t resultado; void *evento,*seguinte; } uvria_OpArquivo;
typedef struct { uvria_FilaArquivo base; int thread; uvria_OpArquivo *inicio,*fim; bool parar; uint8_t reserva[3]; _Alignas(void *) uint8_t semaforo[UINTPTR_MAX==UINT32_MAX?48:64]; } uvria_AsyncQueue;
UVRIA_LAYOUT32(uvria_AsyncQueue,semaforo,20);
UVRIA_LAYOUT32(uvria_OpArquivo,resultado,32);
#endif
