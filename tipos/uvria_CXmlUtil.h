/* Leitura e escrita de XML: os nós são só ponteiros embrulhados, passados por valor. */
#ifndef UVRIA_CXMLUTIL_H
#define UVRIA_CXMLUTIL_H
#include "uvria_fts15_tipos.h"

typedef struct { void *no; } uvria_CXGSXmlReaderNode;
typedef struct { void *documento, *no; } uvria_CXGSXmlWriterNode;
typedef struct uvria_CXGSXmlWriter uvria_CXGSXmlWriter;

typedef struct uvria_CXGSXmlReader uvria_CXGSXmlReader;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_CXGSXmlReader *);
} uvria_CXGSXmlReader_vt;
struct uvria_CXGSXmlReader {
    const uvria_CXGSXmlReader_vt *vt;
    uvria_CXGSXmlReaderNode raiz;
    void *documento, *texto;            /* nomes prováveis */
    int32_t desconhecido_10;
};
UVRIA_TAMANHO32(uvria_CXGSXmlReader, 0x14);
#endif
