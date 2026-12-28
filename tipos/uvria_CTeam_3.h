/* Campos de escalação que a partida lê e altera. */
#ifndef UVRIA_CTEAM_3_H
#define UVRIA_CTEAM_3_H
#include "uvria_CTeamManagement.h"
typedef struct {
    uint16_t id;uint8_t d2[0x50],setor,d53[7],folego,d5b[13];int32_t condicao;uint8_t d6c[2],cartao,d6f,substituicao,d71[3];
} uvria_FichaTime_3;
UVRIA_TAMANHO_FIXO(uvria_FichaTime_3,0x74);
typedef struct { uint32_t id;uint8_t d4[0x104],total_jogadores,d109[0x10ec-0x109];uvria_FichaTime_3 *jogadores;void *d10f0;uvria_CTeamManagement *tecnico; } uvria_CTeam_3;
UVRIA_LAYOUT32(uvria_CTeam_3,jogadores,0x10ec);
UVRIA_LAYOUT32(uvria_CTeam_3,tecnico,0x10f4);
#endif
