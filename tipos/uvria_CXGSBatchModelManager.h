/* Lotes de modelos e três listas de vértices alternadas. */
#ifndef UVRIA_CXGSBATCHMODELMANAGER_H
#define UVRIA_CXGSBATCHMODELMANAGER_H
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSIndexList.h"
#include "uvria_CXGSTexture.h"
typedef struct uvria_GestorLotesModelo uvria_GestorLotesModelo;
typedef struct uvria_LoteModelo uvria_LoteModelo;
struct uvria_LoteModelo {
    char nome[64]; uint32_t id; bool opcao; uint8_t desconhecido_45[3];
    float uv[4]; uint32_t flags_uv; uvria_CXGSTexture *texturas[5];
    uint16_t *destinos[3]; int capacidade; uvria_CXGSIndexList *listas[3];
    int atual,inicio,usados,desconhecido_98;
    uvria_GestorLotesModelo *gestor; uvria_LoteModelo *origem;
    int etapas,materiais[3],modos_profundidade[3];
    bool gravar_profundidade[3]; uint8_t desconhecido_c3;
    int pendentes,total_comandos;
    /* Fila de comandos: números (0, início, quantos; ou 0x80000000|etapa) e endereços de textura. */
    void *comandos[64];
    int total_constantes; uint32_t ids[3]; float constantes[3][4];
};
struct uvria_GestorLotesModelo {
    uint8_t desconhecido_00[8]; uvria_LoteModelo **lotes; uint32_t total; uint8_t desconhecido_10[4];
    uvria_CXGSMatrix32 matriz; uint8_t desconhecido_54[4]; int total_vertices; int desenhos; uint8_t desconhecido_60[16];
    int atual; uint8_t desconhecido_74[4]; uvria_CXGSVertexList *listas[3]; uint8_t *destinos[3];
};
UVRIA_LAYOUT32(uvria_LoteModelo,destinos,0x70);
UVRIA_LAYOUT32(uvria_LoteModelo,listas,0x80);
UVRIA_LAYOUT32(uvria_LoteModelo,pendentes,0xc4);
UVRIA_LAYOUT32(uvria_LoteModelo,total_constantes,0x1cc);
UVRIA_TAMANHO32(uvria_LoteModelo,0x20c);
UVRIA_LAYOUT32(uvria_GestorLotesModelo,destinos,0x84);
#endif
