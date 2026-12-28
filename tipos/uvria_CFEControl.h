/* Controle de menu com modo de operação. */
#ifndef UVRIA_CFECONTROL_H
#define UVRIA_CFECONTROL_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    int32_t modo;
} uvria_CFEControl;
UVRIA_LAYOUT32(uvria_CFEControl, modo, 0xa4);
#endif
