#ifndef UVRIA_CFEPLAYERINFODIALOG_3_H
#define UVRIA_CFEPLAYERINFODIALOG_3_H
#include "uvria_pontos.h"
typedef struct {
    uint16_t id;
    uint8_t desconhecido_2[0x4f-2];
    uint8_t idade;
    uint8_t desconhecido_50[3];
    int8_t posicao;
    uint8_t desconhecido_54[3];
    uint8_t pe;
    uint8_t desconhecido_58[0x74-0x58];
} uvria_Ficha_dialogo_3;
UVRIA_LAYOUT_FIXO(uvria_Ficha_dialogo_3,idade,0x4f);
UVRIA_LAYOUT_FIXO(uvria_Ficha_dialogo_3,pe,0x57);
UVRIA_TAMANHO_FIXO(uvria_Ficha_dialogo_3,0x74);
typedef struct {uint8_t prefixo[4];uint8_t extra[16];} uvria_Resultado_detalhado_3;
typedef struct {uint8_t prefixo[4];uint8_t extra[8];} uvria_Resultado_simples_3;
typedef struct {
    int32_t desconhecido;
    uvria_Resultado_detalhado_3 *detalhado;
    uvria_Resultado_simples_3 *simples;
} uvria_Resultados_dialogo_3;
typedef int32_t (*uvria_Avalia_jogador_3)(uvria_Ficha_dialogo_3*);
typedef struct {uintptr_t prefixo;} uvria_CFEPlayerInfoDialog_3;
#endif
