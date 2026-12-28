/* Vistas do placar e dos componentes apresentados durante a partida. */
#ifndef UVRIA_CGRAPHICSHUD_H
#define UVRIA_CGRAPHICSHUD_H
#include "uvria_CHudComponent.h"
#include "uvria_pontos.h"
enum { UVRIA_HUD_TOTAL=23 };
typedef struct {
    uint8_t desconhecido_0[0x24]; uvria_letra nome[24]; uint8_t reservado_54,numero;
    uint8_t reservado_56[0x74-0x56];
} uvria_Jogador_graphud;
UVRIA_LAYOUT32(uvria_Jogador_graphud,numero,0x55);
UVRIA_TAMANHO32(uvria_Jogador_graphud,0x74);
typedef struct { uint8_t inicio_do_item[0x18]; uint8_t prefixo[0x10d4]; uvria_Jogador_graphud *jogadores; uint8_t fim[0x8 + UVRIA_PONTEIROS(2)]; } uvria_Equipe_graphud;
typedef struct {
    uint8_t inicio[0x2840 + UVRIA_PONTEIROS(35)]; uvria_Equipe_graphud equipes[2]; uint8_t ate_cobrador[0x8650 - 0x4a30 + UVRIA_PONTEIROS(34)];
    void *cobrador_a; uint8_t ate_b[0x86e4-0x8654]; void *cobrador_b;
} uvria_TGame_graphud;
UVRIA_LAYOUT32(uvria_TGame_graphud,equipes[0].jogadores,0x392c);
UVRIA_LAYOUT32(uvria_TGame_graphud,equipes[1].jogadores,0x4a24);
UVRIA_LAYOUT32(uvria_TGame_graphud,cobrador_a,0x8650);
UVRIA_LAYOUT32(uvria_TGame_graphud,cobrador_b,0x86e4);
typedef struct { uint8_t inicio[0x2b4]; bool ativo;uint8_t reservado[3];int32_t jogador,equipe; } uvria_Destaque_graphud;
UVRIA_LAYOUT32(uvria_Destaque_graphud,jogador,0x2b8);
UVRIA_LAYOUT32(uvria_Destaque_graphud,equipe,0x2bc);
#endif
