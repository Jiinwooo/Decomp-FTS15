/* Estado do descompressor e atributos do arquivo descompactado. */
#ifndef UVRIA_CXGSFILE_ZLIB_H
#define UVRIA_CXGSFILE_ZLIB_H
#include "uvria_CXGSFile.h"
/* A zlib é compilada com a mesma regra de estruturas daqui (pack 4): 7 ponteiros e 4 palavras longas crescem 4 bytes cada.
 * zlib usa uma palavra de 32/64 bits. O FTS lê os 32 baixos; o membro ocupa o slot inteiro por alinhamento, e a inicialização zera todos os bytes. Android é little-endian. */
typedef struct { uint32_t baixo; uint8_t alto[sizeof(void *) - 4]; } uvria_PalavraZ;
typedef struct {
    uint8_t *entrada; unsigned disponiveis_in; uvria_PalavraZ total_in;
    uint8_t *saida; unsigned disponiveis_out; uvria_PalavraZ total_out;
    const char *mensagem; void *estado; void *(*alocar)(void *,unsigned,unsigned); void (*liberar)(void *,void *);
    void *opaco; int tipo; uvria_PalavraZ adler,reservado;
} uvria_FluxoZ;
typedef struct { uvria_CXGSFile base; int erro; uvria_CXGSFile *origem; uvria_FluxoZ fluxo; uint8_t folga[4]; uvria_AtributosArquivo atributos; uint8_t *buffer; uint8_t folga_do_fim[4]; } uvria_CXGSFile_ZLib;
_Static_assert(sizeof(uvria_FluxoZ)==(sizeof(void*)==4 ? 56 : 100),"ABI z_stream");
UVRIA_LAYOUT32(uvria_CXGSFile_ZLib,atributos,0x48);
UVRIA_LAYOUT32(uvria_CXGSFile_ZLib,buffer,0x58);
#endif
