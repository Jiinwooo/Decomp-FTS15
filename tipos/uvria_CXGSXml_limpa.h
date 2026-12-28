/* Fim de um documento rapidxml, igual no leitor e no escritor. */
#ifndef UVRIA_CXGSXML_LIMPA_H
#define UVRIA_CXGSXML_LIMPA_H
#include "uvria_CXGSXmlWriter.h"
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
static void uvria_xml_solta_blocos(uvria_PoolXml_writer *pool)
{
    while (pool->bloco != &pool->reserva) {
        uvria_BlocoXml_writer *b = (void *)((uint8_t *)pool->bloco + (-(uintptr_t)pool->bloco & (sizeof(void *) - 1)));
        uvria_BlocoXml_writer *anterior = b->anterior;
        if (pool->liberar) pool->liberar(pool->bloco);
        else uvria_apaga_vetor(pool->bloco);
        pool->bloco = anterior;
    }
}
/* Solta os nós da raiz, devolve o pool ao estado inicial e apaga o documento. */
static void uvria_xml_apaga_documento(uvria_DocumentoXml_writer *const *lugar)
{
    uvria_DocumentoXml_writer *doc = *lugar;
    for (uvria_NoXml_writer *n = doc->no.primeiro_filho; n; n = n->proximo) n->base.pai = NULL;
    doc->no.primeiro_filho = NULL;
    for (uvria_AtributoXml_writer *a = doc->no.primeiro_atributo; a; a = a->proximo) a->base.pai = NULL;
    doc->no.primeiro_atributo = NULL;
    uvria_xml_solta_blocos(&doc->pool);
    doc->pool.bloco = &doc->pool.reserva;
    doc->pool.livre = (uint8_t *)&doc->pool.reserva;
    doc->pool.fim = doc->pool.resto + sizeof doc->pool.resto;
    doc = *lugar;
    if (doc) {
        uvria_xml_solta_blocos(&doc->pool);
        uvria_apaga(doc);
    }
}
#endif
