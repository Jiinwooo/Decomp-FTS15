/* Intervalo de busca no mercado e as quatro setas para alterar seus extremos. */
#ifndef UVRIA_CFETRANSFERSEARCHMINMAX_H
#define UVRIA_CFETRANSFERSEARCHMINMAX_H
#include "uvria_CFEButton.h"

typedef struct {
    uvria_CFEComponent peca;
    int32_t piso_minimo, teto_minimo, piso_maximo, teto_maximo;
    int32_t passos_e_grades[4];
    int32_t minimo, maximo, passo_minimo, passo_maximo;
    bool circular, moeda;
    int32_t opcao_minima,opcao_maxima;
    uvria_CFEButton setas[4];
} uvria_CFETransferSearchMinMax;
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,piso_minimo,0xa4);
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,minimo,0xc4);
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,moeda,0xd5);
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,opcao_minima,0xd8);
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,setas[0],0xe0);
UVRIA_LAYOUT32(uvria_CFETransferSearchMinMax,setas[3],0xf2c);
#endif
