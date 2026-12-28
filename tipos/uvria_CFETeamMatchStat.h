/* Componente do placar e das estatísticas das duas equipes. */
#ifndef UVRIA_CFETEAMMATCHSTAT_H
#define UVRIA_CFETEAMMATCHSTAT_H
#include "uvria_CFEComponent.h"
typedef struct uvria_CFETeamInfo_partida uvria_CFETeamInfo_partida;
typedef struct {
    uvria_CFEComponent peca; uvria_CFETeamInfo_partida *mandante,*visitante;
    float largura_time,x,altura,y; uvria_TRect area;
} uvria_CFETeamMatchStat;
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,mandante,0xa4);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,visitante,0xa8);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,largura_time,0xac);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,x,0xb0);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,altura,0xb4);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,y,0xb8);
UVRIA_LAYOUT32(uvria_CFETeamMatchStat,area,0xbc);
typedef struct {
    void (*destroi)(uvria_CFETeamMatchStat *); void (*destroi_e_apaga)(uvria_CFETeamMatchStat *);
    bool (*Process)(uvria_CFETeamMatchStat *); void (*Render)(uvria_CFETeamMatchStat *);
    void (*SetW)(uvria_CFETeamMatchStat *,float); void (*SetH)(uvria_CFETeamMatchStat *,float);
    float (*GetXOffset)(uvria_CFETeamMatchStat *); float (*GetYOffset)(uvria_CFETeamMatchStat *);
} uvria_CFETeamMatchStat_vt;
UVRIA_TAMANHO32(uvria_CFETeamMatchStat_vt,0x20);
#endif
