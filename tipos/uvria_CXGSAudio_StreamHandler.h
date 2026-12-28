/* Dois blocos alternados e interfaces de reprodução e fila da plataforma. */
#ifndef UVRIA_CXGSAUDIO_STREAMHANDLER_H
#define UVRIA_CXGSAUDIO_STREAMHANDLER_H
#include "uvria_CXGSAudio_SoundPlayer.h"
typedef struct { unsigned total,indice; } uvria_EstadoFilaSom;
typedef struct { unsigned bytes,desconhecido_04; void *dados; } uvria_BlocoFluxo;
typedef struct {
    uint8_t desconhecido_00[16 + UVRIA_PONTEIROS(1)]; unsigned atual;
    uint8_t desconhecido_14[12]; uvria_BlocoFluxo blocos[2];
    uint8_t espaco_audio[0x14000]; uvria_CanalSom *canal; void *recurso; bool usado;
} uvria_FluxoSom;
UVRIA_LAYOUT32(uvria_FluxoSom,canal,0x14038);
UVRIA_LAYOUT32(uvria_FluxoSom,usado,0x14040);
#endif
