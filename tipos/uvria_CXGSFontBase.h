/* Interface de fontes e métricas usadas na busca de glifos. */
#ifndef UVRIA_CXGSFONTBASE_H
#define UVRIA_CXGSFONTBASE_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CXGSFontBase uvria_CXGSFontBase;
typedef struct { float largura; uint32_t desconhecido_04; uvria_letra letra; } uvria_MetricaGlifo;
typedef struct { uint8_t desconhecido_00[16 + UVRIA_PONTEIROS(1)]; float escala_x; } uvria_TextoFonte;
typedef struct {
    uvria_CXGSFontBase *(*destroi)(uvria_CXGSFontBase *); void (*apaga)(uvria_CXGSFontBase *);
    void (*abstrata_2)(void),(*abstrata_3)(void);
    void (*dimensoes)(uvria_CXGSFontBase *,uvria_TextoFonte *,bool,int,float,const uvria_letra *);
    float (*largura)(uvria_CXGSFontBase *,uvria_TextoFonte *,uvria_letra);
    bool (*excluir_volateis)(uvria_CXGSFontBase *),(*excluir_geridos)(uvria_CXGSFontBase *);
    bool (*criar_volateis)(uvria_CXGSFontBase *),(*criar_geridos)(uvria_CXGSFontBase *);
    const uvria_MetricaGlifo *(*glifo)(uvria_CXGSFontBase *,unsigned); unsigned (*achar)(uvria_CXGSFontBase *,uvria_letra);
} uvria_CXGSFontBase_vt;
struct uvria_CXGSFontBase {const uvria_CXGSFontBase_vt *vt; uintptr_t desconhecido_04; uint32_t extras, total;
    uint8_t desconhecido_10[16 + UVRIA_PONTEIROS(1)]; int espaco; uint8_t desconhecido_24[6]; };
UVRIA_LAYOUT32(uvria_CXGSFontBase,espaco,0x20);
#endif
