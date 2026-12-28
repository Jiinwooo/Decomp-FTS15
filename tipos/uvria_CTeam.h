/* Tipos de CTeam (FTS15): o time de uma partida. */
#ifndef UVRIA_CTEAM_H
#define UVRIA_CTEAM_H
#include "uvria_TPlayerInfo.h"

typedef struct { uint8_t formacao, estilo; } uvria_CTeamTactics;
typedef struct uvria_CTeamManagement uvria_CTeamManagement;
typedef struct {
    uint32_t cores[2];                  /* camisa: a principal e a segunda */
    uint8_t desconhecido_8[8];
    uint32_t cor_calcao;                /* 0x10, provável */
    uint8_t desconhecido_14[0x14];
} uvria_TKitColours;
UVRIA_TAMANHO_FIXO(uvria_TKitColours, 0x28);
typedef struct {
    int32_t id;
    uint8_t desconhecido_4;
    int8_t liga;                        /* ECustomLeague */
    uint16_t rival;
    int32_t nota, ataque, meio, defesa; /* 0x08 */
    uvria_TKitColours uniformes[2], uniformes_goleiro[2];   /* 0x18, 0x68 */
    uint8_t desconhecido_b8[0xe0 - 0xb8];
    int32_t desconhecido_e0;
    uint8_t modelos[2], modelos_goleiro[2];                 /* 0xe4: desenho da camisa */
    uint8_t desconhecido_e8, desconhecido_e9[4], desconhecido_ed, patrocinador, fabricante, desconhecido_f0;
    uint8_t formacao, estilo;           /* 0xf1 */
    uint8_t desconhecido_f3;
    int32_t papeis[5];                  /* 0xf4: ids, por TTDRole (capitão, cobradores...) */
    uint8_t total_jogadores;            /* 0x108 */
    uint8_t desconhecido_109[3];
    bool classico;                      /* 0x10c */
    uint8_t desconhecido_10d[0x10ec - 0x10d];
    uvria_TPlayerInfo *jogadores;       /* 0x10ec */
    void *desconhecido_10f0;
    uvria_CTeamManagement *tecnico;     /* 0x10f4 */
} uvria_CTeam;
UVRIA_LAYOUT_FIXO(uvria_CTeam, nota, 8);
UVRIA_LAYOUT_FIXO(uvria_CTeam, classico, 0x10c);
UVRIA_LAYOUT_FIXO(uvria_CTeam, modelos, 0xe4);
UVRIA_LAYOUT_FIXO(uvria_CTeam, formacao, 0xf1);
UVRIA_LAYOUT_FIXO(uvria_CTeam, total_jogadores, 0x108);
UVRIA_LAYOUT32(uvria_CTeam, jogadores, 0x10ec);
UVRIA_TAMANHO32(uvria_CTeam, 0x10f8);
#endif
