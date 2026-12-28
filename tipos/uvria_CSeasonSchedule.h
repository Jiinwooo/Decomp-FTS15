/* Tipos de CSeasonSchedule (FTS15): o calendário da temporada, em meias semanas. */
#ifndef UVRIA_CSEASONSCHEDULE_H
#define UVRIA_CSEASONSCHEDULE_H
#include "uvria_fts15_tipos.h"

enum { UVRIA_TURNOS = 104 };            /* 52 semanas, 2 turnos em cada */
typedef struct {
    uint32_t jogos;                     /* bits do que se joga no turno */
    int32_t desconhecido_4;
    int32_t evento;                     /* 5 sorteio do mata-mata, 9 fim da temporada */
    uint32_t janela;                    /* bit 0: transferências abertas */
} uvria_TTurnInfo;
typedef struct {
    uvria_TTurnInfo turnos[UVRIA_TURNOS];
    int32_t ano, temporada, turno;      /* 0x680; ano contado do começo da carreira; temporada é o ESeasonID */
} uvria_CSeasonSchedule;
UVRIA_LAYOUT_FIXO(uvria_CSeasonSchedule, ano, 0x680);
UVRIA_LAYOUT_FIXO(uvria_CSeasonSchedule, turno, 0x688);

typedef struct { int32_t dia, dia_semana, mes, ano; } uvria_CDateInfo;
#endif
