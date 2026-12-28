/* Arquivo de memória somente leitura, com propriedade independente do buffer e dos atributos. */
#ifndef UVRIA_CXGSFILE_ROM_H
#define UVRIA_CXGSFILE_ROM_H
#include "uvria_CXGSFile.h"
typedef struct { int64_t tamanho,instante; } uvria_AtributosROM;
typedef struct { uvria_CXGSFile base; int erro; int64_t posicao; uvria_AtributosROM *atributos;
    bool dono_dados,dono_atributos; uint8_t desconhecido_16[2]; uint8_t *dados; uint8_t folga_do_fim[4 + UVRIA_PONTEIROS(1)]; } uvria_CXGSFile_ROM;
UVRIA_LAYOUT32(uvria_CXGSFile_ROM,posicao,8);
UVRIA_LAYOUT32(uvria_CXGSFile_ROM,dados,24);
#endif
