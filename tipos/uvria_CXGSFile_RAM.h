/* Tipos de CXGSFile_RAM (FTS15). */
#ifndef UVRIA_CXGSFILE_RAM_H
#define UVRIA_CXGSFILE_RAM_H
#include "uvria_fts15_tipos.h"

typedef struct {
    const void *vt;
    int32_t erro;
    int64_t posicao;
    void *memoria;
    uint8_t desconhecido_14[0x25 - 0x14];
    uint8_t fechado;
    int64_t tamanho;            /* também é o começo dos atributos do arquivo */
} uvria_CXGSFile_RAM;
UVRIA_LAYOUT32(uvria_CXGSFile_RAM, fechado, 0x25);
UVRIA_LAYOUT32(uvria_CXGSFile_RAM, tamanho, 0x28);
#endif
