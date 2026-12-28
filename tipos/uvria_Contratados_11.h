/* Tipos de CCompCoaches e CCompAgents (FTS15): os treinadores e o agente que se contrata na carreira. */
#ifndef UVRIA_CONTRATADOS_11_H
#define UVRIA_CONTRATADOS_11_H
#include "uvria_fts15_tipos.h"

enum { UVRIA_ATRIBUTOS_DO_TREINADOR = 6, UVRIA_TREINADORES = 5, UVRIA_AGENTES_A_VENDA = 8 };
enum { UVRIA_AGENTE_ESPECIAL = 3 };     /* sai de graça */
enum { UVRIA_AGENTE_DISPENSADO = -100, UVRIA_SEM_AGENTE = -1, UVRIA_PAIS_NENHUM = 0x88 };
typedef struct {
    bool usado;
    uvria_letra nome[130];              /* 2 */
    uint8_t atributos[UVRIA_ATRIBUTOS_DO_TREINADOR];        /* 0x106 */
    uint16_t preco;                     /* 0x10c */
    uint8_t contrato;                   /* em temporadas */
    bool ja_treinou;                    /* 0x10f: nesta semana */
} uvria_Treinador_11;                   /* TCoachInfo */
UVRIA_LAYOUT_FIXO(uvria_Treinador_11, atributos, 0x106);
UVRIA_TAMANHO_FIXO(uvria_Treinador_11, 0x110);
typedef struct {
    uvria_Treinador_11 meus[UVRIA_TREINADORES], a_venda[UVRIA_TREINADORES];
    uvria_Treinador_11 *escolhido;      /* 0xaa0 */
} uvria_CCompCoaches;
UVRIA_TAMANHO32(uvria_CCompCoaches, 0xaa4);

typedef struct {
    bool usado;
    uvria_letra nome[131];              /* 2 */
    int32_t nivel, pais;                /* 0x108 */
} uvria_Agente_11;                      /* TAgentInfo */
UVRIA_TAMANHO_FIXO(uvria_Agente_11, 0x110);
typedef struct { uvria_Agente_11 meu, a_venda[UVRIA_AGENTES_A_VENDA]; } uvria_CCompAgents;
#endif
