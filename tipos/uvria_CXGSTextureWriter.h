/* Interface de escrita de pixels e liberação da textura resultante. */
#ifndef UVRIA_CXGSTEXTUREWRITER_H
#define UVRIA_CXGSTEXTUREWRITER_H
#include "uvria_CXGSTexture.h"
typedef struct uvria_EscritorTextura uvria_EscritorTextura;
typedef struct { uvria_EscritorTextura *(*destroi)(uvria_EscritorTextura *); void (*apaga)(uvria_EscritorTextura *);
    void (*pixel)(uvria_EscritorTextura *,uint32_t,int,int); uint32_t *(*linha)(uvria_EscritorTextura *,int);
    uvria_CXGSTexture *(*finalizar)(uvria_EscritorTextura *); } uvria_EscritorTexturaVT;
struct uvria_EscritorTextura { const uvria_EscritorTexturaVT *vt; uvria_CXGSTexture *textura; };
#endif
