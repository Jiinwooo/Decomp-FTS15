/* Dica para cobranças de bola parada. */
#ifndef UVRIA_CHUDCOMPSETPIECEHELP_H
#define UVRIA_CHUDCOMPSETPIECEHELP_H
#include "uvria_CHudCompTutorialPopup.h"

typedef struct {
    uvria_CHudCompTutorialPopup ajuda;
    uint32_t quadros;
} uvria_CHudCompSetPieceHelp;
UVRIA_LAYOUT32(uvria_CHudCompSetPieceHelp, quadros, 0x24);
#endif
