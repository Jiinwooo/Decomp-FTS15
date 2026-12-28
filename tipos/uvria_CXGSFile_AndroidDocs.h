/* Cabeçalho do arquivo de documentos no armazenamento Android. */
#ifndef UVRIA_CXGSFILE_ANDROIDDOCS_H
#define UVRIA_CXGSFILE_ANDROIDDOCS_H
#include "uvria_CXGSFileSystem_Android.h"
typedef struct { uvria_CXGSFile base; int erro; bool aberto; uint8_t desconhecido_09[3]; unsigned modo; int32_t operacao; uvria_FSAndroid *sistema; uvria_AtributosArquivo atributos; } uvria_ArquivoDocs;
UVRIA_LAYOUT32(uvria_ArquivoDocs,atributos,0x18);
#endif
