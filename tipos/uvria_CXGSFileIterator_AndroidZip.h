/* Iterador do diretório ZIP do Android. */
#ifndef UVRIA_CXGSFILEITERATOR_ANDROIDZIP_H
#define UVRIA_CXGSFILEITERATOR_ANDROIDZIP_H
#include "uvria_CXGSFile.h"
typedef struct uvria_IteradorZip uvria_IteradorZip;
typedef struct {
    uvria_IteradorZip *(*destroi)(uvria_IteradorZip *); void (*apaga)(uvria_IteradorZip *);
    bool (*valido)(uvria_IteradorZip *),(*diretorio)(uvria_IteradorZip *),(*atributos)(uvria_IteradorZip *,uvria_AtributosArquivo *);
    const char *(*nome)(uvria_IteradorZip *); void (*avancar)(uvria_IteradorZip *);
} uvria_IteradorZipVT;
typedef struct { const uvria_IteradorZipVT *vt; } uvria_BaseIteradorZip;
struct uvria_IteradorZip {
    uvria_BaseIteradorZip base; uint8_t desconhecido_04[16 + UVRIA_PONTEIROS(1)]; char *caminho;
    uint8_t desconhecido_18[16]; const char *nome;
};
UVRIA_LAYOUT32(uvria_IteradorZip,caminho,0x14);
UVRIA_LAYOUT32(uvria_IteradorZip,nome,0x28);
#endif
