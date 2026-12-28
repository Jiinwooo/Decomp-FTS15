/* Especialização de evento de conclusão para operações assíncronas de arquivo. */
#ifndef UVRIA_CXGSASYNCEVENT_ARQUIVO_H
#define UVRIA_CXGSASYNCEVENT_ARQUIVO_H
#include "uvria_CXGSFile.h"

typedef struct {
    uvria_CXGSFile *arquivo;
    void *buffer;
    int64_t posicao, tamanho;
    void *usuario;
    uint8_t escrita, reservado[3];
    int64_t resultado;
} uvria_TXGSFileAsyncEventData;
UVRIA_LAYOUT32(uvria_TXGSFileAsyncEventData, escrita, 0x1c);
UVRIA_LAYOUT32(uvria_TXGSFileAsyncEventData, resultado, 0x20);
UVRIA_TAMANHO32(uvria_TXGSFileAsyncEventData, 0x28);

/* sem_t da Bionic e o mutex interno mantido por XGSSemaphore. */
typedef struct {
    struct {
        uint32_t estado;
#if UINTPTR_MAX > UINT32_MAX
        uint32_t reservado[3];
#endif
    } sistema;
    void *mutex;
    int32_t valor, maximo;
    char nome[32];
} uvria_Semaforo_async;

typedef struct uvria_CXGSAsyncEvent_arquivo uvria_CXGSAsyncEvent_arquivo;
typedef void (*uvria_AvisoArquivo)(uvria_CXGSAsyncEvent_arquivo *, const uvria_TXGSFileAsyncEventData *, void *);
typedef struct uvria_NoAvisoArquivo {
    uvria_AvisoArquivo chamar;
    void *usuario;
    struct uvria_NoAvisoArquivo *proximo;
} uvria_NoAvisoArquivo;
typedef struct {
    void *blocos;
    uint32_t bytes_elemento, por_bloco;
    uint8_t opcao;
} uvria_PoolAvisoArquivo;
struct uvria_CXGSAsyncEvent_arquivo {
    uint8_t concluido, retira_avisos, chama_sob_mutex;
    int32_t tipo;
    uvria_Semaforo_async semaforo;
    uvria_NoAvisoArquivo *avisos;
    uint8_t folga[4];
    uvria_TXGSFileAsyncEventData dados;
    volatile uint32_t esperas;
    uint8_t folga_do_fim[4];
};
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_arquivo, semaforo, 8);
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_arquivo, avisos, 0x38);
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_arquivo, dados, 0x40);
UVRIA_LAYOUT32(uvria_CXGSAsyncEvent_arquivo, esperas, 0x68);
UVRIA_TAMANHO32(uvria_NoAvisoArquivo, 12);
UVRIA_TAMANHO32(uvria_PoolAvisoArquivo, 16);
#endif
