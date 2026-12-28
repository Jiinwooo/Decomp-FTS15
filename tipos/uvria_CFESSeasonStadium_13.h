/* Obras do estádio: configuração, modelos de setor e o que a tela guarda. */
#ifndef UVRIA_CFESSEASONSTADIUM_13_H
#define UVRIA_CFESSEASONSTADIUM_13_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFE3DStadium_3.h"
#include "uvria_CFEKeyboard.h"
#include "uvria_CFEEmailReader_13.h"

enum { UVRIA_SETORES = 8, UVRIA_GRAMADOS = 10, UVRIA_MODELOS = 128, UVRIA_NOME_MODELO = 32 };
enum { UVRIA_ESTADIO_GERAL, UVRIA_ESTADIO_SETOR, UVRIA_ESTADIO_NOME, UVRIA_ESTADIO_GRAMADO };     /* ESeasonStadiumMode */

typedef struct {
    uvria_letra nome[24];
    uint8_t desconhecido_30[0xe34 - 0x30];
    char setores[10][UVRIA_NOME_MODELO];            /* 0xe34: modelo de cada setor */
    uint8_t desconhecido_f74[0xfd4 - 0xf74];
    int32_t gramado;                                /* 0xfd4 */
    uint8_t desconhecido_fd8[4];
} uvria_ConfigEstadio_13;                           /* TEnvConfig */
UVRIA_LAYOUT_FIXO(uvria_ConfigEstadio_13, gramado, 0xfd4);
UVRIA_TAMANHO_FIXO(uvria_ConfigEstadio_13, 0xfdc);

typedef struct { uvria_ConfigEstadio_13 config; int32_t semanas[UVRIA_SETORES]; } uvria_EstadioTemporada_13;     /* TSeasonStadiumInfo */
UVRIA_LAYOUT_FIXO(uvria_EstadioTemporada_13, semanas, 0xfdc);

typedef struct {
    uint32_t tipo;
    uint8_t desconhecido_4[0x44 - 4];
    int32_t numero;                                 /* 0x44: aparece depois do nome */
    uint8_t desconhecido_48[4];
    bool liberado;                                  /* 0x4c */
    uint8_t desconhecido_4d[3];
} uvria_DadosModelo_13;
UVRIA_LAYOUT_FIXO(uvria_DadosModelo_13, liberado, 0x4c);
typedef struct { char nome[UVRIA_NOME_MODELO]; int32_t capacidade; const uvria_DadosModelo_13 *dados; } uvria_ModeloEstadio_13;     /* TEnvStadiumModelInfo */
UVRIA_LAYOUT32(uvria_ModeloEstadio_13, dados, 0x24);
typedef struct { uvria_ModeloEstadio_13 modelos[UVRIA_MODELOS]; int32_t total; } uvria_TipoSetor_13;
UVRIA_LAYOUT32(uvria_TipoSetor_13, total, 0x1400);

typedef struct {                                    /* CFEMenu, só o que a tela mexe */
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb4 - 0xa4];
    float altura, largura;                          /* 0xb4 */
    uint8_t desconhecido_bc[0xf0 - 0xbc + UVRIA_PONTEIROS(2)];
} uvria_MenuEstadio_13;
UVRIA_LAYOUT32(uvria_MenuEstadio_13, largura, 0xb8);
UVRIA_TAMANHO32(uvria_MenuEstadio_13, 0xf0);

typedef struct { int32_t tipo, custo; bool confirmada; } uvria_TrocaCreditos_13;
#endif
