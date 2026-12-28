/* Leitura de imagens da memória: cada formato vira pixels num escritor de textura.
 * guarda (em todas): arquivo cortado, largura zero e memória que não veio devolvem falha ou preto; a original lia fora do buffer. */
#include "uvria_Imagem_12.h"

UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN11CXGSTextureC1Ev) extern uvria_Textura_12 *uvria_CXGSTexture_cria(uvria_Textura_12 *este);
UVRIA_JOGO(_ZN11CXGSTexture19ApplyTexLoadOptionsERK18CXGSTexLoadOptions) extern void uvria_CXGSTexture_ApplyTexLoadOptions(uvria_Textura_12 *este, const uvria_OpcoesTextura_12 *opcoes);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_Textura_12 *este, int32_t filtro);
UVRIA_JOGO(_Z29GetCompressedImageSize_IPhoneiii) extern int32_t uvria_GetCompressedImageSize_IPhone(int32_t formato, int32_t largura, int32_t altura);
UVRIA_JOGO(_ZN15CXGSTextureData19CreateTextureWriterERK18CXGSTexLoadOptionsiibb) extern uvria_Escritor_12 *uvria_CXGSTextureData_CreateTextureWriter(const uvria_OpcoesTextura_12 *opcoes, int32_t largura, int32_t altura, bool a, bool b);
UVRIA_JOGO(_ZN15CXGSTextureData20ReleaseTextureWriterEP17CXGSTextureWriter) extern uvria_Textura_12 *uvria_CXGSTextureData_ReleaseTextureWriter(uvria_Escritor_12 *escritor);

UVRIA_JOGO(_Z14jpeg_std_errorP14jpeg_error_mgr) extern uvria_ErrosJpeg_12 *uvria_jpeg_std_error(uvria_ErrosJpeg_12 *erros);
UVRIA_JOGO(_Z21jpeg_CreateDecompressP22jpeg_decompress_structij) extern void uvria_jpeg_CreateDecompress(uvria_LeitorJpeg_12 *leitor, int32_t versao, uint32_t bytes);
UVRIA_JOGO(_Z14jpeg_stdio_srcP22jpeg_decompress_structPv) extern void uvria_jpeg_stdio_src(uvria_LeitorJpeg_12 *leitor, void *arquivo);
UVRIA_JOGO(_Z11jpeg_updateP22jpeg_decompress_structPhi) extern void uvria_jpeg_update(uvria_LeitorJpeg_12 *leitor, uint8_t *dados, int32_t bytes);
UVRIA_JOGO(_Z16jpeg_read_headerP22jpeg_decompress_structh) extern int32_t uvria_jpeg_read_header(uvria_LeitorJpeg_12 *leitor, uint8_t exige_imagem);
UVRIA_JOGO(_Z21jpeg_start_decompressP22jpeg_decompress_struct) extern uint8_t uvria_jpeg_start_decompress(uvria_LeitorJpeg_12 *leitor);
UVRIA_JOGO(_Z19jpeg_read_scanlinesP22jpeg_decompress_structPPhj) extern uint32_t uvria_jpeg_read_scanlines(uvria_LeitorJpeg_12 *leitor, uint8_t **linhas, uint32_t quantas);
UVRIA_JOGO(_Z22jpeg_finish_decompressP22jpeg_decompress_struct) extern uint8_t uvria_jpeg_finish_decompress(uvria_LeitorJpeg_12 *leitor);
UVRIA_JOGO(_Z23jpeg_destroy_decompressP22jpeg_decompress_struct) extern void uvria_jpeg_destroy_decompress(uvria_LeitorJpeg_12 *leitor);

#define UVRIA_ALFA_CHEIO 0xff000000u

static uvria_Textura_12 *termina(uvria_Escritor_12 *escritor, const uvria_OpcoesTextura_12 *opcoes)
{
    uvria_Textura_12 *textura = uvria_CXGSTextureData_ReleaseTextureWriter(escritor);
    if (!opcoes->usa_niveis) textura->niveis = 1;
    uvria_CXGSTexture_RebuildMipMaps(textura, -1);
    return textura;
}

static uint32_t tres_cores(uint32_t vermelho, uint32_t verde, uint32_t azul)
{
    return vermelho << 16 | verde << 8 | azul | UVRIA_ALFA_CHEIO;
}

/* _Z12LoadJpgData2PKviRK18CXGSTexLoadOptionsb @003cd6b8
*/
uvria_Textura_12 *uvria_LoadJpgData2(const void *dados, int32_t bytes, const uvria_OpcoesTextura_12 *opcoes, bool ignorado)
{
    (void)ignorado;
    if (!dados || bytes == 0) return 0;
    uvria_ErrosJpeg_12 erros;
    uvria_LeitorJpeg_12 leitor;
    leitor.erros = uvria_jpeg_std_error(&erros);
    uvria_jpeg_CreateDecompress(&leitor, 62, sizeof leitor);
    uvria_jpeg_stdio_src(&leitor, 0);
    uvria_jpeg_update(&leitor, (uint8_t *)dados, bytes);
    uvria_jpeg_read_header(&leitor, 1);
    uvria_jpeg_start_decompress(&leitor);
    if (leitor.paleta || leitor.componentes_saida != 3) return 0;

    uvria_Escritor_12 *escritor = uvria_CXGSTextureData_CreateTextureWriter(opcoes, (int32_t)leitor.largura_saida, (int32_t)leitor.altura_saida, false, true);
    uint8_t *pixels = uvria_novo_vetor(leitor.largura_saida * (uint32_t)leitor.componentes_saida, 0, 0);
    int32_t linha = 0;
    while (leitor.linha_saida < leitor.altura_saida) {
        int32_t lidas = (int32_t)uvria_jpeg_read_scanlines(&leitor, &pixels, 1);
        for (int32_t i = 0; i < lidas; ++i)
            for (uint32_t x = 0; x < leitor.largura_saida; ++x)
                escritor->vt->pixel(escritor, tres_cores(pixels[x * 3], pixels[x * 3 + 1], pixels[x * 3 + 2]), linha + i, (int32_t)x);
        linha += lidas;
    }
    uvria_jpeg_finish_decompress(&leitor);
    uvria_jpeg_destroy_decompress(&leitor);
    if (pixels) uvria_apaga_vetor(pixels);
    return termina(escritor, opcoes);
}

typedef struct { int32_t formato, bytes_pixel; bool comprimido; } uvria_FormatoPvr_12;

/* Formato do PVR para o do jogo. formato -1: não muda o que a textura já tem; bytes_pixel 0: não aceito. */
static uvria_FormatoPvr_12 formato_pvr(uint32_t tipo, bool alfa)
{
    switch (tipo) {
    case 0x02: case 0x13: return (uvria_FormatoPvr_12){0, 2, false};
    case 0x0c: case 0x18: return (uvria_FormatoPvr_12){alfa ? 0xf : 0xe, 4, true};
    case 0x0d: case 0x19: return (uvria_FormatoPvr_12){alfa ? 0x11 : 0x10, 4, true};
    case 0x10: return (uvria_FormatoPvr_12){2, 2, false};
    case 0x11: return (uvria_FormatoPvr_12){1, 2, false};
    case 0x12: case 0x15: case 0x61: return (uvria_FormatoPvr_12){3, 4, false};
    case 0x16: return (uvria_FormatoPvr_12){0xc, 1, false};
    case 0x17: return (uvria_FormatoPvr_12){0xd, 2, false};
    case 0x1c: case 0x1d: return (uvria_FormatoPvr_12){-1, 4, false};
    default: return (uvria_FormatoPvr_12){-1, 0, false};
    }
}

static bool pvr_valido(const uvria_ArquivoPvr_12 *arquivo, int32_t bytes)
{
    if ((uint32_t)bytes < 0x34 || (arquivo->cabecalho != 0x34 && arquivo->cabecalho != 0x38)) return false;
    int32_t total = bytes - (int32_t)arquivo->cabecalho;
    if (total < 1 || (uint32_t)total != arquivo->bytes_dados || arquivo->assinatura != 0x21525650) return false;
    uint32_t tipo = arquivo->marcas & 0xfe;
    if ((arquivo->marcas & 0x200) && tipo != 0x18) return false;
    return tipo != 0x18 || arquivo->largura == arquivo->altura;
}

static void parte_ao_meio(uvria_Textura_12 *textura)
{
    textura->largura >>= 1;
    textura->altura >>= 1;
    textura->largura_real = (float)textura->largura;
    textura->altura_real = (float)textura->altura;
    --textura->niveis;
}

/* _Z7LoadPvrPKviRK18CXGSTexLoadOptionsb @003cdbcc : guarda: níveis descartados além do fim do arquivo
*/
uvria_Textura_12 *uvria_LoadPvr(const uvria_ArquivoPvr_12 *dados, int32_t bytes, const uvria_OpcoesTextura_12 *opcoes, bool ignorado)
{
    (void)ignorado;
    if (!pvr_valido(dados, bytes)) return 0;
    uvria_Textura_12 *textura = uvria_novo(sizeof *textura, 0, 0);
    uvria_CXGSTexture_cria(textura);
    if (dados->cabecalho == 0x38) {
        textura->sobra_x = dados->sobra_x;
        textura->sobra_y = dados->sobra_y;
    }
    uvria_FormatoPvr_12 formato = formato_pvr(dados->marcas & 0xff, dados->alfa != 0);
    if (formato.bytes_pixel == 0) return 0;
    if (formato.formato >= 0) textura->formato = formato.formato;
    textura->largura = (uint16_t)dados->largura;
    textura->largura_real = (float)dados->largura;
    textura->altura = (uint16_t)dados->altura;
    textura->altura_real = (float)dados->altura;
    textura->niveis = (int32_t)((uint32_t)dados->niveis + 1);

    int32_t minimo = formato.comprimido ? 8 : 1, inicio = (int32_t)dados->cabecalho, restam = bytes - inicio;
    for (int32_t i = 0; i < opcoes->descartar_niveis; ++i) {
        if (textura->niveis < 2 || textura->largura <= minimo || textura->altura <= minimo) break;
        int32_t nivel = formato.comprimido ? uvria_GetCompressedImageSize_IPhone(textura->formato, textura->largura, textura->altura)
                                           : formato.bytes_pixel * textura->largura * textura->altura;
        parte_ao_meio(textura);
        if (nivel < 0 || nivel > restam) return 0;
        inicio += nivel;
        restam -= nivel;
    }
    const uint8_t *arquivo = (const uint8_t *)dados;
    uint8_t *copia = uvria_novo_vetor((uint32_t)restam, 0, 0);
    if (!copia) return 0;
    __builtin_memcpy(copia, &arquivo[inicio], (size_t)restam);
    textura->dados = copia;
    uvria_CXGSTexture_ApplyTexLoadOptions(textura, opcoes);
    uvria_CXGSTexture_RebuildMipMaps(textura, -1);
    return textura;
}

/* O arquivo inteiro como bytes; fora dele tudo é zero. */
typedef struct { const uint8_t *bytes; uint32_t total; } uvria_Bytes_12;

static uint32_t um(const uvria_Bytes_12 *a, uint32_t i) { return i < a->total ? a->bytes[i] : 0; }
static uint32_t dois(const uvria_Bytes_12 *a, uint32_t i) { return um(a, i) | um(a, i + 1) << 8; }
static uint32_t tres(const uvria_Bytes_12 *a, uint32_t i) { return dois(a, i) | um(a, i + 2) << 16; }
static uint32_t quatro(const uvria_Bytes_12 *a, uint32_t i) { return tres(a, i) | um(a, i + 3) << 24; }

typedef struct { uint32_t mascara; int32_t desloca; } uvria_CanalBmp_12;

/* Leva a máscara para o byte baixo e conta quantas casas ela andou. */
static uvria_CanalBmp_12 canal_da_mascara(uint32_t mascara)
{
    uvria_CanalBmp_12 canal = {mascara, 0};
    while (canal.mascara != 0 && (canal.mascara & ~0x7fu) != 0x80) {
        if (canal.mascara > 0x80) { canal.mascara >>= 1; ++canal.desloca; }
        else { canal.mascara <<= 1; --canal.desloca; }
    }
    return canal;
}

static uint32_t aplica_canal(uvria_CanalBmp_12 canal, uint32_t valor)
{
    return canal.mascara & (canal.desloca < 0 ? valor << -canal.desloca : valor >> canal.desloca);
}

typedef struct {
    uvria_Bytes_12 arquivo;
    int32_t largura, altura, bits, cores;
    uint32_t paleta, posicao;                /* onde começam, dentro do arquivo */
    uvria_CanalBmp_12 canais[3];
    uint32_t valor;                          /* o pixel de 16 bits só troca a metade de baixo */
} uvria_LeitorBmp_12;

static void prepara_canais(uvria_LeitorBmp_12 *leitor, bool com_mascaras)
{
    static const uvria_CanalBmp_12 de_16[3] = {{0xf8, -3}, {0xf8, 2}, {0xf8, 7}}, de_32[3] = {{0xff, 0}, {0xff, 8}, {0xff, 16}};
    for (int32_t i = 0; i < 3; ++i) {
        if (com_mascaras) leitor->canais[i] = canal_da_mascara(quatro(&leitor->arquivo, leitor->paleta + (uint32_t)i * 4));
        else leitor->canais[i] = leitor->bits == 16 ? de_16[i] : de_32[i];
    }
}

/* Pixel de 1, 2 ou 4 bits: o primeiro fica na parte alta do byte. */
static uint32_t cor_miuda(const uvria_LeitorBmp_12 *leitor, uint32_t x)
{
    uint32_t bits = (uint32_t)leitor->bits, indice = 0;
    if (bits == 1 || bits == 2 || bits == 4) {
        uint32_t byte = um(&leitor->arquivo, leitor->posicao + x * bits / 8);
        indice = byte >> (8 - bits - x * bits % 8) & ((1u << bits) - 1);
    }
    return tres(&leitor->arquivo, leitor->paleta + indice * 4) | UVRIA_ALFA_CHEIO;
}

static uint32_t cor_de_8(uvria_LeitorBmp_12 *leitor)
{
    int32_t indice = (int32_t)um(&leitor->arquivo, leitor->posicao++);
    if (indice >= leitor->cores) return (uint32_t)leitor->cores - 1;
    return tres(&leitor->arquivo, leitor->paleta + (uint32_t)indice * 4) | UVRIA_ALFA_CHEIO;
}

static uint32_t cor_com_canais(uvria_LeitorBmp_12 *leitor)
{
    if (leitor->bits == 16) leitor->valor = (leitor->valor & 0xffff0000u) | dois(&leitor->arquivo, leitor->posicao);
    else leitor->valor = quatro(&leitor->arquivo, leitor->posicao);
    leitor->posicao += (uint32_t)leitor->bits / 8;
    leitor->valor = aplica_canal(leitor->canais[0], leitor->valor) | aplica_canal(leitor->canais[1], leitor->valor) << 8
                  | aplica_canal(leitor->canais[2], leitor->valor) << 16 | UVRIA_ALFA_CHEIO;
    return leitor->valor;
}

static uint32_t proxima_cor(uvria_LeitorBmp_12 *leitor, int32_t x)
{
    if (leitor->bits == 8) return cor_de_8(leitor);
    if (leitor->bits < 8) return cor_miuda(leitor, (uint32_t)x);
    if (leitor->bits != 24) return cor_com_canais(leitor);
    leitor->posicao += 3;
    return tres(&leitor->arquivo, leitor->posicao - 3) | UVRIA_ALFA_CHEIO;
}

static void pixels_bmp(uvria_LeitorBmp_12 *leitor, uvria_Escritor_12 *escritor)
{
    int32_t bytes_linha = leitor->bits * leitor->largura / 8, sobra = (4 - bytes_linha % 4) % 4;
    for (int32_t linha = leitor->altura - 1; linha >= 0; --linha) {
        for (int32_t x = 0; x < leitor->largura; ++x) escritor->vt->pixel(escritor, proxima_cor(leitor, x), linha, x);
        if (leitor->bits < 8 && leitor->largura > 0) leitor->posicao += (uint32_t)bytes_linha;
        leitor->posicao += (uint32_t)sobra;
    }
}

/* _Z12LoadBmpData2PKviRK18CXGSTexLoadOptionsb @003ca2a8 : guarda: arquivo cortado e profundidade que não existe em BMP.
 * Trecho morto 0x3ca570: máscara que vira zero no meio do ajuste. Uma máscara diferente de zero sempre para entre 0x80 e 0xff antes disso.
*/
uvria_Textura_12 *uvria_LoadBmpData2(const uvria_ArquivoBmp_12 *dados, int32_t bytes, const uvria_OpcoesTextura_12 *opcoes, bool ignorado)
{
    (void)ignorado;
    if (!dados || bytes == 0 || dados->assinatura_b != 'B' || dados->assinatura_m != 'M') return 0;
    if ((uint32_t)bytes < 0x36) return 0;
    uint32_t compressao = dados->compressao | (uint32_t)dados->compressao_alta << 16;
    if (compressao != 0 && compressao != 3) return 0;
    uvria_LeitorBmp_12 leitor = {.arquivo = {(const uint8_t *)dados, (uint32_t)bytes}, .bits = dados->bits};
    if (leitor.bits > 8 && leitor.bits != 16 && leitor.bits != 24 && leitor.bits != 32) return 0;
    leitor.largura = (int32_t)(dados->largura | (uint32_t)dados->largura_alta << 16);
    leitor.altura = (int32_t)(dados->altura | (uint32_t)dados->altura_alta << 16);
    leitor.posicao = dados->inicio | (uint32_t)dados->inicio_alto << 16;
    leitor.paleta = (dados->bytes_info | (uint32_t)dados->bytes_info_alto << 16) + 14;

    uvria_Escritor_12 *escritor = uvria_CXGSTextureData_CreateTextureWriter(opcoes, leitor.largura, leitor.altura, leitor.bits == 16, true);
    if (leitor.bits <= 8) {
        leitor.cores = (int32_t)(dados->cores | (uint32_t)dados->cores_altas << 16);
        if (leitor.cores == 0) leitor.cores = 1 << leitor.bits;
    } else if (leitor.bits != 24) {
        prepara_canais(&leitor, compressao == 3);
    }
    pixels_bmp(&leitor, escritor);
    return uvria_CXGSTextureData_ReleaseTextureWriter(escritor);
}

/* Cor de 5 bits por canal, azul embaixo. */
static uint32_t cor_555(uint32_t valor)
{
    uint32_t azul = valor & 0x1f, verde = valor >> 5 & 0x1f, vermelho = valor >> 10 & 0x1f;
    return tres_cores(vermelho << 3 | vermelho >> 2, verde << 3 | verde >> 2, azul << 3 | azul >> 2);
}

static bool tga_valido(const uvria_ArquivoTga_12 *dados)
{
    if ((dados->tipo & 0xf) == 0) return false;
    if ((dados->tipo & 3) == 3) {
        if (dados->tem_paleta || dados->bits != 8) return false;
    } else {
        if ((dados->tipo & 1) != (dados->tem_paleta != 0)) return false;
        uint8_t bits = dados->tipo & 1 ? dados->bits_paleta : dados->bits;
        if (bits != 16 && bits != 24 && bits != 32) return false;
    }
    if (dados->inicio_paleta || dados->inicio_paleta_alto || (dados->cores | dados->cores_altas << 8) > 256) return false;
    return dados->origem_x != 1 && dados->origem_y != 1;
}

/* Lê um valor de 8, 16, 24 ou 32 bits; outra profundidade vale zero. */
static uint32_t valor_tga(const uvria_Bytes_12 *arquivo, uint32_t posicao, int32_t bits)
{
    switch (bits) {
    case 8: return um(arquivo, posicao);
    case 16: return dois(arquivo, posicao);
    case 24: return tres(arquivo, posicao);
    case 32: return quatro(arquivo, posicao);
    default: return 0;
    }
}

static uint32_t cor_tga(uint32_t valor, int32_t bits)
{
    if (bits == 24) return valor | UVRIA_ALFA_CHEIO;
    return bits == 16 ? cor_555(valor) : valor;
}

typedef struct {
    uvria_Bytes_12 arquivo;
    uint32_t posicao;
    int32_t bits;
    bool compactado, pacote_novo;
    uint8_t pacote;                          /* faltam nele (7 bits) e, no bit alto, se o pixel se repete */
} uvria_LeitorTga_12;

static uint32_t proximo_tga(uvria_LeitorTga_12 *leitor)
{
    if (leitor->compactado && leitor->pacote_novo) leitor->pacote = (uint8_t)um(&leitor->arquivo, leitor->posicao++);
    uint32_t valor = valor_tga(&leitor->arquivo, leitor->posicao, leitor->bits);
    bool avanca = true;
    if (leitor->compactado) {
        --leitor->pacote;
        leitor->pacote_novo = (leitor->pacote & 0x7f) == 0x7f;
        avanca = leitor->pacote_novo || !(leitor->pacote & 0x80);
    }
    if (avanca) leitor->posicao += (uint32_t)leitor->bits / 8;
    return cor_tga(valor, leitor->bits);
}

/* _Z12LoadTgaData2PKviRK18CXGSTexLoadOptionsb @003cdf68 : guarda: arquivo cortado e cor fora da paleta.
 * O TGA em tons de cinza passa pela paleta, que nele nunca é lida: a original pinta com lixo da pilha e aqui sai zero.
*/
uvria_Textura_12 *uvria_LoadTgaData2(const uvria_ArquivoTga_12 *dados, int32_t bytes, const uvria_OpcoesTextura_12 *opcoes, bool ignorado)
{
    (void)ignorado;
    if (!dados || bytes == 0 || !tga_valido(dados)) return 0;
    uvria_LeitorTga_12 leitor = {.arquivo = {(const uint8_t *)dados, (uint32_t)bytes}, .bits = dados->bits,
                                 .compactado = (dados->tipo & 8) != 0, .pacote_novo = true};
    leitor.posicao = 18u + dados->bytes_nome;

    bool com_paleta = dados->tipo & 1, cinza = (dados->tipo & 3) == 3;
    int32_t cores = dados->cores | dados->cores_altas << 8, bits_cor = com_paleta ? dados->bits_paleta : dados->bits;
    uint32_t paleta[256];
    for (int32_t i = 0; i < 256; ++i) paleta[i] = 0;
    if (com_paleta && !cinza) {
        for (int32_t i = 0; i < cores; ++i)
            paleta[i] = cor_tga(valor_tga(&leitor.arquivo, leitor.posicao + (uint32_t)(i * bits_cor / 8), bits_cor), bits_cor);
        leitor.posicao += (uint32_t)(cores * bits_cor / 8);
    }
    uvria_Escritor_12 *escritor = uvria_CXGSTextureData_CreateTextureWriter(opcoes, dados->largura, dados->altura,
                                                                            !cinza && bits_cor == 16, cinza || bits_cor != 32);
    for (int32_t linha = dados->altura - 1; linha >= 0; --linha)
        for (int32_t x = 0; x < dados->largura; ++x) {
            uint32_t cor = proximo_tga(&leitor);
            if (com_paleta) cor = cor < 256 ? paleta[cor] : 0;
            escritor->vt->pixel(escritor, cor, linha, x);
        }
    return termina(escritor, opcoes);
}

UVRIA_JOGO(png_create_read_struct) extern void *uvria_png_create_read_struct(const char *versao, void *erros, void *falha, void *aviso);
UVRIA_JOGO(png_create_info_struct) extern void *uvria_png_create_info_struct(void *png);
UVRIA_JOGO(png_destroy_read_struct) extern void uvria_png_destroy_read_struct(void **png, void **info, void **fim);
UVRIA_JOGO(longjmp) extern void uvria_longjmp(void *volta, int32_t valor);
UVRIA_JOGO(png_set_longjmp_fn) extern void *uvria_png_set_longjmp_fn(void *png, void (*salto)(void *volta, int32_t valor), size_t bytes);
UVRIA_JOGO(setjmp) extern int32_t uvria_setjmp(void *volta) __attribute__((returns_twice));
UVRIA_JOGO(_Z14PNG_FillBufferP14png_struct_defPhj) extern void uvria_PNG_FillBuffer(void *png, uint8_t *destino, unsigned n);
UVRIA_JOGO(png_set_read_fn) extern void uvria_png_set_read_fn(void *png, uvria_FontePng_12 *fonte, void (*le)(void *png, uint8_t *destino, unsigned n));
UVRIA_JOGO(png_set_sig_bytes) extern void uvria_png_set_sig_bytes(void *png, int32_t bytes);
UVRIA_JOGO(png_read_png) extern void uvria_png_read_png(void *png, void *info, int32_t transforma, void *parametros);
UVRIA_JOGO(png_get_rows) extern uvria_LinhaPng_12 **uvria_png_get_rows(void *png, void *info);
UVRIA_JOGO(png_get_bit_depth) extern uint8_t uvria_png_get_bit_depth(void *png, void *info);
UVRIA_JOGO(png_get_channels) extern uint8_t uvria_png_get_channels(void *png, void *info);
UVRIA_JOGO(png_get_image_width) extern uint32_t uvria_png_get_image_width(void *png, void *info);
UVRIA_JOGO(png_get_image_height) extern uint32_t uvria_png_get_image_height(void *png, void *info);
UVRIA_JOGO(png_get_rowbytes) extern size_t uvria_png_get_rowbytes(void *png, void *info);
UVRIA_JOGO(png_get_PLTE) extern uint32_t uvria_png_get_PLTE(void *png, void *info, uvria_PaletaPng_12 **paleta, int32_t *total);

typedef struct {
    uvria_LinhaPng_12 **linhas;
    int32_t bits, canais, largura, altura, bytes_linha, bits_pixel;
    const uvria_PaletaPng_12 *paleta;
    int32_t cores;
} uvria_LeitorPng_12;

static uint32_t cor_da_paleta(const uvria_LeitorPng_12 *leitor, uint32_t indice)
{
    if (!leitor->paleta || indice > 255) return UVRIA_ALFA_CHEIO;
    const uvria_CorPng_12 *cor = &leitor->paleta->cores[indice];
    return tres_cores(cor->vermelho, cor->verde, cor->azul);
}

/* Todos os pixels de 32 bits têm alfa cheio? */
static bool png_opaco(const uvria_LeitorPng_12 *leitor)
{
    for (int32_t y = 0; y < leitor->altura; ++y)
        for (int32_t x = 0; x < leitor->largura; ++x)
            if (leitor->linhas[y]->pontos[x * 4 + 3] != 0xff) return false;
    return true;
}

/* Vários índices de paleta em cada byte, o primeiro na parte alta. */
static void png_indices_miudos(const uvria_LeitorPng_12 *leitor, uvria_Escritor_12 *escritor)
{
    int32_t por_byte = leitor->largura / leitor->bytes_linha, passo = leitor->canais * leitor->bits;
    if (por_byte == 0) return;
    for (int32_t y = 0; y < leitor->altura; ++y) {
        int32_t byte = 0, ultimo = 0;
        for (int32_t x = 0; x < leitor->largura; ++x) {
            int32_t desloca = (por_byte - 1 - x % por_byte) * passo, atual = x * passo >> 3;
            if (atual > ultimo) { ultimo = atual; ++byte; }
            uint32_t valor = desloca < 32 ? (uint32_t)leitor->linhas[y]->pontos[byte] >> desloca : 0;
            escritor->vt->pixel(escritor, cor_da_paleta(leitor, valor & ((1u << leitor->bits) - 1)), y, x);
        }
    }
}

static void png_copia_linhas(const uvria_LeitorPng_12 *leitor, uvria_Escritor_12 *escritor)
{
    for (int32_t y = 0; y != leitor->altura; ++y) {
        uint32_t *destino = escritor->vt->linha(escritor, y);
        __builtin_memcpy(destino, leitor->linhas[y]->pontos, (size_t)(uint32_t)leitor->largura * 4);
    }
}

static uint32_t cor_png(const uvria_LeitorPng_12 *leitor, const uint8_t *p, int32_t x)
{
    switch (leitor->bits_pixel) {
    case 8: return leitor->cores ? cor_da_paleta(leitor, p[x]) : tres_cores(p[x], p[x], p[x]);
    case 16: return (tres_cores(p[x * 2], p[x * 2], p[x * 2]) & ~UVRIA_ALFA_CHEIO) | (uint32_t)p[x * 2 + 1] << 24;
    case 24: return tres_cores(p[x * 3], p[x * 3 + 1], p[x * 3 + 2]);
    default: return (tres_cores(p[x * 4], p[x * 4 + 1], p[x * 4 + 2]) & ~UVRIA_ALFA_CHEIO) | (uint32_t)p[x * 4 + 3] << 24;
    }
}

static void png_pixels(const uvria_LeitorPng_12 *leitor, uvria_Escritor_12 *escritor)
{
    for (int32_t y = 0; y != leitor->altura; ++y)
        for (int32_t x = 0; x != leitor->largura; ++x)
            escritor->vt->pixel(escritor, leitor->bits_pixel < 8 ? cor_da_paleta(leitor, 0) : cor_png(leitor, leitor->linhas[y]->pontos, x), y, x);
}

static uvria_Textura_12 *textura_do_png(void *png, void *info, const uvria_OpcoesTextura_12 *opcoes)
{
    uvria_LeitorPng_12 leitor;
    uvria_PaletaPng_12 *paleta = 0;
    leitor.linhas = uvria_png_get_rows(png, info);
    leitor.bits = uvria_png_get_bit_depth(png, info);
    leitor.canais = uvria_png_get_channels(png, info);
    if (leitor.bits > 8) return 0;
    leitor.largura = (int32_t)uvria_png_get_image_width(png, info);
    leitor.altura = (int32_t)uvria_png_get_image_height(png, info);
    leitor.bytes_linha = (int32_t)uvria_png_get_rowbytes(png, info);
    leitor.cores = 0;
    uvria_png_get_PLTE(png, info, &paleta, &leitor.cores);
    leitor.paleta = paleta;
    if (leitor.largura == 0 || leitor.bytes_linha == 0) return 0;
    leitor.bits_pixel = leitor.bytes_linha / leitor.largura * 8;

    bool colorido = leitor.bits_pixel == 32;
    uvria_Escritor_12 *escritor = uvria_CXGSTextureData_CreateTextureWriter(opcoes, leitor.largura, leitor.altura,
                                                                            leitor.bits_pixel == 16, !colorido || png_opaco(&leitor));
    if (leitor.bits == 1 || leitor.bits == 2 || (leitor.bits == 4 && leitor.cores > 0)) png_indices_miudos(&leitor, escritor);
    else if (colorido && escritor->vt->linha(escritor, 0)) png_copia_linhas(&leitor, escritor);
    else png_pixels(&leitor, escritor);
    return termina(escritor, opcoes);
}

uvria_Textura_12 *uvria_LoadPng(const uvria_ArquivoPng_12 *dados, int32_t bytes, const uvria_OpcoesTextura_12 *opcoes, bool ignorado)
{
    (void)ignorado;
    if (!dados || bytes == 0) return 0;
    void *png = uvria_png_create_read_struct("1.6.17", 0, 0, 0), *info;
    if (!png) return 0;
    info = uvria_png_create_info_struct(png);
    if (!info) {
        uvria_png_destroy_read_struct(&png, 0, 0);
        return 0;
    }
    uvria_Textura_12 *textura = 0;
    if (uvria_setjmp(uvria_png_set_longjmp_fn(png, uvria_longjmp, 256)) == 0) {
        uvria_FontePng_12 fonte = {dados};
        uvria_png_set_read_fn(png, &fonte, uvria_PNG_FillBuffer);
        uvria_png_set_sig_bytes(png, 0);
        uvria_png_read_png(png, info, 0, 0);
        textura = textura_do_png(png, info, opcoes);
    }
    uvria_png_destroy_read_struct(&png, &info, 0);
    return textura;
}
