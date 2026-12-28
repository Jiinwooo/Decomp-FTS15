/* Estado do passe automático e da corrida antecipada dos dois times. */
#ifndef UVRIA_CPASSMANAGER_H
#define UVRIA_CPASSMANAGER_H
#include "uvria_pontos.h"
typedef struct {
    int16_t rot_destino;
    uint16_t rot;
    uvria_TPoint3D posicao;
    uint8_t desconhecido_10[0x114-0x10 + UVRIA_PONTEIROS(1)];
    uvria_TPoint intercepcao;
    uint32_t desconhecido_11c;
    int32_t tempo_intercepcao;
} uvria_CPlayer_passe;
typedef struct {
    uint8_t ativo, reservado_1[3];
    uvria_TPoint alvo;
    uint32_t desconhecido_c;
    int16_t jogador; uint8_t reservado_12[2];
    int32_t tempo_intercepcao;
    uint16_t corrida; uint8_t reservado_1a[2];
    int32_t fase;
    uvria_CPlayer_passe *corredor;
    uint8_t desconhecido_24[4];
} uvria_PasseTime;
UVRIA_TAMANHO32(uvria_PasseTime, 0x28);
UVRIA_LAYOUT32(uvria_CPlayer_passe, intercepcao, 0x114);
UVRIA_LAYOUT32(uvria_CPlayer_passe, tempo_intercepcao, 0x120);
#endif
