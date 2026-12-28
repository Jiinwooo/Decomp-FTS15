/* Modelo inteiro: malhas do arquivo, malhas na placa de vídeo, animação, pesos e blocos extras. */
#ifndef UVRIA_CXGSMODEL_INTEIRO_3_H
#define UVRIA_CXGSMODEL_INTEIRO_3_H
#include "uvria_CXGSModel_3.h"
#include "uvria_CXGSAnim_3.h"
/* Um trecho de triângulos de um material dentro da malha da placa. */
typedef struct { uint16_t transparente, material; int32_t desenhos; uvria_TrechoIndices_3 *lista; } uvria_GrupoPlaca_3;
typedef struct {
    uint16_t copia; uint8_t desconhecido_02[14];
    uint32_t marcas;                                                    /* 0x10: 1 anda com um osso, 8 pele */
    float caixa[6]; int32_t bytes_vertices, bytes_indices;
    void *descritor; int32_t n_grupos; uvria_GrupoPlaca_3 *grupos;      /* 0x34 */
    uint16_t passo; uint8_t tem_matriz, desconhecido_43;
    uint32_t reservas[2];                                               /* 0x44: vértices e índices no OpenGL */
    uvria_CXGSMatrix32 matriz; float constantes[4]; void *vertices;     /* 0x4c */
} uvria_MalhaDesenho_3;
UVRIA_LAYOUT_FIXO(uvria_MalhaDesenho_3, marcas, 0x10);      /* o começo vem cru do arquivo, sem ponteiro */
UVRIA_LAYOUT32(uvria_MalhaDesenho_3, descritor, 0x34);
UVRIA_LAYOUT32(uvria_MalhaDesenho_3, tem_matriz, 0x42);
UVRIA_LAYOUT32(uvria_MalhaDesenho_3, matriz, 0x4c);
UVRIA_TAMANHO32(uvria_MalhaDesenho_3, 0xa0);
typedef struct { uint8_t desconhecido_00[8]; void *vertices; } uvria_PesosMalha_3;
typedef struct { char nome[32]; } uvria_Nome_3;
/* Blocos extras do arquivo. As listas deles são da própria estrutura. */
typedef struct { uint8_t desconhecido_00[0x2c]; void *lista_a, *lista_b; uint32_t desconhecido_34; } uvria_ExtraA_3;
typedef struct { uint8_t desconhecido_00[0x40]; int32_t quadros; uint32_t desconhecido_44, *listas[3]; uint32_t desconhecido_54; } uvria_ExtraB_3;
typedef struct { uint8_t desconhecido_00[0x24]; void *lista; uint32_t desconhecido_28; } uvria_ExtraC_3;
typedef struct { uint8_t desconhecido_00[0x28]; void *lista_a, *lista_b; uint32_t desconhecido_30; } uvria_ExtraD_3;
UVRIA_TAMANHO32(uvria_ExtraA_3, 0x38);
UVRIA_TAMANHO32(uvria_ExtraB_3, 0x58);
UVRIA_TAMANHO32(uvria_ExtraC_3, 0x2c);
UVRIA_TAMANHO32(uvria_ExtraD_3, 0x34);
/* Cada parte do arquivo começa com o tipo e o tamanho dela, contando estes 8 bytes. */
typedef struct { int16_t tipo; uint16_t desconhecido_02; int32_t bytes; } uvria_Parte_3;
typedef struct { uvria_Parte_3 parte; uint8_t dados[0x50 + UVRIA_PONTEIROS(2)]; } uvria_Colisao_3;
typedef struct { uvria_Parte_3 parte; uint8_t dados[0x54]; } uvria_Marcador_3;
typedef struct { uint8_t dados[20]; } uvria_Visibilidade_3;
typedef struct { void *dados; uint16_t ossos; uint8_t desconhecido_06[2]; } uvria_OssosMalha_3;
typedef void (*uvria_AvisoOsso_3)(uvria_CXGSMatrix32 *matriz, const uvria_Nome_3 *nome, int32_t osso, void *ctx);

/* A lista da animação muda com o tipo. 0: matrizes prontas; 1 e 4: amostras; 2 e 3: um uvria_OssoAnim_3 por osso.
 * Aqui os três aparecem lado a lado, só para a prova; o código olha o começo com o tipo certo. */
enum { UVRIA_OSSOS_PROVA = 3, UVRIA_ANTES_AMOSTRAS = 240 };
typedef struct {
    uvria_OssoAnim_3 ossos[UVRIA_OSSOS_PROVA];
    uint8_t folga[UVRIA_ANTES_AMOSTRAS - UVRIA_OSSOS_PROVA * sizeof(uvria_OssoAnim_3)];
    float amostras[360];
} uvria_ListaAnim_3;
UVRIA_TAMANHO_FIXO(uvria_ListaAnim_3, 1680);
enum { UVRIA_ANIM_MATRIZES, UVRIA_ANIM_AMOSTRAS, UVRIA_ANIM_OSSOS, UVRIA_ANIM_OSSO_UNICO, UVRIA_ANIM_HIERARQUIA };
typedef struct { uint32_t tipo; uint8_t desconhecido_04[8]; uvria_ListaAnim_3 *lista; int32_t ossos; } uvria_AnimModelo_3;
UVRIA_LAYOUT32(uvria_AnimModelo_3, lista, 0xc);

typedef struct {
    const void *vt;
    int32_t passo; uint32_t formato;
    uvria_MalhaDesenho_3 **placa;
    uint8_t desconhecido_10[4];
    uint32_t passes, passes_ligados;                                    /* 0x14: 2 opaco, 1 transparente */
    int32_t modo, shader;
    bool dono, copia; uint8_t desconhecido_26[2];
    float tempo; uint32_t estado; float desconhecido_30; int32_t desconhecido_34;
    uvria_AnimModelo_3 **animacoes; uvria_CXGSMatrix32 **matrizes;      /* 0x38 */
    float duracao, inverso; uint8_t repete, desconhecido_49[3]; float escala, segundos;
    int32_t quadros; float quadro;
    uvria_OssosMalha_3 *ossos; uvria_Nome_3 **nomes_ossos, **nomes_malhas;   /* 0x5c */
    bool dono_animacoes; uint8_t desconhecido_69[3];
    uvria_PesosMalha_3 *pesos; uvria_HierarquiaAnim_3 **hierarquias; void *mistura;     /* 0x6c */
    uvria_AvisoOsso_3 aviso_osso; void *ctx_aviso;                      /* 0x78 */
    uint16_t total, n_colisoes, n_marcadores, desconhecido_86;
    uvria_MalhaModelo_3 **malhas;                                       /* 0x88 */
    uint32_t desconhecido_8c; uvria_Colisao_3 *colisoes;
    float *pontos_colisao; uint16_t *faces_colisao; uvria_Marcador_3 *marcadores; uint8_t desconhecido_a0[12];
    void **lista_ac;
    uvria_ExtraA_3 *extra_a; uvria_ExtraB_3 *extra_b; uvria_ExtraC_3 *extra_c; uvria_ExtraD_3 *extra_d;
    int32_t n_extra_a, n_extra_b, n_extra_c, n_extra_d;                 /* 0xc0 */
    uint32_t *bloco_b; uint32_t itens_bloco_b; uvria_Visibilidade_3 *visibilidade;          /* 0xd0 */
    uint32_t marcas; float raio, menor[3], maior[3], escalas[2], vetores[2][4];
    float escala_a, vetor_c[4], escala_b, vetor_d[4], escala_c, vetor_e[4], escala_d;
    int32_t espelha; uint32_t desconhecido_168; void *lista_16c;        /* 0x164 */
    uint8_t desconhecido_170[8], cor, desconhecido_179[3];
} uvria_ModeloInteiro_3;
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, passes, 0x14);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, dono, 0x24);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, animacoes, 0x38);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, ossos, 0x5c);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, dono_animacoes, 0x68);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, aviso_osso, 0x78);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, total, 0x80);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, malhas, 0x88);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, lista_ac, 0xac);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, bloco_b, 0xd0);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, marcas, 0xdc);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, espelha, 0x164);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, lista_16c, 0x16c);
UVRIA_LAYOUT32(uvria_ModeloInteiro_3, cor, 0x178);
#endif
