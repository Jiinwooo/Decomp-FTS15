/* Arquivo somente leitura do Android AssetManager. */
#ifndef UVRIA_CXGSFILE_ANDROID_H
#define UVRIA_CXGSFILE_ANDROID_H
#include "uvria_CXGSFileSystem_Android.h"
typedef struct {
    uvria_CXGSFile base; int erro; bool aberto; uint8_t desconhecido_09[3];
    unsigned modo; uvria_FSAndroid *sistema; uint8_t folga[4]; uvria_AtributosArquivo atributos; void *asset;
    uint8_t folga_do_fim[4];
} uvria_ArquivoAsset;
UVRIA_LAYOUT32(uvria_ArquivoAsset,atributos,0x18);
UVRIA_LAYOUT32(uvria_ArquivoAsset,asset,0x28);
#endif
