/* Dados próprios ou emprestados da área de transferência. */
#ifndef UVRIA_CXGSCLIPBOARDDATA_H
#define UVRIA_CXGSCLIPBOARDDATA_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CXGSClipboardData uvria_CXGSClipboardData;
typedef struct { uvria_CXGSClipboardData *(*destroi)(uvria_CXGSClipboardData *); void (*apaga)(uvria_CXGSClipboardData *); } uvria_ClipboardVT;
struct uvria_CXGSClipboardData { const uvria_ClipboardVT *vt; void *dados; unsigned tamanho; bool emprestado; };
UVRIA_LAYOUT32(uvria_CXGSClipboardData,emprestado,12);
#endif
