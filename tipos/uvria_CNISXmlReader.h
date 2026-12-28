#ifndef UVRIA_CNISXMLREADER_H
#define UVRIA_CNISXMLREADER_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CNISXmlReader uvria_CNISXmlReader;
typedef struct {
    void (*destroi)(uvria_CNISXmlReader *leitor);
    void (*destroi_e_apaga)(uvria_CNISXmlReader *leitor);
} uvria_CNISXmlReader_vt;
typedef struct {
    const uvria_CNISXmlReader_vt *vt;
    uint8_t desconhecido_4[16 + UVRIA_PONTEIROS(3)];
} uvria_CXGSXmlReader_cena;
struct uvria_CNISXmlReader { uvria_CXGSXmlReader_cena base; char *texto; };
UVRIA_LAYOUT32(uvria_CNISXmlReader, texto, 0x14);
#endif
