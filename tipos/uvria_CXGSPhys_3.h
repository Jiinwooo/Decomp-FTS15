/* Mundo de física por inteiro (0x170 bytes) e parâmetros do tecido. */
#ifndef UVRIA_CXGSPHYS_3_H
#define UVRIA_CXGSPHYS_3_H
#include "uvria_CXGSPhys.h"
#include "uvria_CXGSKDTree.h"
/* A física divide o espaço em casas que se repetem de duas em duas; cada casa guarda os números dos corpos ativos dela. */
struct uvria_Corpo_3;
struct uvria_Particula_3;
struct uvria_Tecido_3;
typedef struct { int32_t corpo; } uvria_ItemCelula_3;
typedef struct { uvria_ItemCelula_3 *itens; int32_t total; uint32_t capacidade; } uvria_CelulaFisica_3;
typedef struct {
    void *arvore;
    uvria_CXGSVector32 vento;
    float passo, tempo_pedido, tempo_feito;
    uint8_t desconhecido_1c[4]; int64_t passos_feitos;
    const uvria_MatFisico *materiais; int32_t total_materiais;
    struct uvria_Corpo_3 **corpos, **corpos_ativos; int32_t total_corpos, total_corpos_ativos, max_corpos;                  /* 0x30 */
    struct uvria_Particula_3 **particulas, **particulas_ativas; int32_t total_particulas, total_particulas_ativas, max_particulas;     /* 0x44 */
    struct uvria_Particula_3 **particulas_soltas; int32_t total_particulas_soltas;
    void **molas, **molas_ativas; int32_t total_molas, total_molas_ativas, max_molas;                       /* 0x60 */
    struct uvria_Tecido_3 **tecidos, **tecidos_ativos; int32_t total_tecidos, total_tecidos_ativos, max_tecidos;             /* 0x74 */
    uint8_t desconhecido_88[0x10c - 0x88];
    uvria_CelulaFisica_3 grade[2][2][2];                                /* 0x10c: x, y, z */
    float casas_por_metro;
} uvria_MundoFisico_3;
UVRIA_LAYOUT32(uvria_MundoFisico_3, particulas, 0x44);
UVRIA_LAYOUT32(uvria_MundoFisico_3, tecidos, 0x74);
UVRIA_TAMANHO32(uvria_MundoFisico_3, 0x170);
typedef struct {
    float caixa[6]; void *vertices; void **triangulos; void *lista; void *nos; const void *origem; uint32_t *indices;
    int32_t total, desconhecido_34;
} uvria_ArvoreColisao_3;
UVRIA_TAMANHO32(uvria_ArvoreColisao_3, 0x38);
typedef struct {
    uvria_CXGSVector32 quina[4];
    float desconhecido_30;
    uint8_t desconhecido_34, desconhecido_35, desconhecido_36, desconhecido_37, desconhecido_38, desconhecido_39;
    const char *textura;                                /* 0x3c */
    float largura, altura;                              /* 0x40 */
    float desconhecido_48, desconhecido_4c, desconhecido_50, desconhecido_54, desconhecido_58;
    int32_t desconhecido_5c[8];
    uvria_CXGSVector32 gravidade;                       /* 0x7c */
} uvria_ConfigTecido_3;
UVRIA_LAYOUT32(uvria_ConfigTecido_3, textura, 0x3c);
UVRIA_LAYOUT32(uvria_ConfigTecido_3, gravidade, 0x7c);
UVRIA_TAMANHO32(uvria_ConfigTecido_3, 0x88);
#endif
