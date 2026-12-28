/* Guarda e recupera os dados da área de transferência dentro de uma imagem PNG: o desenho em cima, o pacote a partir da linha 32. */
#include "uvria_CXGSClipboardData.h"
typedef struct { uint32_t marca; uint16_t versao, variante; uint32_t soma, tamanho; uint16_t largura, altura; } uvria_PacotePng_3;
UVRIA_TAMANHO_FIXO(uvria_PacotePng_3, 20);
typedef struct { uint8_t margem[12]; uvria_PacotePng_3 pacote; uint8_t resto[64]; } uvria_LinhaPacote_3;
typedef struct { uvria_LinhaPacote_3 *ponto; } uvria_LinhaPng_3;
typedef struct { uint32_t largura, altura, canais; const uint8_t *pontos; } uvria_ImagemGimp_3;
typedef struct { uint8_t *atual; uint32_t restam, lidos, escritos; } uvria_CursorPng_3;
typedef struct { long registros[256 / sizeof(long)]; } uvria_Volta_3;
UVRIA_JOGO(FTGLogo) extern const uvria_ImagemGimp_3 uvria_FTGLogo;
UVRIA_JOGO(png_create_read_struct) extern void *uvria_png_create_read_struct(const char *versao, void *erro, void *ao_errar, void *ao_avisar);
UVRIA_JOGO(png_create_write_struct) extern void *uvria_png_create_write_struct(const char *versao, void *erro, void *ao_errar, void *ao_avisar);
UVRIA_JOGO(png_create_info_struct) extern void *uvria_png_create_info_struct(void *png);
UVRIA_JOGO(png_destroy_read_struct) extern void uvria_png_destroy_read_struct(void **png, void **info, void **fim);
UVRIA_JOGO(png_destroy_write_struct) extern void uvria_png_destroy_write_struct(void **png, void **info);
UVRIA_JOGO(png_set_longjmp_fn) extern uvria_Volta_3 *uvria_png_set_longjmp_fn(void *png, void (*volta)(uvria_Volta_3 *, int), size_t bytes);
UVRIA_JOGO(png_set_read_fn) extern void uvria_png_set_read_fn(void *png, uvria_CursorPng_3 *cursor, void (*le)(void *, uint8_t *, uint32_t));
UVRIA_JOGO(png_set_write_fn) extern void uvria_png_set_write_fn(void *png, uvria_CursorPng_3 *cursor, void (*grava)(void *, uint8_t *, uint32_t), void (*descarrega)(void *));
UVRIA_JOGO(png_set_sig_bytes) extern void uvria_png_set_sig_bytes(void *png, int quantos);
UVRIA_JOGO(png_read_png) extern void uvria_png_read_png(void *png, void *info, int transforma, void *reserva);
UVRIA_JOGO(png_write_png) extern void uvria_png_write_png(void *png, void *info, int transforma, void *reserva);
UVRIA_JOGO(png_get_image_width) extern uint32_t uvria_png_get_image_width(void *png, void *info);
UVRIA_JOGO(png_get_image_height) extern uint32_t uvria_png_get_image_height(void *png, void *info);
UVRIA_JOGO(png_get_bit_depth) extern uint32_t uvria_png_get_bit_depth(void *png, void *info);
UVRIA_JOGO(png_get_channels) extern uint32_t uvria_png_get_channels(void *png, void *info);
UVRIA_JOGO(png_get_PLTE) extern uint32_t uvria_png_get_PLTE(void *png, void *info, void **cores, int32_t *quantas);
UVRIA_JOGO(png_get_rows) extern uvria_LinhaPng_3 *uvria_png_get_rows(void *png, void *info);
UVRIA_JOGO(png_set_IHDR) extern void uvria_png_set_IHDR(void *png, void *info, uint32_t largura, uint32_t altura, int bits, int cores, int entrelaca, int comprime, int filtra);
UVRIA_JOGO(png_set_rows) extern void uvria_png_set_rows(void *png, void *info, uvria_LinhaPng_3 *linhas);
UVRIA_JOGO(adler32) extern uint32_t uvria_adler32(uint32_t soma, const uint8_t *dados, uint32_t bytes);
UVRIA_JOGO(setjmp) extern __attribute__((returns_twice)) int uvria_setjmp(uvria_Volta_3 *);
extern void longjmp(uvria_Volta_3 *, int);
UVRIA_JOGO(_Z11PNGReadFuncP14png_struct_defPhj) extern void uvria_PNGReadFunc(void *png, uint8_t *bytes, uint32_t n);
UVRIA_JOGO(_Z12PNGWriteFuncP14png_struct_defPhj) extern void uvria_PNGWriteFunc(void *png, uint8_t *bytes, uint32_t n);
UVRIA_JOGO(_Z12PNGFlushFuncP14png_struct_def) extern void uvria_PNGFlushFunc(void *png);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
enum { UVRIA_CERTO = 0, UVRIA_ERRO_PNG = 3, UVRIA_ERRO_BITS, UVRIA_ERRO_CANAIS, UVRIA_ERRO_PALETA, UVRIA_ERRO_TAMANHO, UVRIA_ERRO_MARCA, UVRIA_ERRO_SOMA };
enum { UVRIA_LINHA_DO_PACOTE = 32, UVRIA_MARGEM = 12, UVRIA_MARCA_XPNG = 0x474e5058 };

static void esvazia(uvria_CXGSClipboardData *d)
{
    if (d->dados) {
        if (!d->emprestado) uvria_apaga_vetor(d->dados);
        d->dados = 0;
    }
    d->tamanho = 0;
    d->emprestado = false;
}
static void reserva(uvria_CXGSClipboardData *d, uint32_t bytes)
{
    esvazia(d);
    d->dados = uvria_novo_vetor(bytes, 0, 0);
    d->tamanho = bytes;
}
static uint32_t soma_dos_dados(const uvria_CXGSClipboardData *d)
{
    uint32_t vazia = uvria_adler32(0, 0, 0);
    return uvria_adler32(vazia, d->dados, d->tamanho);
}
static void junta_dados(uvria_CXGSClipboardData *saida, const uvria_LinhaPng_3 *linhas, uint32_t passo, uint32_t altura)
{                                                       /* defeito da original: pacote de tamanho 0 ainda copia 1 byte */
    uint8_t *destino = saida->dados;
    uint32_t copiados = 0;
    for (uint32_t y = UVRIA_LINHA_DO_PACOTE; y < altura; y++)
        for (uint32_t x = y == UVRIA_LINHA_DO_PACOTE ? UVRIA_MARGEM + sizeof(uvria_PacotePng_3) : UVRIA_MARGEM; x < passo - UVRIA_MARGEM; x++) {
            *destino++ = ((const uint8_t *)linhas[y].ponto)[x];
            if (++copiados >= saida->tamanho) return;
        }
}
static int32_t abre_pacote(void *png, void *info, uvria_CXGSClipboardData *saida)
{
    uint32_t largura = uvria_png_get_image_width(png, info), altura = uvria_png_get_image_height(png, info);
    uint32_t bits = uvria_png_get_bit_depth(png, info), canais = uvria_png_get_channels(png, info), passo = largura * 3;
    void *cores;
    int32_t na_paleta = 0;
    uvria_png_get_PLTE(png, info, &cores, &na_paleta);
    if (bits != 8) return UVRIA_ERRO_BITS;
    if (canais != 3) return UVRIA_ERRO_CANAIS;
    if (na_paleta) return UVRIA_ERRO_PALETA;
    if (passo < sizeof(uvria_PacotePng_3)) return UVRIA_ERRO_TAMANHO;
    const uvria_LinhaPng_3 *linhas = uvria_png_get_rows(png, info);
    const uvria_PacotePng_3 *pacote = &linhas[UVRIA_LINHA_DO_PACOTE].ponto->pacote;        /* defeito da original: lê antes de saber se há 33 linhas */
    if (pacote->marca != UVRIA_MARCA_XPNG || pacote->versao != 1 || pacote->variante != 1) return UVRIA_ERRO_MARCA;
    if (pacote->largura != largura || pacote->altura != altura || passo * altura < pacote->tamanho + sizeof *pacote) return UVRIA_ERRO_TAMANHO;
    reserva(saida, pacote->tamanho);
    junta_dados(saida, linhas, passo, altura);
    if (soma_dos_dados(saida) != pacote->soma) {
        esvazia(saida);
        return UVRIA_ERRO_SOMA;
    }
    return UVRIA_CERTO;
}

/* _Z30XGSClipboard_DecodeDataFromPngR17CXGSClipboardDataS0_ @003abc58

 *        ret(uvria_png_get_bit_depth)=8,8,8,8,8,8,4 ret(uvria_png_get_channels)=3,3,3,3,3,3,4 quantas=0,0,0,0,0,1 ret(uvria_png_get_rows)=[36] ponto=! ret(pacote.marca)=0x474e5058,0x474e5058,0x474e5058,0x474e5058,0x474e5059
 *        ret(pacote.versao)=1,1,1,1,2 ret(pacote.variante)=1,1,1,1,2 ret(pacote.largura)=24,24,24,24,30,6 ret(pacote.altura)=33,34,36 ret(pacote.tamanho)=0,1,20,28,29,60,100,9000 ret(pacote.soma)=77,77,78 ret(uvria_adler32)=77 */
int32_t uvria_XGSClipboard_DecodeDataFromPng(const uvria_CXGSClipboardData *entrada, uvria_CXGSClipboardData *saida)
{
    void *png = uvria_png_create_read_struct("1.6.17", 0, 0, 0), *info;
    int32_t resultado = UVRIA_ERRO_PNG;
    if (!png) return UVRIA_ERRO_PNG;
    info = uvria_png_create_info_struct(png);
    if (!info) {
        uvria_png_destroy_read_struct(&png, 0, 0);
        return UVRIA_ERRO_PNG;
    }
    if (!uvria_setjmp(uvria_png_set_longjmp_fn(png, longjmp, sizeof(uvria_Volta_3)))) {
        uvria_CursorPng_3 cursor = {entrada->dados, entrada->tamanho, 0, 0};
        uvria_png_set_read_fn(png, &cursor, uvria_PNGReadFunc);
        uvria_png_set_sig_bytes(png, 0);
        uvria_png_read_png(png, info, 0, 0);
        resultado = abre_pacote(png, info, saida);
    }
    uvria_png_destroy_read_struct(&png, &info, 0);
    return resultado;
}

static uint32_t bytes_precisos(uint32_t dados, uint32_t largura, uint32_t altura)
{                                                       /* linhas do desenho + margens + cabeçalho do pacote */
    return dados + 3 * (36 * largura + 8 * altura) - 844;
}
static void copia_desenho(uint8_t *pontos, uint32_t passo, uint32_t largura, const uvria_ImagemGimp_3 *desenho)
{
    if (!desenho || desenho->canais != 3 || desenho->altura > UVRIA_LINHA_DO_PACOTE) desenho = &uvria_FTGLogo;
    uint32_t colunas = desenho->largura > largura ? largura : desenho->largura;
    const uint8_t *origem = desenho->pontos;
    for (uint32_t y = 0; y < desenho->altura; y++, pontos += passo, origem += desenho->canais * desenho->largura) memcpy(pontos, origem, colunas * 3);
}
static void espalha_dados(uint8_t *pontos, uint32_t passo, const uvria_CXGSClipboardData *entrada)
{
    const uint8_t *origem = entrada->dados;
    uint32_t restam = entrada->tamanho, cabem = passo - 2 * UVRIA_MARGEM - sizeof(uvria_PacotePng_3);
    uint8_t *linha = pontos + UVRIA_LINHA_DO_PACOTE * passo + UVRIA_MARGEM;
    uint32_t n = restam < cabem ? restam : cabem;
    memcpy(linha + sizeof(uvria_PacotePng_3), origem, n);
    while (restam -= n) {
        origem += n;
        linha += passo;
        cabem = passo - 2 * UVRIA_MARGEM;
        n = cabem > restam ? restam : cabem;
        memcpy(linha, origem, n);
    }
}
static void grava_png(void *png, void *info, uint8_t *pontos, uint32_t largura, uint32_t altura, uvria_CursorPng_3 *cursor)
{
    uint64_t bytes = (uint64_t)altura * sizeof(uvria_LinhaPng_3);
    uvria_png_set_write_fn(png, cursor, uvria_PNGWriteFunc, uvria_PNGFlushFunc);
    uvria_png_set_IHDR(png, info, largura, altura, 8, 2, 0, 0, 0);
    uvria_LinhaPng_3 *linhas = uvria_novo_vetor(bytes >> 32 ? UINT32_MAX : (uint32_t)bytes, 0, 0);
    for (uint32_t y = 0; y < altura; y++) linhas[y].ponto = (uvria_LinhaPacote_3 *)(pontos + y * (largura * 3));
    uvria_png_set_rows(png, info, linhas);
    uvria_png_write_png(png, info, 0, 0);
    uvria_png_destroy_write_struct(&png, &info);
    if (linhas) uvria_apaga_vetor(linhas);
}
static void ajusta_tamanho(uvria_CXGSClipboardData *d, uint32_t bytes)
{
    if (d->emprestado || d->tamanho == bytes) return;
    if (d->tamanho < bytes) {
        void *maior = uvria_novo_vetor(bytes, 0, 0);
        memcpy(maior, d->dados, d->tamanho);
        if (d->dados) uvria_apaga_vetor(d->dados);
        d->dados = maior;
    }
    d->tamanho = bytes;
}

/* _Z28XGSClipboard_EncodeDataToPngR17CXGSClipboardDataS0_P16TStaticGIMPImagejj @003ab660
 * : sem medidas, usa o menor quadrado em que o pacote cabe.

 *        desenho.canais=3,3,3,4 desenho.altura=0,1,5,5,32,33 desenho.largura=0,1,8,11,70 desenho.pontos=[1100] */
int32_t uvria_XGSClipboard_EncodeDataToPng(const uvria_CXGSClipboardData *entrada, uvria_CXGSClipboardData *saida, const uvria_ImagemGimp_3 *desenho, uint32_t largura, uint32_t altura)
{
    if (largura && altura) {
        if (largura < 64 || altura < 64 || largura * altura * 3 < bytes_precisos(entrada->tamanho, largura, altura)) return UVRIA_ERRO_TAMANHO;
    } else
        for (largura = altura = 64; largura * altura * 3 < bytes_precisos(entrada->tamanho, largura, altura);) altura = ++largura;

    uint32_t passo = largura * 3, total = passo * altura;
    uint8_t *pontos = uvria_novo_vetor(total, 0, 0);
    uint32_t tamanho = entrada->tamanho, soma = soma_dos_dados(entrada);
    memset(pontos, 0, total);
    copia_desenho(pontos, passo, largura, desenho);
    *(uvria_PacotePng_3 *)(pontos + UVRIA_LINHA_DO_PACOTE * passo + UVRIA_MARGEM) = (uvria_PacotePng_3){UVRIA_MARCA_XPNG, 1, 1, soma, tamanho, (uint16_t)largura, (uint16_t)altura};
    espalha_dados(pontos, passo, entrada);

    int32_t resultado = UVRIA_ERRO_PNG;
    void *png = uvria_png_create_write_struct("1.6.17", 0, 0, 0), *info;
    if (png) {
        info = uvria_png_create_info_struct(png);
        if (!info) uvria_png_destroy_write_struct(&png, 0);
        else if (uvria_setjmp(uvria_png_set_longjmp_fn(png, longjmp, sizeof(uvria_Volta_3)))) uvria_png_destroy_write_struct(&png, &info);
        else {
            reserva(saida, total);
            uvria_CursorPng_3 cursor = {saida->dados, total, 0, 0};
            grava_png(png, info, pontos, largura, altura, &cursor);
            if (pontos) uvria_apaga_vetor(pontos);
            ajusta_tamanho(saida, cursor.escritos);
            return UVRIA_CERTO;
        }
    }
    if (pontos) uvria_apaga_vetor(pontos);
    return resultado;
}
