/* Diretório aberto pelo AssetManager e raiz terminada em barra. */
#ifndef UVRIA_CXGSFILEITERATOR_ANDROID_H
#define UVRIA_CXGSFILEITERATOR_ANDROID_H
#include "uvria_CXGSFileSystem_Android.h"
typedef struct uvria_IteradorAndroid uvria_IteradorAndroid;
typedef struct {
    uvria_IteradorAndroid *(*destroi)(uvria_IteradorAndroid *); void (*apaga)(uvria_IteradorAndroid *);
    bool (*valido)(uvria_IteradorAndroid *),(*diretorio)(uvria_IteradorAndroid *),(*atributos)(uvria_IteradorAndroid *,uvria_AtributosArquivo *);
    const char *(*nome)(uvria_IteradorAndroid *); void (*avancar)(uvria_IteradorAndroid *);
} uvria_IteradorAndroidVT;
typedef struct { const uvria_IteradorAndroidVT *vt; } uvria_BaseIteradorAndroid;
struct uvria_IteradorAndroid {
    uvria_BaseIteradorAndroid base; uvria_FSAndroid *sistema; void *diretorio; char *raiz,*fim;
    uint8_t desconhecido_14[20]; const char *nome;
};
UVRIA_LAYOUT32(uvria_IteradorAndroid,nome,0x28);
#endif
