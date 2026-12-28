/* Aplicação: tabela de eventos e estado do laço principal. */
#ifndef UVRIA_CPROJECTAPP_H
#define UVRIA_CPROJECTAPP_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CProjectApp uvria_CProjectApp;
typedef struct {
    uvria_CProjectApp *(*destroi)(uvria_CProjectApp *); void (*apaga)(uvria_CProjectApp *);
    void (*inicio)(uvria_CProjectApp *,unsigned); void (*fim)(uvria_CProjectApp *); void (*processa)(uvria_CProjectApp *);
    int (*mensagens)(uvria_CProjectApp *);
} uvria_AppVT;
struct uvria_CProjectApp { const uvria_AppVT *vt; bool iniciada; };
UVRIA_LAYOUT32(uvria_CProjectApp,iniciada,4);
#endif
