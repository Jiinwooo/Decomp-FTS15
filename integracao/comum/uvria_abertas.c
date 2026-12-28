/* Ponte entre o nosso C e as bibliotecas abertas (zlib, libpng, vorbis): os nomes que o jogo pede, com os tipos oficiais.
 * Os tamanhos que na original são "unsigned long" têm 32 bits no nosso C; aqui eles são convertidos. */
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include "zlib.h"
#include "png.h"
#include <vorbis/vorbisfile.h>
#define UVRIA __attribute__((visibility("default")))

UVRIA int32_t uvria_compress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes)
{
    uLongf n = *cabe;
    int r = compress(destino, &n, origem, bytes);
    *cabe = (uint32_t)n;
    return r;
}
/* o último parâmetro da original só escolhe de que monte sai a memória de trabalho */
UVRIA int32_t uvria_uncompress(uint8_t *destino, uint32_t *cabe, const uint8_t *origem, uint32_t bytes, int32_t monte)
{
    (void)monte;
    uLongf n = *cabe;
    int r = uncompress(destino, &n, origem, bytes);
    if (r == Z_OK) *cabe = (uint32_t)n;
    return r;
}
UVRIA int uvria_inflateInit_(z_stream *f, const char *versao, int tamanho) { (void)versao; (void)tamanho; return inflateInit(f); }
UVRIA int uvria_inflate(z_stream *f, int modo) { return inflate(f, modo); }
UVRIA int uvria_inflateEnd(z_stream *f) { return inflateEnd(f); }
UVRIA uint32_t uvria_adler32(uint32_t soma, const uint8_t *dados, uint32_t n) { return (uint32_t)adler32(soma, dados, n); }

UVRIA void *uvria_png_create_read_struct(const char *v, void *e, void *a, void *b) { return png_create_read_struct(v, e, (png_error_ptr)a, (png_error_ptr)b); }
UVRIA void *uvria_png_create_write_struct(const char *v, void *e, void *a, void *b) { return png_create_write_struct(v, e, (png_error_ptr)a, (png_error_ptr)b); }
UVRIA void *uvria_png_create_info_struct(void *p) { return png_create_info_struct(p); }
UVRIA void uvria_png_destroy_read_struct(void **p, void **i, void **f) { png_destroy_read_struct((png_structpp)p, (png_infopp)i, (png_infopp)f); }
UVRIA void uvria_png_destroy_write_struct(void **p, void **i) { png_destroy_write_struct((png_structpp)p, (png_infopp)i); }
UVRIA void *uvria_png_set_longjmp_fn(void *p, void *f, size_t n) { return png_set_longjmp_fn(p, (png_longjmp_ptr)f, n); }
UVRIA void uvria_png_set_read_fn(void *p, void *q, void *f) { png_set_read_fn(p, q, (png_rw_ptr)f); }
UVRIA void uvria_png_set_write_fn(void *p, void *q, void *f, void *g) { png_set_write_fn(p, q, (png_rw_ptr)f, (png_flush_ptr)g); }
UVRIA void uvria_png_set_sig_bytes(void *p, int n) { png_set_sig_bytes(p, n); }
UVRIA void uvria_png_read_png(void *p, void *i, int t, void *r) { png_read_png(p, i, t, r); }
UVRIA void uvria_png_write_png(void *p, void *i, int t, void *r) { png_write_png(p, i, t, r); }
UVRIA uint32_t uvria_png_get_image_width(void *p, void *i) { return png_get_image_width(p, i); }
UVRIA uint32_t uvria_png_get_image_height(void *p, void *i) { return png_get_image_height(p, i); }
UVRIA uint32_t uvria_png_get_bit_depth(void *p, void *i) { return png_get_bit_depth(p, i); }
UVRIA uint32_t uvria_png_get_channels(void *p, void *i) { return png_get_channels(p, i); }
UVRIA uint32_t uvria_png_get_PLTE(void *p, void *i, void **cores, int *n) { return png_get_PLTE(p, i, (png_colorp *)cores, n); }
UVRIA void *uvria_png_get_rows(void *p, void *i) { return png_get_rows(p, i); }
UVRIA size_t uvria_png_get_rowbytes(void *p, void *i) { return png_get_rowbytes(p, i); }
UVRIA void *uvria_png_get_io_ptr(void *p) { return png_get_io_ptr(p); }
UVRIA void uvria_png_set_IHDR(void *p, void *i, uint32_t l, uint32_t a, int b, int c, int e, int z, int f) { png_set_IHDR(p, i, l, a, b, c, e, z, f); }
UVRIA void uvria_png_set_PLTE(void *p, void *i, const uint8_t *c, int n) { png_set_PLTE(p, i, (png_const_colorp)c, n); }
UVRIA void uvria_png_set_rows(void *p, void *i, void *l) { png_set_rows(p, i, l); }

/* O leitor de som do jogo devolve 32 bits; a biblioteca espera a largura do ponteiro. Só há uma função de leitura. */
typedef struct { uint32_t (*ler)(void *, uint32_t, uint32_t, void *); void *posicionar, *fechar, *posicao; } uvria_FuncoesOgg;
static uint32_t (*le_som)(void *, uint32_t, uint32_t, void *);
static size_t uvria_le_ogg(void *d, size_t n, size_t q, void *f) { return le_som(d, (uint32_t)n, (uint32_t)q, f); }
UVRIA int32_t uvria_ov_open_callbacks(void *fonte, OggVorbis_File *ogg, const char *inicio, intptr_t bytes, uvria_FuncoesOgg f)
{
    le_som = f.ler;
    return ov_open_callbacks(fonte, ogg, inicio, (long)bytes, (ov_callbacks){uvria_le_ogg, NULL, NULL, NULL});
}
UVRIA intptr_t uvria_ov_read(OggVorbis_File *ogg, char *d, int32_t n, int32_t i, int32_t p, int32_t s, int32_t *secao) { return ov_read(ogg, d, n, i, p, s, secao); }

/* Leitor de ZIP do OBB, no lugar da libzip: índice na abertura e leitura com pread, que não disputa a posição do arquivo. */
typedef struct { char *nome; uint32_t crc, comeco, compactado, tamanho; uint16_t metodo, cifra; int32_t instante; } uvria_EntradaZip;
typedef struct { int fd, total; uint32_t mascara; uvria_EntradaZip *entradas; uint32_t *ordem; } uvria_Zip;
typedef struct { uvria_Zip *zip; uvria_EntradaZip *e; uint32_t dados, lidos, saidos; z_stream z; uint8_t bloco[16384]; } uvria_LeituraZip;
typedef struct { const char *nome; int32_t indice; uint32_t crc; int32_t instante, tamanho, compactado; uint16_t metodo, cifra; } uvria_EstadoZip;
static uint32_t l2(const uint8_t *p) { return p[0] | p[1] << 8; }
static uint32_t l4(const uint8_t *p) { return l2(p) | l2(p + 2) << 16; }
static int le_tudo(int fd, void *d, uint32_t n, uint32_t onde)
{
    for (uint8_t *p = d; n;) {
        ssize_t r = pread(fd, p, n, onde);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return 0;
        p += r; onde += (uint32_t)r; n -= (uint32_t)r;
    }
    return 1;
}
static uint32_t soma_nome(const char *s) { uint32_t h = 2166136261u; for (; *s; s++) { uint8_t c = (uint8_t)*s; if (c - 'A' < 26u) c |= 32; h = (h ^ c) * 16777619u; } return h; }
#include <time.h>
UVRIA void *uvria_zip_open(const char *caminho, int modo, int *erro)
{
    (void)modo;
    int fd = open(caminho, O_RDONLY | O_CLOEXEC);
    if (fd < 0) { if (erro) *erro = 9; return NULL; }       /* ZIP_ER_NOENT */
    off_t fim = lseek(fd, 0, SEEK_END);
    uint32_t n = fim < 65557 ? (uint32_t)fim : 65557, inicio = (uint32_t)fim - n;
    uint8_t *b = malloc(n + 1), *p = NULL, *c = NULL;
    if (b && fim >= 22 && le_tudo(fd, b, n, inicio))
        for (uint32_t i = n - 22 + 1; i-- > 0;) if (l4(b + i) == 0x06054b50) { p = b + i; break; }
    uvria_Zip *z = NULL;
    if (p) {
        uint32_t total = l2(p + 10), bytes = l4(p + 12), onde = l4(p + 16);
        c = malloc(bytes + 1);
        if (c && le_tudo(fd, c, bytes, onde)) {
            uint32_t casas = 1;
            while (casas <= total * 2) casas *= 2;
            z = calloc(1, sizeof *z);
            z->fd = fd; z->entradas = calloc(total + 1, sizeof *z->entradas); z->ordem = calloc(casas, sizeof *z->ordem); z->mascara = casas - 1;
            uint8_t *q = c;
            for (uint32_t i = 0; i < total && q + 46 <= c + bytes && l4(q) == 0x02014b50; i++) {
                uint32_t t = l2(q + 28);
                if (q + 46 + t > c + bytes) break;
                uvria_EntradaZip *e = &z->entradas[z->total++];
                e->metodo = (uint16_t)l2(q + 10); e->cifra = l2(q + 8) & 1; e->crc = l4(q + 16); e->compactado = l4(q + 20); e->tamanho = l4(q + 24); e->comeco = l4(q + 42);
                uint32_t h = l2(q + 12), d = l2(q + 14);
                struct tm tm = {.tm_sec = (int)(h & 31) * 2, .tm_min = h >> 5 & 63, .tm_hour = h >> 11, .tm_mday = d & 31, .tm_mon = (int)(d >> 5 & 15) - 1, .tm_year = (int)(d >> 9) + 80, .tm_isdst = -1};
                e->instante = (int32_t)mktime(&tm);
                e->nome = malloc(t + 1); memcpy(e->nome, q + 46, t); e->nome[t] = 0;
                uint32_t k = soma_nome(e->nome) & (casas - 1);
                while (z->ordem[k]) k = (k + 1) & (casas - 1);
                z->ordem[k] = i + 1;
                q += 46 + t + l2(q + 30) + l2(q + 32);
            }
        }
    }
    free(b); free(c);
    if (!z) { close(fd); if (erro) *erro = 19; }            /* ZIP_ER_NOZIP */
    return z;
}
UVRIA int32_t uvria_zip_get_num_files(uvria_Zip *z) { return z ? z->total : -1; }
UVRIA const char *uvria_zip_get_name(uvria_Zip *z, uint32_t i, int modo) { (void)modo; return z && i < (uint32_t)z->total ? z->entradas[i].nome : NULL; }
UVRIA int32_t uvria_zip_name_locate(uvria_Zip *z, const char *nome, int modo)
{
    if (!z || !nome) return -1;
    uint32_t mascara = z->mascara;
    for (uint32_t k = soma_nome(nome) & mascara; z->ordem[k]; k = (k + 1) & mascara) {
        const char *n = z->entradas[z->ordem[k] - 1].nome;
        if (modo & 1 ? !strcasecmp(n, nome) : !strcmp(n, nome)) return (int32_t)z->ordem[k] - 1;
    }
    return -1;
}
UVRIA void uvria_zip_stat_init(uvria_EstadoZip *e) { memset(e, 0, sizeof *e); e->indice = -1; e->tamanho = e->compactado = -1; }
UVRIA int uvria_zip_stat_index(uvria_Zip *z, uint32_t i, int modo, uvria_EstadoZip *s)
{
    (void)modo;
    if (!z || i >= (uint32_t)z->total) return -1;
    const uvria_EntradaZip *e = &z->entradas[i];
    *s = (uvria_EstadoZip){e->nome, (int32_t)i, e->crc, e->instante, (int32_t)e->tamanho, (int32_t)e->compactado, e->metodo, e->cifra};
    return 0;
}
UVRIA void *uvria_zip_fopen_index(uvria_Zip *z, uint32_t i, int modo)
{
    (void)modo;
    if (!z || i >= (uint32_t)z->total) return NULL;
    uvria_EntradaZip *e = &z->entradas[i];
    uint8_t c[30];
    if ((e->metodo && e->metodo != 8) || e->cifra || !le_tudo(z->fd, c, 30, e->comeco) || l4(c) != 0x04034b50) return NULL;
    uvria_LeituraZip *l = calloc(1, sizeof *l);
    if (!l) return NULL;
    l->zip = z; l->e = e; l->dados = e->comeco + 30 + l2(c + 26) + l2(c + 28);
    if (e->metodo && inflateInit2(&l->z, -15) != Z_OK) { free(l); return NULL; }
    return l;
}
UVRIA int uvria_zip_fclose(uvria_LeituraZip *l) { if (l) { if (l->e->metodo) inflateEnd(&l->z); free(l); } return 0; }
UVRIA int32_t uvria_zip_fread(uvria_LeituraZip *l, void *destino, uint32_t bytes)
{
    if (!l) return -1;
    uint32_t restam = l->e->tamanho - l->saidos;
    if (bytes > restam) bytes = restam;
    if (!bytes) return 0;
    if (!l->e->metodo) {
        if (!le_tudo(l->zip->fd, destino, bytes, l->dados + l->saidos)) return -1;
        l->saidos += bytes;
        return (int32_t)bytes;
    }
    l->z.next_out = destino; l->z.avail_out = bytes;
    while (l->z.avail_out) {
        if (!l->z.avail_in) {
            uint32_t n = l->e->compactado - l->lidos;
            if (n > sizeof l->bloco) n = sizeof l->bloco;
            if (!n || !le_tudo(l->zip->fd, l->bloco, n, l->dados + l->lidos)) break;
            l->lidos += n; l->z.next_in = l->bloco; l->z.avail_in = n;
        }
        int r = inflate(&l->z, Z_SYNC_FLUSH);
        if (r == Z_STREAM_END) break;
        if (r != Z_OK) return -1;
    }
    uint32_t n = bytes - l->z.avail_out;
    l->saidos += n;
    return (int32_t)n;
}
/* só anda sem reler quando o arquivo está guardado sem compressão, como na original */
UVRIA int uvria_zip_file_fseek(uvria_LeituraZip *l, uint32_t indice, uint32_t distancia, uint8_t do_comeco)
{
    (void)indice;
    if (!l || l->e->metodo) return 0;
    uint32_t onde = distancia + (do_comeco ? 0 : l->saidos);
    l->saidos = onde < l->e->tamanho ? onde : l->e->tamanho;
    return 1;
}
