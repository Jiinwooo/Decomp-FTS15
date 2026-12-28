/* Fonte de letras em textura, texto já arrumado na tela e o que está no arquivo .fnt. */
#ifndef UVRIA_CXGSFONT2D_3_H
#define UVRIA_CXGSFONT2D_3_H
#include "uvria_CXGSTextureManager.h"
#include "uvria_pontos.h"
#pragma STDC FP_CONTRACT OFF
enum { UVRIA_MAX_LETRAS = 0xc00, UVRIA_INICIO_DE_LINHA = 2, UVRIA_PODE_QUEBRAR = 1 };
typedef struct {
    float largura, avanco;
    uvria_letra letra;
    uint16_t desconhecido_0a;
    float desloc_x, desloc_y, altura;
    float u, v, du, dv;
    uint16_t pagina;
    uint8_t especial, desconhecido_2b;
} uvria_Glifo_3;
typedef struct { uvria_letra valor; } uvria_LetraTexto_3;
typedef int32_t (*uvria_Kerning_3)(uvria_letra anterior, uvria_letra atual);
typedef struct { uvria_Kerning_3 funcao; } uvria_PtrKerning_3;
typedef struct uvria_Fonte_3 uvria_Fonte_3;
typedef struct {
    void *outras[10];
    const uvria_Glifo_3 *(*glifo)(uvria_Fonte_3 *, uint32_t indice);
    int32_t (*achar)(uvria_Fonte_3 *, uvria_letra letra);
} uvria_Fonte_vt_3;
typedef struct { uvria_letra *texto; } uvria_PtrNome_3;
typedef struct { uint16_t largura, largura_total, altura, altura_total; uint8_t desconhecido_08[0x3c + UVRIA_PONTEIROS(2)]; } uvria_PaginaFonte_3;
typedef struct { uvria_PaginaFonte_3 *item; } uvria_PtrPagina_3;
struct uvria_Fonte_3 {
    const uvria_Fonte_vt_3 *vt;
    uvria_PtrNome_3 *nomes;
    int32_t especiais, total, substituto, desconhecido_14;
    float tamanho;
    const uvria_PtrKerning_3 *kerning;
    int32_t espaco, entrelinha;
    bool tem_exclamacao, tem_interrogacao, tem_material;
    int32_t paginas;
    uvria_PtrPagina_3 *texturas;
    uvria_Glifo_3 *glifos;
};
typedef struct { float x, y; const uvria_Glifo_3 *glifo; uint8_t marcas; } uvria_LugarLetra_3;
typedef struct {
    uvria_Fonte_3 *fonte;
    uint16_t alinhamento;
    uint32_t cor, cor_baixo;
    float escala_x, escala_y;
    uint32_t desconhecido_18;
    int32_t material;
    uvria_LugarLetra_3 letras[UVRIA_MAX_LETRAS + 1];
} uvria_Texto_3;
UVRIA_LAYOUT32(uvria_Glifo_3, desloc_x, 0xc);
UVRIA_LAYOUT32(uvria_Glifo_3, pagina, 0x28);
UVRIA_TAMANHO32(uvria_Glifo_3, 0x2c);
UVRIA_LAYOUT32(uvria_Fonte_vt_3, glifo, 0x28);
UVRIA_LAYOUT32(uvria_Fonte_3, kerning, 0x1c);
UVRIA_LAYOUT32(uvria_Fonte_3, tem_material, 0x2a);
UVRIA_TAMANHO32(uvria_Fonte_3, 0x38);
UVRIA_LAYOUT32(uvria_Texto_3, letras, 0x20);
UVRIA_TAMANHO32(uvria_LugarLetra_3, 16);
#endif
