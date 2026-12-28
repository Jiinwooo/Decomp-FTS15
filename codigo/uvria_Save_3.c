/* Grava uma textura do jogo como imagem PNG. */
#include "uvria_CXGSTexture_3.h"
typedef struct { void *ponto; } uvria_LinhaPng_3;
typedef struct { long registros[256 / sizeof(long)]; } uvria_Volta_3;
UVRIA_JOGO(png_create_write_struct) extern void *uvria_png_create_write_struct(const char *versao, void *erro, void *ao_errar, void *ao_avisar);
UVRIA_JOGO(png_create_info_struct) extern void *uvria_png_create_info_struct(void *png);
UVRIA_JOGO(png_destroy_write_struct) extern void uvria_png_destroy_write_struct(void **png, void **info);
UVRIA_JOGO(png_set_longjmp_fn) extern uvria_Volta_3 *uvria_png_set_longjmp_fn(void *png, void (*volta)(uvria_Volta_3 *, int), size_t bytes);
UVRIA_JOGO(png_set_write_fn) extern void uvria_png_set_write_fn(void *png, void *arquivo, void (*grava)(void *, uint8_t *, uint32_t), void (*descarrega)(void *));
UVRIA_JOGO(png_set_IHDR) extern void uvria_png_set_IHDR(void *png, void *info, uint32_t largura, uint32_t altura, int bits, int cores, int entrelaca, int comprime, int filtra);
UVRIA_JOGO(png_set_PLTE) extern void uvria_png_set_PLTE(void *png, void *info, const uint8_t *cores, int quantas);
UVRIA_JOGO(png_set_rows) extern void uvria_png_set_rows(void *png, void *info, uvria_LinhaPng_3 *linhas);
UVRIA_JOGO(png_write_png) extern void uvria_png_write_png(void *png, void *info, int transforma, void *reserva);
UVRIA_JOGO(setjmp) extern __attribute__((returns_twice)) int uvria_setjmp(uvria_Volta_3 *);
extern void longjmp(uvria_Volta_3 *, int);
UVRIA_JOGO(_Z15user_write_dataP14png_struct_defPhj) extern void uvria_user_write_data(void *png, uint8_t *dados, uint32_t tamanho);
UVRIA_JOGO(_Z15user_flush_dataP14png_struct_def) extern void uvria_user_flush_data(void *png);
UVRIA_JOGO(_Z15XGSTex_Conv8888ji) extern uint32_t uvria_XGSTex_Conv8888(uint32_t cor, int formato);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN11CXGSTextureC1Eiiii13EXGSMemHeapIDb) extern uvria_Textura_3 *uvria_CXGSTexture_cria_dimensoes(uvria_Textura_3 *este, int32_t largura, int32_t altura, int32_t niveis, int32_t formato, int32_t heap, bool opcao);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_Textura_3 *uvria_CXGSTexture_destroi(uvria_Textura_3 *);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uint8_t *uvria_CXGSTexture_GetPixel(const uvria_Textura_3 *, int x, int y);
UVRIA_JOGO(_ZN11CXGSTexture9LoadPixelEPhib) extern uint32_t uvria_CXGSTexture_LoadPixel(const uvria_Textura_3 *, const uint8_t *ponto, int x, bool bruto);
UVRIA_JOGO(_ZN11CXGSTexture10StorePixelEPhjib) extern void uvria_CXGSTexture_StorePixel(uvria_Textura_3 *, uint8_t *ponto, uint32_t cor, int x, bool bruto);
enum { UVRIA_PNG_CORES = 2, UVRIA_PNG_PALETA = 3, UVRIA_PNG_CORES_ALFA = 6 };

static uint8_t *paleta_png(const uvria_Textura_3 *t, int32_t quantas, bool *serve)
{                                   /* o PNG só leva a paleta quando nenhuma cor é transparente */
    uint8_t *cores = uvria_novo_vetor((uint64_t)(uint32_t)quantas * 3 >> 32 ? UINT32_MAX : (uint32_t)quantas * 3, 0, 0);
    *serve = true;
    for (int32_t i = 0; i < quantas; i++) {
        uint32_t cor = t->formato_paleta == 3 ? ((const uint32_t *)t->paleta)[i] : uvria_XGSTex_Conv8888(((const uint16_t *)t->paleta)[i], t->formato_paleta);
        if (cor < 0xff000000u) {
            *serve = false;
            break;
        }
        cores[i * 3] = (uint8_t)(cor >> 16);
        cores[i * 3 + 1] = (uint8_t)(cor >> 8);
        cores[i * 3 + 2] = (uint8_t)cor;
    }
    return cores;
}
static uvria_Textura_3 *aberta(const uvria_Textura_3 *t)
{                                   /* cópia de 32 bits, ponto a ponto */
    uvria_Textura_3 *nova = uvria_novo(sizeof *nova, 0, 0);
    uvria_CXGSTexture_cria_dimensoes(nova, t->largura, t->altura, 1, 3, 0, false);
    for (int y = 0; y < t->altura; y++)
        for (int x = 0; x < t->largura; x++) {
            uint32_t bruta = uvria_CXGSTexture_LoadPixel(t, uvria_CXGSTexture_GetPixel(t, x, y), x, true);
            uint32_t cor = uvria_XGSTex_Conv8888(bruta, t->paleta ? t->formato_paleta : t->formato);
            uvria_CXGSTexture_StorePixel(nova, uvria_CXGSTexture_GetPixel(nova, x, y), cor, x, false);
        }
    return nova;
}

/* _Z13SavePngToFileP11CXGSTextureP8CXGSFile22EXGSTextureSaveQuality @003efce8
 * : 97%: a original repete na paleta a tabela de bits de todos os formatos, mas ali só chegam o 4 e o 5; o resto dela é código morto.

 *        ret(uvria_setjmp)=0,0,0,0,1 ret(uvria_XGSTex_Conv8888)=0xff123456,0xffabcdef,0xff000000,-1,0xffeeddcc,0x12345678 */
bool uvria_SavePngToFile(uvria_Textura_3 *textura, void *arquivo)
{
    if (!textura->dados) return false;
    void *png = uvria_png_create_write_struct("1.6.17", 0, 0, 0), *info;
    if (!png) return false;
    info = uvria_png_create_info_struct(png);
    if (!info) {
        uvria_png_destroy_write_struct(&png, 0);
        return false;
    }
    if (uvria_setjmp(uvria_png_set_longjmp_fn(png, longjmp, sizeof(uvria_Volta_3)))) {
        uvria_png_destroy_write_struct(&png, &info);
        return false;
    }
    uvria_png_set_write_fn(png, arquivo, uvria_user_write_data, uvria_user_flush_data);

    uint8_t *cores = 0;
    int32_t quantas = 0;
    bool com_paleta = false;
    if ((textura->formato & ~1) == 4) {
        quantas = (int32_t)((uint32_t)textura->bytes_paleta << 3) / uvria_bits_por_ponto_3(textura->formato_paleta);
        cores = paleta_png(textura, quantas, &com_paleta);
    }
    uvria_Textura_3 *origem = textura;
    if (com_paleta) {
        uvria_png_set_IHDR(png, info, textura->largura, textura->altura, uvria_bits_por_ponto_3(textura->formato), UVRIA_PNG_PALETA, 0, 0, 0);
        uvria_png_set_PLTE(png, info, cores, quantas);
    } else {
        int32_t formato = textura->paleta ? textura->formato_paleta : textura->formato;
        uvria_png_set_IHDR(png, info, textura->largura, textura->altura, 8, formato ? UVRIA_PNG_CORES_ALFA : UVRIA_PNG_CORES, 0, 0, 0);
        if (uvria_bits_por_ponto_3(formato) != 32 || textura->paleta) origem = aberta(textura);
    }
    uvria_LinhaPng_3 *linhas = uvria_novo_vetor(textura->altura * sizeof *linhas, 0, 0);
    for (int y = 0; y < textura->altura; y++) linhas[y].ponto = uvria_CXGSTexture_GetPixel(origem, 0, y);
    uvria_png_set_rows(png, info, linhas);
    uvria_png_write_png(png, info, 0, 0);
    uvria_png_destroy_write_struct(&png, &info);
    if (cores) uvria_apaga_vetor(cores);
    if (origem != textura && origem) {
        uvria_CXGSTexture_destroi(origem);
        uvria_apaga(origem);
    }
    if (linhas) uvria_apaga_vetor(linhas);
    return true;
}
