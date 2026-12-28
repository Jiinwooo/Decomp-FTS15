/* Objetos, seções e animações do estádio. */
#ifndef UVRIA_CGFXENV_H
#define UVRIA_CGFXENV_H
#include "uvria_fts15_tipos.h"
typedef struct { char nome[32]; int capacidade; uintptr_t marcas; } uvria_EnvOpcao;
typedef struct { uvria_EnvOpcao opcoes[128]; int total; uint8_t desconhecido_1404[0x188c]; } uvria_EnvCatalogo;
typedef struct { uint8_t desconhecido_00[16]; unsigned marcas; uint8_t desconhecido_14[76]; } uvria_EnvObjeto;
typedef struct { uint8_t desconhecido_00[8 + UVRIA_PONTEIROS(1)]; float altura; uint8_t desconhecido_0c[76 + UVRIA_PONTEIROS(4)]; } uvria_EnvModelo;
typedef struct { int fase,tipo; float altura,deslocamento,velocidade,aceleracao,angulo,amplitude;
    void (*meio)(int),(*fim)(int); } uvria_EnvAnimacao;
typedef struct { uint8_t desconhecido_00[16]; uint32_t cor; } uvria_EnvParametro;
typedef struct { uint32_t id; char nome[32]; } uvria_EnvConstrucao;
typedef struct { uint8_t desconhecido_00[0xe34]; char secoes[10][32]; } uvria_EnvConfig;
UVRIA_TAMANHO32(uvria_EnvCatalogo,0x2c90);
UVRIA_TAMANHO32(uvria_EnvObjeto,0x60);
UVRIA_TAMANHO32(uvria_EnvModelo,0x58);
UVRIA_TAMANHO32(uvria_EnvAnimacao,0x28);
#endif
