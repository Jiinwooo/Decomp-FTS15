/* Estado da transferência e contexto recebido pelo trabalho assíncrono. */
#ifndef UVRIA_CXGSHTTPDOWNLOAD_H
#define UVRIA_CXGSHTTPDOWNLOAD_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CXGSHttpDownload uvria_CXGSHttpDownload;
typedef struct {
    uvria_CXGSHttpDownload *(*destroi)(uvria_CXGSHttpDownload *);
    void (*destroi_e_apaga)(uvria_CXGSHttpDownload *);
} uvria_CXGSHttpDownload_vt;
typedef struct uvria_JobHTTP uvria_JobHTTP;
struct uvria_JobHTTP {
    void *fila; void (*acao)(uvria_JobHTTP *,void *); void *dados,*evento; uint8_t estado,desconhecido_11[3];
};
typedef struct { uint8_t opaco[36 + UVRIA_PONTEIROS(9)]; } uvria_MutexHTTP;
typedef struct { uvria_CXGSHttpDownload *download; char *url; } uvria_ContextoHTTP;
struct uvria_CXGSHttpDownload {
    const uvria_CXGSHttpDownload_vt *vt; char data_servidor[48]; int progresso;
    double total_down,recebidos,total_up,enviados; uint8_t desconhecido_58[1024];
    uint8_t cancelado,terminado,opcao,desconhecido_45b; uvria_ContextoHTTP contexto;
    uint8_t desconhecido_464[16]; uint16_t total_campos; uint8_t desconhecido_476[2];
    void *campos; uint8_t desconhecido_47c[4]; void *auxiliar; uint8_t desconhecido_484[4];
    void *fila; uvria_MutexHTTP mutex; void *dados; int bytes;
};
UVRIA_TAMANHO32(uvria_JobHTTP,20);
UVRIA_LAYOUT32(uvria_CXGSHttpDownload,cancelado,0x458);
UVRIA_LAYOUT32(uvria_CXGSHttpDownload,mutex,0x48c);
UVRIA_LAYOUT32(uvria_CXGSHttpDownload,bytes,0x4b4);
#endif

