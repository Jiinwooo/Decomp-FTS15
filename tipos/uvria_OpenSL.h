#ifndef UVRIA_OPENSL_H
#define UVRIA_OPENSL_H
#include "uvria_CXGSMusicPlayer.h"

/* Descritores lidos pelo OpenSL ES do Android. A ABI do NDK alinha os
 * ponteiros em 8 na ARM64, mesmo se o motor usa pack(4) internamente. */
#pragma pack(push, 8)
typedef struct {uint32_t tipo;uvria_ObjetoSL *mix;} uvria_SaidaSL;
typedef struct {const void *lugar,*formato;} uvria_DadosSL;
typedef struct {uint32_t tipo;int32_t fd;int64_t inicio,bytes;} uvria_ArquivoSL;
typedef struct {uint32_t tipo;const char *mime;uint32_t recipiente;} uvria_MimeSL;
#pragma pack(pop)

UVRIA_LAYOUT_FIXO(uvria_SaidaSL,mix,sizeof(void *));
UVRIA_TAMANHO_FIXO(uvria_SaidaSL,2*sizeof(void *));
UVRIA_LAYOUT_FIXO(uvria_MimeSL,mime,sizeof(void *));
UVRIA_LAYOUT_FIXO(uvria_MimeSL,recipiente,2*sizeof(void *));
UVRIA_TAMANHO_FIXO(uvria_MimeSL,3*sizeof(void *));
UVRIA_TAMANHO_FIXO(uvria_ArquivoSL,24);
#endif
