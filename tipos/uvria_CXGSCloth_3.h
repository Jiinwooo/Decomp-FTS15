/* Tecido simulado: partículas em grade, molas, triângulos e o contato com os corpos rígidos. */
#ifndef UVRIA_CXGSCLOTH_3_H
#define UVRIA_CXGSCLOTH_3_H
#include "uvria_CXGSTextureManager.h"
#include "uvria_pontos.h"
typedef struct uvria_MundoTecido_3 uvria_MundoTecido_3;
typedef struct uvria_MolaTecido_3 uvria_MolaTecido_3;
typedef struct {
    uvria_CXGSVector32 posicao, velocidade, gravidade;
    uint8_t desconhecido_24[16 + UVRIA_PONTEIROS(1)];
    float massa, arrasto, passo, raio;
    uint32_t material;
    uint8_t desconhecido_48, fixa, especial, desconhecido_4b[5];
    uvria_CXGSVector32 gravidade_passo;
    float arrasto_passo, inverso_massa, inverso_passo;
} uvria_ParticulaTecido_3;
typedef struct { uvria_ParticulaTecido_3 *item; } uvria_PtrParticula_3;
typedef struct { uvria_MolaTecido_3 *item; } uvria_PtrMola_3;
typedef struct {
    uvria_CXGSVector32 normal;
    uint8_t eixo, desconhecido_0d;
    uint16_t material;
    float projecao[10];
    uvria_ParticulaTecido_3 *cantos[3];
    int32_t indice;
} uvria_TrianguloTecido_3;
typedef struct { uvria_TrianguloTecido_3 *item; } uvria_PtrTriangulo_3;
typedef struct { uvria_CXGSVector32 centro; float raio, raio2; } uvria_EsferaTecido_3;
typedef struct { uvria_CXGSVector32 posicao, normal; float u, v; } uvria_VerticeTecido_3;
typedef struct { uint16_t valor; } uvria_IndiceTecido_3;
typedef struct {
    uvria_CXGSVector32 ponto, normal;
    float profundidade;
    uvria_TrianguloTecido_3 *triangulo;
    uint16_t material, desconhecido_22;
} uvria_ContatoTecido_3;
typedef struct { uint8_t desconhecido_00[0x2c]; float raio; uint8_t desconhecido_30[0xd8 + UVRIA_PONTEIROS(14)]; } uvria_CascoTecido_3;
typedef struct {
    uvria_CXGSVector32 posicao;
    float orientacao[4];
    uvria_CXGSVector32 velocidade, angular, gravidade;
    float desconhecido_40[6], arrasto, desconhecido_5c, passo;
    uvria_CXGSVector32 deslocamento_modelo;
    uvria_CascoTecido_3 casco;
    uint8_t desconhecido_178[0x61];
    bool pede_precalc;
    uint8_t desconhecido_1da[2];
    float inverso_massa;
    uvria_CXGSVector32 gravidade_passo;
    float inverso_inercia, desconhecido_1f0[3], limite_passo;
} uvria_CorpoTecido_3;
typedef void (*uvria_AvisoTecido_3)(uvria_CXGSVector32 impulso, uvria_CXGSVector32 ponto, uvria_CorpoTecido_3 *corpo, void *contexto, uint16_t material);
typedef struct uvria_Tecido_3 {
    uvria_MundoTecido_3 *mundo;
    float passo;
    uvria_IndiceTecido_3 *indices;
    uvria_VerticeTecido_3 *vertices;
    int32_t total_indices;
    uvria_CXGSTexture *textura;
    int32_t shader;
    float passo_u, passo_v;
    uvria_TrianguloTecido_3 *triangulos;
    uvria_PtrTriangulo_3 *lista;
    bool colide, usa_vento, desconhecido_2e, desconhecido_2f;
    int32_t colunas, linhas;
    float raio, arrasto, viscosidade;
    uvria_EsferaTecido_3 esfera;
    uvria_CXGSVector32 vel_min, vel_max, caixa_min, caixa_max;
    uvria_PtrParticula_3 *particulas;
    int32_t total_particulas;
    uvria_PtrMola_3 *molas;
    int32_t total_molas;
    uvria_AvisoTecido_3 aviso;
    void *contexto;
} uvria_Tecido_3;
UVRIA_TAMANHO32(uvria_ParticulaTecido_3, 0x68);
UVRIA_LAYOUT32(uvria_ParticulaTecido_3, inverso_massa, 0x60);
UVRIA_LAYOUT32(uvria_TrianguloTecido_3, material, 0xe);
UVRIA_LAYOUT32(uvria_TrianguloTecido_3, cantos, 0x38);
UVRIA_TAMANHO32(uvria_TrianguloTecido_3, 72);
UVRIA_TAMANHO_FIXO(uvria_VerticeTecido_3, 32);
UVRIA_TAMANHO32(uvria_ContatoTecido_3, 36);
UVRIA_LAYOUT32(uvria_CorpoTecido_3, arrasto, 0x58);
UVRIA_LAYOUT32(uvria_CorpoTecido_3, casco, 0x70);
UVRIA_LAYOUT32(uvria_CorpoTecido_3, pede_precalc, 0x1d9);
UVRIA_LAYOUT32(uvria_CorpoTecido_3, inverso_inercia, 0x1ec);
UVRIA_LAYOUT32(uvria_CorpoTecido_3, limite_passo, 0x1fc);
UVRIA_LAYOUT32(uvria_Tecido_3, lista, 0x28);
UVRIA_LAYOUT32(uvria_Tecido_3, esfera, 0x44);
UVRIA_LAYOUT32(uvria_Tecido_3, vel_max, 0x64);
UVRIA_LAYOUT32(uvria_Tecido_3, particulas, 0x88);
UVRIA_LAYOUT32(uvria_Tecido_3, contexto, 0x9c);
extern float sqrtf(float);
#endif
