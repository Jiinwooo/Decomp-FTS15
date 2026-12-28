/* Tipos de CConfig (FTS15): o que vem do arquivo de configuração do servidor. */
#ifndef UVRIA_CCONFIG_H
#define UVRIA_CCONFIG_H
#include "uvria_fts15_tipos.h"

enum { UVRIA_TIPOS_USUARIO = 2, UVRIA_TIPOS_ANUNCIO = 3, UVRIA_ZONAS_ANUNCIO = 6 };
typedef struct {
    bool mostra[UVRIA_TIPOS_USUARIO][UVRIA_TIPOS_ANUNCIO][UVRIA_ZONAS_ANUNCIO];
    int32_t minimo_jogos[UVRIA_TIPOS_USUARIO][UVRIA_TIPOS_ANUNCIO];     /* 0x24 */
} uvria_CUserTypeInfo;
UVRIA_LAYOUT_FIXO(uvria_CUserTypeInfo, minimo_jogos, 0x24);
UVRIA_TAMANHO_FIXO(uvria_CUserTypeInfo, 0x3c);

typedef struct { void *lista; int32_t quantos; } uvria_CProfileRestore;
typedef struct { int32_t time, versao; } uvria_TLogoInfo;
typedef struct { int32_t quantos; uvria_TLogoInfo *lista; } uvria_CCustomLogoInfo;
typedef struct { uint32_t desconhecido_0[4 + UVRIA_PONTEIROS(1) / 4]; } uvria_CMessagesInfo;
typedef struct { uint8_t desconhecido_0[0x302]; } uvria_CMultiplayerInfo;
UVRIA_TAMANHO32(uvria_CProfileRestore, 8);
UVRIA_TAMANHO32(uvria_CCustomLogoInfo, 8);
UVRIA_TAMANHO32(uvria_CMessagesInfo, 0x10);
UVRIA_TAMANHO_FIXO(uvria_CMultiplayerInfo, 0x302);

/* EConfigGameVariables: as que já se sabe o que são */
enum {
    UVRIA_VAR_CREDITOS_INICIAIS = 0xc, UVRIA_VAR_CREDITOS_GRATIS = 0xe,
    UVRIA_VAR_PREMIO_LIGA = 0x1b, UVRIA_VAR_PREMIO_COPA = 0x33, UVRIA_VAR_PREMIO_COPA_MAIOR = 0x35,
    UVRIA_VAR_PRECO_VIP = 0x91, UVRIA_VAR_ESTADIOS = 0xc1, UVRIA_VARIAVEIS = 0xcd
};
#endif
