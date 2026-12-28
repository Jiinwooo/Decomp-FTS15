/* Arquivo de uma expansão ZIP do Android. */
#ifndef UVRIA_CXGSFILE_ANDROIDZIP_H
#define UVRIA_CXGSFILE_ANDROIDZIP_H
#include "uvria_CXGSFileSystem_Android.h"
typedef struct { uvria_CXGSFile base; int erro; bool aberto; uint8_t desconhecido_09[3];
    unsigned modo; int32_t operacao; uvria_FSAndroid *sistema; uvria_AtributosArquivo atributos; uint32_t posicao; void *entrada;
    uint32_t indice; uint8_t folga_do_fim[4];
} uvria_CXGSFile_AndroidZip;
UVRIA_LAYOUT32(uvria_CXGSFile_AndroidZip,atributos,24);
UVRIA_LAYOUT32(uvria_CXGSFile_AndroidZip,entrada,44);
/* A expansão tem três ponteiros que crescem ao passar de 32 para 64 bits. */
UVRIA_LAYOUT_FIXO(uvria_CXGSFile_AndroidZip,indice,0x30 + UVRIA_PONTEIROS(3));
UVRIA_TAMANHO_FIXO(uvria_CXGSFile_AndroidZip,0x38 + UVRIA_PONTEIROS(3));
#endif
