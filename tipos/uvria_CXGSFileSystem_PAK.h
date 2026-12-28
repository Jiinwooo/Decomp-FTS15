#ifndef UVRIA_SISTEMA_PAK_H
#define UVRIA_SISTEMA_PAK_H
#include "uvria_CXGSFileSystem_Android.h"
typedef struct { uvria_FSAndroid_base base; uvria_CXGSFile *arquivo; uint32_t cabecalho[4]; void *indice,*nomes,*dados; } uvria_SistemaPAK;
UVRIA_LAYOUT32(uvria_SistemaPAK,indice,28);
UVRIA_TAMANHO32(uvria_SistemaPAK,40);
#endif
