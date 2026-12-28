/* Tela do replay e estado dos controles de reprodução. */
#ifndef UVRIA_CFESREPLAY_H
#define UVRIA_CFESREPLAY_H
#include "uvria_CFEScreen.h"
typedef struct {
    uvria_CFEScreen tela;
    uint8_t desconhecido_2c[16];bool iniciou;
    uint8_t desconhecido_3d[7];uint8_t total_botoes;bool controles_prontos,editando;
    int32_t selecao;
} uvria_CFESReplay;
UVRIA_LAYOUT32(uvria_CFESReplay,iniciou,0x3c);
UVRIA_LAYOUT32(uvria_CFESReplay,total_botoes,0x44);
UVRIA_LAYOUT32(uvria_CFESReplay,controles_prontos,0x45);
UVRIA_LAYOUT32(uvria_CFESReplay,editando,0x46);
UVRIA_LAYOUT32(uvria_CFESReplay,selecao,0x48);
#endif
