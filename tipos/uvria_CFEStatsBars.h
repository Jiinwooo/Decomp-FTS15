/* Três barras de desempenho de um time, para a esquerda ou para a direita. */
#ifndef UVRIA_CFESTATSBARS_H
#define UVRIA_CFESTATSBARS_H
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;int32_t time;bool esquerda;} uvria_CFEStatsBars;
UVRIA_LAYOUT32(uvria_CFEStatsBars,time,0xa4);
UVRIA_LAYOUT32(uvria_CFEStatsBars,esquerda,0xa8);
#endif
