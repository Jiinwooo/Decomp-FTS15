/* Banco de dados de som: arquivo, catálogo, patches e contagem de referências. */
#ifndef UVRIA_CXGSAUDIO_BANK_H
#define UVRIA_CXGSAUDIO_BANK_H
#include "uvria_CXGSFile.h"
typedef struct uvria_BancoSom uvria_BancoSom;
typedef struct { uvria_CXGSFile *arquivo; uvria_BancoSom *banco; uint8_t desconhecido_08[72 + UVRIA_PONTEIROS(1)]; int32_t tamanho, desconhecido_54; const void *metadata; void *dados; } uvria_PatchSom;
struct uvria_BancoSom { uvria_CXGSFile *arquivo; int estado; unsigned total; uvria_PatchSom *patches; void *metadata,*dados; int referencias; bool inverte; uint8_t desconhecido_1d[3]; };
UVRIA_TAMANHO32(uvria_PatchSom,0x60);
UVRIA_TAMANHO32(uvria_BancoSom,0x20);
#endif
