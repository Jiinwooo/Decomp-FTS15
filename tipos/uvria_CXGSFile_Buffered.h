/* Dupla de buffers com posições de leitura independentes. */
#ifndef UVRIA_CXGSFILE_BUFFERED_H
#define UVRIA_CXGSFILE_BUFFERED_H
#include "uvria_CXGSFile.h"
typedef struct { uvria_CXGSFile base; int erro; uvria_CXGSFile *origem; unsigned capacidade,alinhamento;
    uint8_t folga8[4]; int64_t inicio[2]; uint8_t *bloco[2]; uint8_t ocupado[4]; uint8_t folga9[4]; int64_t posicao,tamanho;
} uvria_CXGSFile_Buffered;
typedef struct { uvria_CXGSFile base; int erro; } uvria_OrigemBuf;
typedef struct { uvria_OrigemBuf *origem; void *destino; int64_t pedido,posicao; uvria_CXGSFile_Buffered *dono; uint8_t escrita, reservado[3];
    int64_t resultado; } uvria_RetornoBuf;
UVRIA_LAYOUT32(uvria_CXGSFile_Buffered,inicio,24);
UVRIA_LAYOUT32(uvria_CXGSFile_Buffered,posicao,56);
UVRIA_LAYOUT32(uvria_RetornoBuf,resultado,32);
#endif
