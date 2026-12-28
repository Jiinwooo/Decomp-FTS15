/* Arquivo do Android mapeado na memória: um arquivo de memória somente leitura sobre o mmap. */
#ifndef UVRIA_CXGSFILE_ANDROIDMEMMAP_H
#define UVRIA_CXGSFILE_ANDROIDMEMMAP_H
#include "uvria_CXGSFile_ROM.h"
#include "uvria_CXGSFileSystem_Android.h"
#include "uvria_StatFS.h"
typedef struct {
    uvria_CXGSFile base;
    int32_t erro;
    int64_t posicao;
    uvria_AtributosROM *atributos;
    bool dono_dados,dono_atributos;
    uint8_t desconhecido_16[2];
    uint8_t *dados;
    uvria_ArquivoMapaC_2 *arquivo;
    void *mapa;
    uint8_t desconhecido_24[4];
    uvria_AtributosROM atributos_locais;
} uvria_ArquivoMapa_2;
UVRIA_LAYOUT32(uvria_ArquivoMapa_2,dados,0x18);
UVRIA_LAYOUT32(uvria_ArquivoMapa_2,arquivo,0x1c);
UVRIA_LAYOUT32(uvria_ArquivoMapa_2,atributos_locais,0x28);
UVRIA_TAMANHO32(uvria_ArquivoMapa_2,0x38);
#endif
