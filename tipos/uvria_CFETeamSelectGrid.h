/* Grade de seleção por time, liga e torneio. */
#ifndef UVRIA_CFETEAMSELECTGRID_H
#define UVRIA_CFETEAMSELECTGRID_H
#include "uvria_CFEComponent.h"

typedef struct {
    uint8_t desconhecido_0[0x1c];
} uvria_Item_grade;
UVRIA_TAMANHO32(uvria_Item_grade, 0x1c);

typedef struct {
    int32_t ligas[33], torneios[33], times[102];
    int32_t total_ligas, total_times;
} uvria_Dados_grade;
UVRIA_LAYOUT32(uvria_Dados_grade, torneios, 0x84);
UVRIA_LAYOUT32(uvria_Dados_grade, times, 0x108);
UVRIA_LAYOUT32(uvria_Dados_grade, total_ligas, 0x2a0);
UVRIA_TAMANHO32(uvria_Dados_grade, 0x2a8);

typedef struct {
    uvria_CFEComponent peca;
    uvria_Item_grade *itens;
    int32_t total;
    int32_t liga;
    int32_t torneio;
    int32_t time;
    bool selecionar;
    uint8_t desconhecido_b9[3];
    int32_t modo;
    uvria_Dados_grade dados;
    int32_t opcoes;
    bool arrastando;
    uint8_t desconhecido_36d[3];
    float toque_x;
    float toque_y;
} uvria_CFETeamSelectGrid;
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, itens, 0xa4);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, total, 0xa8);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, liga, 0xac);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, torneio, 0xb0);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, time, 0xb4);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, selecionar, 0xb8);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, modo, 0xbc);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, dados, 0xc0);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, opcoes, 0x368);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, arrastando, 0x36c);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, toque_x, 0x370);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid, toque_y, 0x374);
#endif
