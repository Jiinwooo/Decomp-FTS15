#ifndef UVRIA_NOS_ESCRITA_XML_H
#define UVRIA_NOS_ESCRITA_XML_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_NoGravacao { char *nome,*texto; uintptr_t tamanho_nome,tamanho_texto; struct uvria_NoGravacao *pai; int tipo; struct uvria_NoGravacao *primeiro,*ultimo; void *atributo_a,*atributo_b; struct uvria_NoGravacao *anterior,*seguinte; } uvria_NoGravacao;
typedef struct {uvria_NoGravacao raiz; uint8_t pool[32];} uvria_DocumentoGravacao;
typedef struct {uvria_DocumentoGravacao *documento; uvria_NoGravacao *no;} uvria_RefGravacao;
UVRIA_LAYOUT32(uvria_DocumentoGravacao,pool,48);
UVRIA_LAYOUT32(uvria_NoGravacao,seguinte,44);
#endif
