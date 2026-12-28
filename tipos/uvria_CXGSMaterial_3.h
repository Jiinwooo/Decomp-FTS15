/* Material com todos os campos usados para criar texturas e shaders e para aplicar no desenho. */
#ifndef UVRIA_CXGSMATERIAL_3_H
#define UVRIA_CXGSMATERIAL_3_H
#include "uvria_fts15_tipos.h"
enum { UVRIA_MAX_CAMADAS = 4, UVRIA_SEM_TEXTURA = 0xffff };
typedef struct { float x, y, z, w; } uvria_Cor4_mat;
typedef struct { char nome[64]; } uvria_NomeCamada_3;
typedef struct uvria_InstanciaMatLib_3 uvria_InstanciaMatLib_3;
typedef struct {
    char nome[64 + UVRIA_PONTEIROS(1)];
    uint32_t chave, n_camadas;
    uint32_t tipos[UVRIA_MAX_CAMADAS];
    uvria_NomeCamada_3 texturas[UVRIA_MAX_CAMADAS];
    uint32_t opcoes;
    uvria_Cor4_mat difusa, ambiente, brilho;
    bool cor, normal;
    uint8_t reserva_18e[2];
    uint32_t formato;
    bool usa_alfa, usa_relevo, usa_soma;
    uint8_t reserva_197;
    void (*troca_textura)(int32_t unidade, uint16_t textura);
    bool pronto;
    uint8_t reserva_19d;
    uint16_t unidades[UVRIA_MAX_CAMADAS];
    uint8_t reserva_1a6[2];
    int32_t shader_vertice, shader_pixel;
    uvria_InstanciaMatLib_3 *instancia;
    void *usuario;
} uvria_CXGSMaterial_3;
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, tipos, 0x48);
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, opcoes, 0x158);
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, cor, 0x18c);
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, usa_alfa, 0x194);
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, unidades, 0x19e);
UVRIA_LAYOUT32(uvria_CXGSMaterial_3, shader_vertice, 0x1a8);
UVRIA_TAMANHO32(uvria_CXGSMaterial_3, 0x1b8);
#endif
