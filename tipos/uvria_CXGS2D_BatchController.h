/* Contêineres de primitivas 2D e ordem em que serão enviados à GPU. */
#ifndef UVRIA_CXGS2D_BATCHCONTROLLER_H
#define UVRIA_CXGS2D_BATCHCONTROLLER_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_Caixa2D uvria_Caixa2D;
typedef struct { uvria_Caixa2D *(*destroi)(uvria_Caixa2D *); void (*apaga)(uvria_Caixa2D *); void (*enviar)(uvria_Caixa2D *); void (*limpar)(uvria_Caixa2D *,bool); } uvria_Caixa2DVT;
struct uvria_Caixa2D { const uvria_Caixa2DVT *vt; unsigned primitiva; bool enviado,pendente; uint8_t desconhecido_0a[2]; char *dados;
    uint32_t capacidade,deslocamento,usados,reservados,passo,formato; int mistura; };
typedef struct { uint32_t indice; } uvria_OrdemCaixa;
typedef struct {
    void *vt; uvria_Caixa2D **caixas; uvria_OrdemCaixa *ordem;
    uint16_t na_ordem,linhas,triangulos; uint8_t desconhecido_12[2];
    void *textura; int mistura; bool com_textura; uint8_t desconhecido_1d;
    uint16_t caixa_textura,proxima,total; uint8_t desconhecido_24[24]; uint32_t envios;
} uvria_Controlador2D;
UVRIA_LAYOUT32(uvria_Controlador2D,envios,0x3c);
UVRIA_LAYOUT32(uvria_Caixa2D,passo,0x20);
#endif

