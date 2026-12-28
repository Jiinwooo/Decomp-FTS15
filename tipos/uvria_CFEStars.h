/* Indicador de classificação de um time em cinco estrelas. */
#ifndef UVRIA_CFESTARS_H
#define UVRIA_CFESTARS_H
#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;int32_t time,estilo;float alfa;} uvria_CFEStars;
UVRIA_LAYOUT32(uvria_CFEStars,time,0xa4);
UVRIA_LAYOUT32(uvria_CFEStars,alfa,0xac);
#include "uvria_FTS2D.h"
typedef uvria_Imagem_2d uvria_ImagemEstrela;
#endif
