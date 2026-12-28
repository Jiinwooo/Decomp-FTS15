// Ponte para as bibliotecas que a original tem em C++: jpeg 6b sem perdas e rapidxml. Os nomes são os que o nosso C pede.
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "jinclude.h"
#include "jpeglib.h"
#include "jerror.h"
#include "rapidxml.hpp"
namespace rapidxml { namespace internal {
#define UVRIA_AVISAR(nome) template <class S, class C> S nome(S, const xml_node<C> *, int, int);
UVRIA_AVISAR(print_children) UVRIA_AVISAR(print_element_node) UVRIA_AVISAR(print_data_node) UVRIA_AVISAR(print_cdata_node)
UVRIA_AVISAR(print_declaration_node) UVRIA_AVISAR(print_comment_node) UVRIA_AVISAR(print_doctype_node) UVRIA_AVISAR(print_pi_node)
template <class S, class C> S print_attributes(S, const xml_node<C> *, int);
} }
#include "rapidxml_print.hpp"
using namespace rapidxml;
// Os lugares que o nosso C usa em uvria_LeitorJpeg_12 e uvria_DocumentoXML_3, conferidos com os cabeçalhos oficiais.
#define P (sizeof(void *) - 4)
static_assert(offsetof(jpeg_decompress_struct, output_width) == UVRIA_JPEG_LARGURA, "largura de saída");
static_assert(offsetof(jpeg_decompress_struct, output_components) == UVRIA_JPEG_COMPONENTES, "componentes");
static_assert(offsetof(jpeg_decompress_struct, colormap) == UVRIA_JPEG_PALETA, "paleta");
static_assert(offsetof(jpeg_decompress_struct, output_scanline) == UVRIA_JPEG_LINHA, "linha");
// O jogo traz o jpeg 6b comum; o sem perdas só muda o fim da estrutura, que é da biblioteca, e fica menor.
static_assert(sizeof(jpeg_decompress_struct) <= UVRIA_JPEG_TAMANHO, "tamanho do leitor");
static_assert(sizeof(jpeg_error_mgr) == UVRIA_JPEG_ERROS, "tamanho dos erros");
static_assert(sizeof(xml_document<char>) == UVRIA_XML_DOCUMENTO, "documento");
static_assert(sizeof(xml_node<char>) == UVRIA_XML_NO, "no");

static void comeca(j_decompress_ptr) {}
static boolean enche(j_decompress_ptr d) { static const JOCTET fim[2] = {0xff, JPEG_EOI}; d->src->next_input_byte = fim; d->src->bytes_in_buffer = 2; return TRUE; }
static void pula(j_decompress_ptr d, long n)
{
    if (n <= 0) return;
    if ((size_t)n > d->src->bytes_in_buffer) { enche(d); return; }
    d->src->next_input_byte += n; d->src->bytes_in_buffer -= n;
}
extern "C" {
void *uvria_jpeg_std_error(jpeg_error_mgr *e) { return jpeg_std_error(e); }
void uvria_jpeg_CreateDecompress(j_decompress_ptr d, int v, uint32_t) { jpeg_CreateDecompress(d, v, sizeof *d); }
void uvria_jpeg_stdio_src(j_decompress_ptr d, void *)
{
    if (!d->src) d->src = (jpeg_source_mgr *)d->mem->alloc_small((j_common_ptr)d, JPOOL_PERMANENT, sizeof(jpeg_source_mgr));
    d->src->init_source = comeca; d->src->fill_input_buffer = enche; d->src->skip_input_data = pula;
    d->src->resync_to_restart = jpeg_resync_to_restart; d->src->term_source = comeca;
    d->src->next_input_byte = 0; d->src->bytes_in_buffer = 0;
}
void uvria_jpeg_update(j_decompress_ptr d, uint8_t *p, int32_t n) { d->src->next_input_byte = p; d->src->bytes_in_buffer = (size_t)n; }
int32_t uvria_jpeg_read_header(j_decompress_ptr d, uint8_t q) { return jpeg_read_header(d, q); }
uint8_t uvria_jpeg_start_decompress(j_decompress_ptr d) { return jpeg_start_decompress(d); }
uint32_t uvria_jpeg_read_scanlines(j_decompress_ptr d, uint8_t **l, uint32_t n) { return jpeg_read_scanlines(d, (JSAMPARRAY)l, n); }
uint8_t uvria_jpeg_finish_decompress(j_decompress_ptr d) { return jpeg_finish_decompress(d); }
void uvria_jpeg_destroy_decompress(j_decompress_ptr d) { jpeg_destroy_decompress(d); }
void uvria_rapidxml_parse(xml_document<char> *d, char *t) { d->parse<0>(t); }
void *uvria_rapidxml_allocate_node(memory_pool<char> *p, int32_t tipo, const char *n, const char *v, uint32_t tn, uint32_t tv) { return p->allocate_node((node_type)tipo, n, v, tn, tv); }
char *uvria_rapidxml_allocate_string(memory_pool<char> *p, const char *t, uint32_t n) { return p->allocate_string(t, n); }
char *uvria_rapidxml_print_node(char *s, const xml_node<char> *n, int32_t f, int32_t nivel) { return internal::print_node<char *, char>(s, n, f, nivel); }
}
