/* Cartão do time, com nome e barras opcionais de estatísticas. */
#ifndef UVRIA_CFETEAMINFO_H
#define UVRIA_CFETEAMINFO_H
#include "uvria_CFEStatsBars.h"
typedef struct {
    uvria_CFEComponent peca;int32_t em_rede,time;bool esquerda,ativo;
    uvria_CFEStatsBars *barras;uvria_letra nome[128];
} uvria_CFETeamInfo;
UVRIA_LAYOUT32(uvria_CFETeamInfo,em_rede,0xa4);
UVRIA_LAYOUT32(uvria_CFETeamInfo,time,0xa8);
UVRIA_LAYOUT32(uvria_CFETeamInfo,esquerda,0xac);
UVRIA_LAYOUT32(uvria_CFETeamInfo,ativo,0xad);
UVRIA_LAYOUT32(uvria_CFETeamInfo,barras,0xb0);
UVRIA_LAYOUT32(uvria_CFETeamInfo,nome,0xb4);
UVRIA_TAMANHO32(uvria_CFETeamInfo,0x1b4);
#endif
