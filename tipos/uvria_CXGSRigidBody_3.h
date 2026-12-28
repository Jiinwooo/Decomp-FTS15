/* Corpo rígido e partícula da física com todos os campos nomeados, e as contas de vetor que os dois usam. */
#ifndef UVRIA_CXGSRIGIDBODY_3_H
#define UVRIA_CXGSRIGIDBODY_3_H
#include "uvria_CXGSHull_3.h"
#include "uvria_CXGSPhys_3.h"
typedef struct uvria_Corpo_3 uvria_Corpo_3;
/* Quem escuta o choque devolve quanto do empurrão vale (1 = tudo). */
typedef float (*uvria_AvisoChoque_3)(uvria_CXGSVector32 empurrao, uvria_CXGSVector32 ponto, uvria_Corpo_3 *outro, void *contexto, uint16_t material);
struct uvria_Corpo_3 {
    uvria_CXGSVector32 posicao;
    float orientacao[4];                                                /* 0xc: x, y, z, w */
    uvria_CXGSVector32 velocidade, giro, gravidade;                     /* 0x1c */
    uvria_CXGSVector32 ponto_arrasto;                                   /* 0x40 */
    float atrito, inercia, massa, arrasto, arrasto_vertical, passo;     /* 0x4c */
    uvria_CXGSVector32 deslocamento_modelo;
    uvria_CXGSHull_3 casco;                                             /* 0x70 */
    bool dorme; uint8_t renderiza; bool colide, limita; uint8_t desconhecido_17c[4];       /* 0x178 */
    uvria_CXGSVector32 velocidade_media, giro_medio;                    /* 0x180 */
    uvria_CXGSVector32 mudanca, mudanca_por_choque, velocidade_anterior; /* 0x198 */
    uvria_CXGSVector32 afasta;                                          /* 0x1bc: sai de dentro do que bateu */
    float coef_parede, coef_corpo, coef_quique;                         /* 0x1c8 */
    int32_t material;
    bool colide_cenario, pede_precalc; uint8_t desconhecido_1da[2];
    float inverso_massa;                                                /* 0x1dc */
    uvria_CXGSVector32 gravidade_passo;
    float inverso_inercia, giro_parede, giro_corpo, arrasto_passo, limite_passo, limite_passo2;      /* 0x1ec */
    uvria_CXGSVector32 impulso, impulso_anterior, impulso_extra;        /* 0x204 */
    float tranco, tempo_choque, tempo_parede, tempo_livre;              /* 0x228 */
    bool andou; uint8_t desconhecido_239[3];
    uvria_CelulaFisica_3 *celula;                                       /* 0x23c */
    uint32_t desconhecido_240;
    uvria_AvisoChoque_3 aviso; void *contexto_aviso;                    /* 0x244 */
    void (*antes)(void *contexto); void *contexto_antes;                /* 0x24c */
};
UVRIA_LAYOUT32(uvria_Corpo_3, casco, 0x70);
UVRIA_LAYOUT32(uvria_Corpo_3, dorme, 0x178);
UVRIA_LAYOUT32(uvria_Corpo_3, afasta, 0x1bc);
UVRIA_LAYOUT32(uvria_Corpo_3, inverso_massa, 0x1dc);
UVRIA_LAYOUT32(uvria_Corpo_3, impulso, 0x204);
UVRIA_LAYOUT32(uvria_Corpo_3, celula, 0x23c);
UVRIA_TAMANHO32(uvria_Corpo_3, 0x254);
typedef struct uvria_Particula_3 {
    uvria_CXGSVector32 posicao, velocidade, gravidade, preso_em;        /* preso_em: lugar no corpo, quando presa */
    uvria_Corpo_3 *corpo;                                               /* 0x30 */
    float massa, arrasto, passo, raio, quique;
    bool solta, colide; uint8_t desconhecido_4a[2]; bool pede_precalc;  /* 0x48 */
    uvria_CXGSVector32 gravidade_passo;                                 /* 0x50 */
    float arrasto_passo, inverso_massa, inverso_passo;
} uvria_Particula_3;
UVRIA_LAYOUT32(uvria_Particula_3, corpo, 0x30);
UVRIA_LAYOUT32(uvria_Particula_3, solta, 0x48);
UVRIA_LAYOUT32(uvria_Particula_3, gravidade_passo, 0x50);
UVRIA_TAMANHO32(uvria_Particula_3, 0x68);

/* A ordem das contas é a da original: não juntar nem reordenar. */
static inline uvria_CXGSVector32 uvria_v3_mais(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x + b.x, a.y + b.y, a.z + b.z}; }
static inline uvria_CXGSVector32 uvria_v3_menos(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (uvria_CXGSVector32){a.x - b.x, a.y - b.y, a.z - b.z}; }
static inline uvria_CXGSVector32 uvria_v3_vezes(uvria_CXGSVector32 a, float k) { return (uvria_CXGSVector32){a.x * k, a.y * k, a.z * k}; }
static inline uvria_CXGSVector32 uvria_v3_oposto(uvria_CXGSVector32 a) { return (uvria_CXGSVector32){-a.x, -a.y, -a.z}; }
static inline uvria_CXGSVector32 uvria_v3_cruz(uvria_CXGSVector32 a, uvria_CXGSVector32 b)
{
    return (uvria_CXGSVector32){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
static inline float uvria_v3_ponto(uvria_CXGSVector32 a, uvria_CXGSVector32 b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
/* Quanto o giro do corpo cede quando empurrado nesse braço e nessa direção. */
static inline float uvria_cede_giro(uvria_CXGSVector32 braco, uvria_CXGSVector32 direcao, float inverso_inercia)
{
    return uvria_v3_ponto(uvria_v3_cruz(uvria_v3_vezes(uvria_v3_cruz(braco, direcao), inverso_inercia), braco), direcao);
}
static inline float uvria_modulo(float x) { return __builtin_fabsf(x); }
static inline bool uvria_v3_passa_de(uvria_CXGSVector32 a, float folga) { return uvria_modulo(a.x) > folga || uvria_modulo(a.y) > folga || uvria_modulo(a.z) > folga; }
/* Atrito: tira do empurrão o que freia o deslizamento, sem passar do limite. */
static inline float uvria_freia(float freio, float limite)
{
    if (freio < 0.0f) freio = 0.0f;
    return freio > limite ? limite : freio;
}
#endif
