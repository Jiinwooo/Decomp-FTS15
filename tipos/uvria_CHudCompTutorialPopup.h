/* Base das dicas interativas da partida. */
#ifndef UVRIA_CHUDCOMPTUTORIALPOPUP_H
#define UVRIA_CHUDCOMPTUTORIALPOPUP_H
#include "uvria_CHudComponent.h"
#include "uvria_pontos.h"

typedef struct {
    uvria_CHudComponent peca;
    uvria_TRect area;
} uvria_CHudCompTutorialPopup;
UVRIA_LAYOUT32(uvria_CHudCompTutorialPopup, area, 0x14);
#endif
