/* Linhas de crédito/XP do resumo da partida, com animação e entrada escalonada. */
#ifndef UVRIA_CFEPOSTMATCHREWARDDIALOG_H
#define UVRIA_CFEPOSTMATCHREWARDDIALOG_H
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_letra linha[256];int32_t creditos;bool mostrar;uint8_t reservado_205[3];
    int32_t xp,inicio,desconhecido_210;void *brilho;
} uvria_RecompensaPartida;
UVRIA_LAYOUT32(uvria_RecompensaPartida,creditos,0x200);
UVRIA_LAYOUT32(uvria_RecompensaPartida,mostrar,0x204);
UVRIA_LAYOUT32(uvria_RecompensaPartida,xp,0x208);
UVRIA_LAYOUT32(uvria_RecompensaPartida,inicio,0x20c);
UVRIA_LAYOUT32(uvria_RecompensaPartida,brilho,0x214);
UVRIA_TAMANHO32(uvria_RecompensaPartida,0x218);
enum {UVRIA_RECOMPENSAS_FIM=8,UVRIA_INTERVALO_RECOMPENSA=11};
typedef struct { uint8_t antes[0x8ba0 + UVRIA_PONTEIROS(6)];int32_t pendentes[2]; } uvria_Perfil_recompensas;
UVRIA_LAYOUT32(uvria_Perfil_recompensas,pendentes,0x8ba0);
typedef struct { uint8_t dados[0x114]; } uvria_Turno_recompensas;
#endif
