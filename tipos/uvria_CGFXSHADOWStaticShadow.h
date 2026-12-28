#ifndef UVRIA_SOMBRA_ESTATICA_H
#define UVRIA_SOMBRA_ESTATICA_H
#include "uvria_CXGSModel.h"
typedef struct { uvria_CXGSMatrix32 matriz; uvria_CXGSModel *modelo; } uvria_SombraEstatica;
UVRIA_LAYOUT32(uvria_SombraEstatica,modelo,64);
#endif
