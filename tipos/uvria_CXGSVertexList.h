/* Lista de vértices: disposição do buffer, escrita de atributos e desenho. */
#ifndef UVRIA_CXGS_VERTEX_LIST_H
#define UVRIA_CXGS_VERTEX_LIST_H
#include "uvria_pontos.h"
typedef struct uvria_CXGSVertexList uvria_CXGSVertexList;
typedef struct {
    uvria_CXGSVertexList *(*destroi)(uvria_CXGSVertexList *);
    void (*destroi_e_apaga)(uvria_CXGSVertexList *);
    void (*Empty)(uvria_CXGSVertexList *);
    int (*InsertIntoDisplayList)(uvria_CXGSVertexList *,uint16_t *,int,const uvria_CXGSMatrix32 *);
    bool (*AtEnd)(const uvria_CXGSVertexList *);
    void *(*ReserveVertex)(uvria_CXGSVertexList *,int);
    void (*RemoveVertex)(uvria_CXGSVertexList *,int);
    int (*AddElementStart)(uvria_CXGSVertexList *);
} uvria_CXGSVertexList_vt;
struct uvria_CXGSVertexList {
    const uvria_CXGSVertexList_vt *vt;
    uint8_t desconhecido_04[8];
    int primitiva; unsigned formato; uint8_t desconhecido_14[4 + UVRIA_PONTEIROS(1)];
    int mistura; uint8_t desconhecido_1c[8]; int modo_buffer;
    bool dono_dados, dono_material; uint8_t desconhecido_2a[2]; int material;
    uint8_t desconhecido_30[4]; void *auxiliar; int total; uint8_t desconhecido_3c[8]; int bytes_usados;
    uint8_t desloc_uv, desloc_cor, desloc_normal, desloc_posicao, desconhecido_4c[6];
    uint8_t atributos, escritos; int capacidade, passo;
    uint8_t *dados, *cursor;
};
UVRIA_LAYOUT32(uvria_CXGSVertexList,material,0x2c);
UVRIA_LAYOUT32(uvria_CXGSVertexList,auxiliar,0x34);
UVRIA_LAYOUT32(uvria_CXGSVertexList,desloc_uv,0x48);
UVRIA_LAYOUT32(uvria_CXGSVertexList,escritos,0x53);
UVRIA_LAYOUT32(uvria_CXGSVertexList,cursor,0x60);
#endif

