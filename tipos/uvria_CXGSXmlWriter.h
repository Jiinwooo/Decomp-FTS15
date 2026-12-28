/* Documento rapidxml, árvore de nós e reserva inicial do escritor. */
#ifndef UVRIA_CXGSXMLWRITER_H
#define UVRIA_CXGSXMLWRITER_H
#include "uvria_CXmlUtil.h"
#include "uvria_CXGSFile.h"
typedef struct uvria_NoXml_writer uvria_NoXml_writer;
typedef struct uvria_AtributoXml_writer uvria_AtributoXml_writer;
typedef struct {
    char *nome, *valor;
    uintptr_t tamanho_nome, tamanho_valor;
    uvria_NoXml_writer *pai;
} uvria_BaseXml_writer;
struct uvria_AtributoXml_writer {
    uvria_BaseXml_writer base;
    uvria_AtributoXml_writer *anterior, *proximo;
};
struct uvria_NoXml_writer {
    uvria_BaseXml_writer base;
    uint32_t tipo;
    uvria_NoXml_writer *primeiro_filho, *ultimo_filho;
    uvria_AtributoXml_writer *primeiro_atributo, *ultimo_atributo;
    uvria_NoXml_writer *anterior, *proximo;
};
typedef struct uvria_BlocoXml_writer { struct uvria_BlocoXml_writer *anterior; } uvria_BlocoXml_writer;
typedef struct {
    uvria_BlocoXml_writer *bloco;       /* o último pedido; o primeiro é a própria reserva */
    uint8_t *livre, *fim;
    uvria_BlocoXml_writer reserva;
    uint8_t resto[65536 - sizeof(uvria_BlocoXml_writer)];
    void *(*alocar)(uint32_t);
    void (*liberar)(void *);
} uvria_PoolXml_writer;
typedef struct {
    uvria_NoXml_writer no;
    uvria_PoolXml_writer pool;
} uvria_DocumentoXml_writer;
struct uvria_CXGSXmlWriter {
    uvria_DocumentoXml_writer *documento;
    uvria_NoXml_writer *raiz;
};
UVRIA_LAYOUT32(uvria_NoXml_writer, primeiro_filho, 0x18);
UVRIA_LAYOUT32(uvria_NoXml_writer, proximo, 0x2c);
UVRIA_LAYOUT32(uvria_DocumentoXml_writer, pool, 0x30);
UVRIA_LAYOUT32(uvria_DocumentoXml_writer, pool.reserva, 0x3c);
UVRIA_LAYOUT32(uvria_DocumentoXml_writer, pool.liberar, 0x10040);
UVRIA_TAMANHO32(uvria_DocumentoXml_writer, 0x10044);
#endif
