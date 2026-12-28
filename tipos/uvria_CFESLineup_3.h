#ifndef UVRIA_CFESLINEUP_3_H
#define UVRIA_CFESLINEUP_3_H
#include "uvria_CFESLineup.h"
#include "uvria_CFETable.h"
#include "uvria_CTeamManagement.h"
typedef struct {
    uvria_CFEComponent peca;
    uvria_CFETable *principal,*reservas,*suplementar,*funcoes;
    uint8_t desconhecido_b4[0xf4-0xb4 + UVRIA_PONTEIROS(4)];
} uvria_CFETeamTable_3;
UVRIA_LAYOUT32(uvria_CFETeamTable_3,principal,0xa4);
UVRIA_LAYOUT32(uvria_CFETeamTable_3,funcoes,0xb0);
UVRIA_TAMANHO32(uvria_CFETeamTable_3,0xf4);
typedef struct {int32_t tipo;uint8_t desconhecido_4[8 + UVRIA_PONTEIROS(1)];int32_t indice,desconhecido_10;} uvria_Selecao_escalacao_3;
typedef struct {uint8_t desconhecido[0x8abe + UVRIA_PONTEIROS(93)];bool em_partida;} uvria_TGame_escalacao_3;
#endif
