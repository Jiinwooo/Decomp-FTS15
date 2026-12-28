/* Leitor de um roteiro inteiro, com o erro de abertura. */
#ifndef UVRIA_CNISXMLREADER_2_H
#define UVRIA_CNISXMLREADER_2_H
#include "uvria_CXmlUtil.h"
typedef struct uvria_CNISXmlReader_2 uvria_CNISXmlReader_2;
typedef struct {
    uvria_CNISXmlReader_2 *(*destroi)(uvria_CNISXmlReader_2 *);
    void (*destroi_e_apaga)(uvria_CNISXmlReader_2 *);
} uvria_CNISXmlReader_2_vt;
struct uvria_CNISXmlReader_2 {
    const uvria_CNISXmlReader_2_vt *vt;
    uvria_CXGSXmlReaderNode raiz;
    void *documento;
    char *bruto;
    int32_t desconhecido_10;
    char *texto;
    int32_t erro;                       /* 1 não abriu, 2 arquivo fechado, 3 <Include> sem fim */
};
UVRIA_LAYOUT32(uvria_CNISXmlReader_2, texto, 0x14);
UVRIA_TAMANHO32(uvria_CNISXmlReader_2, 0x1c);
#endif
