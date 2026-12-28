/* Sobreposição da apresentação da partida. */
#ifndef UVRIA_CHUDCOMPINTROOVERLAY_H
#define UVRIA_CHUDCOMPINTROOVERLAY_H
#include "uvria_CHudComponent.h"

typedef struct {
    uvria_CHudComponent peca;
    bool ativo;
    uint8_t desconhecido_15[3];
    int32_t etapa;
    bool exibido[3];
} uvria_CHudCompIntroOverlay;
UVRIA_LAYOUT32(uvria_CHudCompIntroOverlay, ativo, 0x14);
UVRIA_LAYOUT32(uvria_CHudCompIntroOverlay, etapa, 0x18);
UVRIA_LAYOUT32(uvria_CHudCompIntroOverlay, exibido, 0x1c);
#endif
