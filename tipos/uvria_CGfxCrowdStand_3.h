/* Arquibancada: seções de quatro cantos, fileiras de torcedores e as malhas montadas a partir delas. */
#ifndef UVRIA_CGFXCROWDSTAND_3_H
#define UVRIA_CGFXCROWDSTAND_3_H
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
#include "uvria_pontos.h"
enum { UVRIA_BAIXO_A, UVRIA_BAIXO_B, UVRIA_ALTO_A, UVRIA_ALTO_B, UVRIA_CANTOS };
typedef struct { float u, v; } uvria_UvSombra_3;
typedef struct {
    uvria_CXGSVector32 posicao, desconhecido_0c, fim, desconhecido_24;      /* na altura da cabeça */
    uvria_CXGSVector32 base, desconhecido_3c, fim_base, desconhecido_54;    /* no chão */
    float comprimento;
    int32_t blocos;                                             /* 1, ou 2 quando há uma escada no meio */
} uvria_Fileira_3;
UVRIA_TAMANHO_FIXO(uvria_Fileira_3, 0x68);
typedef struct {
    uvria_CXGSVector32 canto[UVRIA_CANTOS];
    uvria_CXGSVector32 centro, normal;                          /* 0x30 */
    int32_t vertice_alto[2], vertice_baixo[2];                  /* 0x48, na malha do modelo */
    uvria_UvSombra_3 *sombra;                                   /* 0x58 */
    float distancia, raio;
    int32_t primeiro_bloco, blocos;                             /* 0x64 */
    bool visivel;
    int32_t fileiras, lugares, lotacao;                         /* 0x70; lotação em % */
    int32_t lado;                                               /* 0 casa, 1 visitante */
    uvria_Fileira_3 *fileira;
    float desconhecido_84[4];
} uvria_Secao_3;
UVRIA_LAYOUT32(uvria_Secao_3, sombra, 0x58);
UVRIA_LAYOUT32(uvria_Secao_3, fileira, 0x80);
UVRIA_TAMANHO32(uvria_Secao_3, 0x94);
typedef struct { uint32_t passo, quantos; uvria_Secao_3 itens[24]; } uvria_VetorSecoes_3;
typedef struct { int32_t lado; bool dividida; } uvria_DistribuicaoCrowd_3;
typedef struct {
    uvria_CXGSVector32 minimo, maximo;
    float desconhecido_18[6]; bool caixa_pronta;
    uvria_DistribuicaoCrowd_3 distribuicao;                     /* 0x34 */
    uvria_Secao_3 *secoes; int32_t quantas;
    uvria_Fileira_3 *fileiras;
    int32_t capacidade;                                         /* 0x48 */
    uvria_CXGSVertexList *torcida[2]; int32_t vertices[2];      /* 0x4c, um por time */
    uvria_CXGSVertexList *fiscais; int32_t vertices_fiscais;
    int32_t total_fileiras, total_blocos;                       /* 0x64 */
    uint32_t desconhecido_6c;
} uvria_CrowdStand_3;
UVRIA_LAYOUT32(uvria_CrowdStand_3, distribuicao, 0x34);
UVRIA_LAYOUT32(uvria_CrowdStand_3, fiscais, 0x5c);
UVRIA_TAMANHO32(uvria_CrowdStand_3, 0x70);
/* Para lotar de baixo para cima: cada 16 m de altura é um degrau. */
typedef struct { uvria_Secao_3 *secao; float altura; int32_t degrau; } uvria_SecaoOrdenada_3;
UVRIA_LAYOUT32(uvria_SecaoOrdenada_3, altura, 4);
UVRIA_TAMANHO32(uvria_SecaoOrdenada_3, 0xc);
typedef struct { int32_t estado; float fase; uint8_t quadro, desconhecido_09[3]; } uvria_AnimTorcida_3;
typedef struct { uint32_t tipo; char nome[32]; uint8_t desconhecido_24[0x4d - 0x24]; bool ao_sol; uint8_t desconhecido_4e[6]; } uvria_DescCrowd_3;
UVRIA_TAMANHO_FIXO(uvria_DescCrowd_3, 84);
#endif
