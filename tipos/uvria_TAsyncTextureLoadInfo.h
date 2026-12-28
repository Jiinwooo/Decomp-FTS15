#ifndef UVRIA_TASYNCTEXTURELOADINFO_H
#define UVRIA_TASYNCTEXTURELOADINFO_H
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t bytes[36 + UVRIA_PONTEIROS(9)]; } uvria_XGSMutex_textura;
typedef struct { uvria_XGSMutex_textura trava; } uvria_TAsyncTextureLoadInfo;
#endif
