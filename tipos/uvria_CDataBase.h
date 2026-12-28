/* Tipos de CDataBase (FTS15): times, jogadores, elencos e dados do Modo Editar. */
#ifndef UVRIA_CDATABASE_H
#define UVRIA_CDATABASE_H
#include "uvria_CCustomData.h"
#include "uvria_CTeam.h"

enum { UVRIA_LIGAS = 27 };
typedef struct { uint8_t desconhecido_0[0x70]; } uvria_TPlayerROM;
typedef struct {
    int32_t total;
    uint8_t desconhecido_4[8];
    uvria_TPlayerROM jogadores[];       /* 0x0c */
} uvria_TPlayerFile;

typedef struct {
    uint8_t desconhecido_0;
    int8_t posicao;
    uint8_t marcas;                     /* bit 0: titular */
    uint8_t desconhecido_3;
} uvria_TTeamSpecificPlayerData;
typedef struct {
    int32_t time, total;
    uvria_TTeamSpecificPlayerData jogadores[32];
    int32_t ids[32];                    /* 0x88 */
} uvria_TTeamPlayerLink;
UVRIA_TAMANHO_FIXO(uvria_TTeamPlayerLink, 0x108);
typedef struct {
    int32_t time, total;
    void *dados;
    int32_t *ids;
} uvria_TDynamicTeamPlayerLink;

typedef struct { int32_t minimo, maximo, desconhecido_8; } uvria_TPlayerDataStats;

typedef struct {
    bool desconhecido_0;
    int32_t versoes[5];                 /* 0x04, por EDataFile */
    int32_t desconhecido_18;
    uvria_CTeam *times;                 /* 0x1c */
    uvria_TTeamPlayerLink *elencos;     /* 0x20 */
    uvria_TDynamicTeamPlayerLink sem_clube;     /* 0x24 */
    uvria_CCustomData *personalizados;  /* 0x34 */
    uvria_TPlayerFile *jogadores;       /* 0x38 */
    int32_t total_elencos, total_times, total_jogadores;    /* 0x3c */
    uint8_t desconhecido_48[0x90 - 0x48];
    int32_t times_na_liga[UVRIA_LIGAS]; /* 0x90 */
    uint8_t desconhecido_fc[0x200];
    int32_t ids_da_liga[UVRIA_LIGAS][128];      /* 0x2fc */
    uvria_TPlayerDataStats atributos[14];       /* 0x38fc, por EPlayerStatType */
    uint8_t desconhecido_39a4[4];
    int32_t maior_id;                   /* 0x39a8 */
    int32_t menor_nota_time, maior_nota_time;   /* 0x39ac */
    int32_t menor_nota_geral[4], maior_nota_geral[4];       /* 0x39b4, por setor */
    int32_t menor_nota[4], maior_nota[4];       /* 0x39d4: sem os que têm o byte 0x66 da ficha gravada ligado */
    bool desconhecido_39f4, tem_atualizacao;    /* 0x39f5 */
} uvria_CDataBase;
UVRIA_LAYOUT32(uvria_CDataBase, personalizados, 0x34);
UVRIA_LAYOUT32(uvria_CDataBase, times_na_liga, 0x90);
UVRIA_LAYOUT32(uvria_CDataBase, ids_da_liga, 0x2fc);
UVRIA_LAYOUT32(uvria_CDataBase, atributos, 0x38fc);
UVRIA_LAYOUT32(uvria_CDataBase, maior_id, 0x39a8);
UVRIA_LAYOUT32(uvria_CDataBase, menor_nota, 0x39d4);
UVRIA_LAYOUT32(uvria_CDataBase, tem_atualizacao, 0x39f5);
UVRIA_TAMANHO32(uvria_CDataBase, 0x39f8);
#endif
