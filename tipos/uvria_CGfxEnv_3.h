/* Estádio: modelos carregados, objetos espalhados, catálogo de seções e a tabela fixa de arquibancadas. */
#ifndef UVRIA_CGFXENV_3_H
#define UVRIA_CGFXENV_3_H
#include "uvria_CXGSTexture.h"
#include "uvria_pontos.h"
#define UVRIA_SECOES 10             /* oito em volta do campo, o entorno e o exterior */
#define UVRIA_CATALOGOS 6           /* canto, fundo, lateral, exterior, entorno e decoração */
#define UVRIA_MAX_MODELOS 32
#define UVRIA_DESCRICOES 153
typedef struct { uvria_CXGSTexture *padrao, *assentos, *decoracao, *decoracao_1; } uvria_TexturasSecao_3;
typedef struct { uint8_t desconhecido_00[0x40 + UVRIA_PONTEIROS(1)]; uint32_t nome; uint8_t desconhecido_44[0x58 - 0x44]; char textura[32]; } uvria_MaterialEnv_3;
typedef struct { uint16_t desconhecido_0, material; } uvria_GrupoMaterialEnv_3;
typedef struct { uint8_t desconhecido_00[0x3c + UVRIA_PONTEIROS(1)]; uvria_GrupoMaterialEnv_3 *grupos; } uvria_MateriaisEnv_3;
typedef struct { uint8_t desconhecido_00[0xc + UVRIA_PONTEIROS(1)]; uvria_MateriaisEnv_3 **materiais; uint8_t desconhecido_10[0x80 - 0x10 + UVRIA_PONTEIROS(10)]; uint16_t malhas; } uvria_MalhasEnv_3;
UVRIA_LAYOUT32(uvria_MalhasEnv_3, malhas, 0x80);
typedef struct {
    uvria_MalhasEnv_3 *modelo; float escala, raio, raio_plano;
    char nome[32]; int32_t materiais_decorados;
    uvria_TexturasSecao_3 texturas; uint32_t cor; uint8_t secao, desconhecido_49[3];       /* 0x34 */
    uvria_CXGSVector32 centro;                                                              /* 0x4c */
} uvria_ModeloEnv_3;
UVRIA_LAYOUT32(uvria_ModeloEnv_3, texturas, 0x34);
UVRIA_LAYOUT32(uvria_ModeloEnv_3, centro, 0x4c);
UVRIA_TAMANHO32(uvria_ModeloEnv_3, 0x58);
typedef struct { int32_t modelo, x, y, z; uint32_t marcas; int32_t angulo_base; float escala; int32_t angulo; uvria_CXGSMatrix32 matriz; } uvria_ObjetoEnv_3;
UVRIA_TAMANHO_FIXO(uvria_ObjetoEnv_3, 0x60);
typedef struct {                    /* TEnvModelDescription */
    uint32_t tipo; char nome[32]; uint8_t desconhecido_24[0x44 - 0x24];
    int32_t ordem, capacidade; bool na_loja, ao_sol; uint8_t desconhecido_4e[6];            /* 0x44 */
} uvria_DescricaoEnv_3;
UVRIA_LAYOUT_FIXO(uvria_DescricaoEnv_3, capacidade, 0x48);
UVRIA_TAMANHO_FIXO(uvria_DescricaoEnv_3, 0x54);
typedef struct { char nome[32]; int32_t capacidade; uvria_DescricaoEnv_3 *descricao; } uvria_OpcaoEnv_3;
typedef struct { int32_t numero, quantas; char letras[16]; } uvria_NumeroSecao_3;
typedef struct { char letra; int32_t quantos; uvria_NumeroSecao_3 numeros[16]; } uvria_EstiloSecao_3;
UVRIA_TAMANHO_FIXO(uvria_EstiloSecao_3, 0x188);
typedef struct {
    uvria_OpcaoEnv_3 opcoes[128]; int32_t total;
    int32_t total_estilos; uvria_EstiloSecao_3 estilos[16];                                 /* 0x1404 */
    int32_t menor_capacidade, maior_capacidade;                                             /* 0x2c88 */
} uvria_CatalogoEnv_3;
UVRIA_LAYOUT32(uvria_CatalogoEnv_3, menor_capacidade, 0x2c88);
UVRIA_TAMANHO32(uvria_CatalogoEnv_3, 0x2c90);
typedef struct { uint8_t desconhecido_00[0xe34]; char secoes[UVRIA_SECOES][32]; uint8_t desconhecido_f74[0xfdc - 0xf74]; } uvria_ConfigEnv_3;
typedef struct { int32_t modelo[UVRIA_SECOES], torcida_visitante[UVRIA_SECOES]; } uvria_EstadioEnv_3;
typedef struct { int32_t formato, filtro; uintptr_t opcoes; int32_t descartar; uint8_t ativada, reservar, opcao8, opcao4, marcas, opcao2; int32_t minimo, maximo; } uvria_OpcoesTexEnv_3;
UVRIA_TAMANHO32(uvria_OpcoesTexEnv_3, 0x20);
typedef struct { uint32_t desconhecido_0; uvria_OpcoesTexEnv_3 padrao; } uvria_OpcoesGlobaisEnv_3;
#endif
