#ifndef UVRIA_BIB_ANIM_H
#define UVRIA_BIB_ANIM_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_ArquivoAnim uvria_ArquivoAnim;
typedef struct {void (*destroi)(uvria_ArquivoAnim *);void (*apaga)(uvria_ArquivoAnim *);} uvria_ArquivoAnimVT;
struct uvria_ArquivoAnim {const uvria_ArquivoAnimVT *vt;};
typedef struct {void *animacoes[1536]; uint8_t ativas[1536],desconhecido_1e00[0x3008]; void *hospedeiro; uvria_ArquivoAnim *arquivo;} uvria_BibAnim;
UVRIA_LAYOUT32(uvria_BibAnim,hospedeiro,0x4e08);
#endif
