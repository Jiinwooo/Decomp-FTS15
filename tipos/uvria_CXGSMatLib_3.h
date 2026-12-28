/* Biblioteca de materiais: materiais lidos do arquivo, instâncias por formato de vértice e estado das cenas. */
#ifndef UVRIA_CXGSMATLIB_3_H
#define UVRIA_CXGSMATLIB_3_H
#include "uvria_CXGSMaterial_3.h"
#include "uvria_CXGSMemPool_Resizing.h"

typedef struct uvria_CXGSTexture uvria_CXGSTexture;
typedef struct { uint8_t desconhecido_00[8]; uvria_CXGSTexture *textura; uint8_t desconhecido_0c[0x8c]; } uvria_EntradaTextura_mat;
typedef struct { uvria_EntradaTextura_mat *entradas; int32_t total, capacidade; } uvria_GestorTexturas_mat;
UVRIA_TAMANHO32(uvria_EntradaTextura_mat, 0x98);

/* Constante do shader: de onde vem o valor (tipo) e onde ela fica guardada quando é do próprio desenho. */
typedef struct {
    const char *nome;
    uint32_t desconhecido_04;
    uint32_t tipo;
    uint8_t formato, linhas;
    uint16_t guarda;
    uvria_Cor4_mat valor;
} uvria_ConstanteMat_3;
UVRIA_TAMANHO32(uvria_ConstanteMat_3, 0x20);
UVRIA_LAYOUT32(uvria_ConstanteMat_3, guarda, 0xe);
/* Em que registrador do shader de vértice e do de pixel a constante entra. 0xff (-1) é nenhum. */
typedef struct { int8_t vertice, pixel; uint8_t desconhecido_02[2]; } uvria_ParRegistros_3;
enum { UVRIA_SEM_REGISTRO = -1 };
/* tipo 0: textura própria do material; 1: textura dada pelo jogo; 2 a 11: camada do CXGSMaterial. */
typedef struct {
    int32_t registrador;
    uint32_t tipo;
    const char *nome;
    int32_t textura;
    int32_t repeticao;
} uvria_TexturaMat_3;
UVRIA_TAMANHO32(uvria_TexturaMat_3, 20);
/* Estado do OpenGL pedido pelo material. O segundo número de cada par nunca é lido. */
typedef struct { uint32_t valor, reserva; } uvria_EstadoGL_3;
typedef struct {
    const char *nome;
    uint32_t chave;
    uvria_InstanciaMatLib_3 *primeira;
    int32_t *binarios;
    int32_t n_constantes;
    uvria_ConstanteMat_3 *constantes;
    uvria_ParRegistros_3 *registradores;
    int32_t n_texturas;
    uvria_TexturaMat_3 *texturas;
    uint32_t desconhecido_24;
    uvria_EstadoGL_3 mistura, equacao, origem, destino, equacao_alfa, origem_alfa;
    uint32_t destino_alfa, modo_corte, corte;
} uvria_MatLib_3;
struct uvria_InstanciaMatLib_3 {
    uvria_MatLib_3 *material;
    uvria_InstanciaMatLib_3 *proxima;
    int32_t referencias, formato;
    int32_t shaders[4];     /* na original a quantidade é a de passes da biblioteca */
};
typedef struct { int32_t tipo; uint32_t dados[4]; } uvria_VerticeMat_3;
UVRIA_TAMANHO_FIXO(uvria_VerticeMat_3, 20);
typedef struct { uvria_VerticeMat_3 *itens; int32_t total; } uvria_FormatosMat_3;
/* Programa compilado. Os dois últimos campos lembram os endereços da primeira vez, e servem de número dele. */
typedef struct { const void *vertice, *pixel, *numero_vertice, *numero_pixel; } uvria_BinarioShader_3;
typedef struct { int32_t vertice, pixel; } uvria_TamanhoShader_3;
typedef struct { uint16_t opcoes; uint8_t ligadas, luzes; uint32_t palavras[81]; } uvria_CenaMat_3;
typedef struct { int32_t cena, indice; } uvria_EstadoCena_3;
typedef void (*uvria_AvisoTextura_3)(const uvria_MatLib_3 *material, int32_t registrador, uvria_CXGSTexture **textura, void *ctx);
typedef void (*uvria_AvisoConstante_3)(const uvria_MatLib_3 *material, const uvria_ConstanteMat_3 *constante, uvria_Cor4_mat *valor, void *ctx);
typedef void (*uvria_AvisoEstado_3)(const uvria_MatLib_3 *material, int32_t qual, uint32_t *valor, void *ctx);
typedef struct { uvria_AvisoTextura_3 textura; uvria_AvisoConstante_3 constante; uvria_AvisoEstado_3 estado; void *ctx; } uvria_AvisosMat_3;

UVRIA_LAYOUT32(uvria_MatLib_3, texturas, 0x20);
UVRIA_LAYOUT32(uvria_MatLib_3, mistura, 0x28);
UVRIA_LAYOUT32(uvria_MatLib_3, corte, 0x60);
UVRIA_LAYOUT32(uvria_InstanciaMatLib_3, shaders, 0x10);
#endif
