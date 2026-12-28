#ifndef UVRIA_GA_3_H
#define UVRIA_GA_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CBallProj.h"
typedef struct { uint16_t quadro, rot; int distancia, altura; } uvria_PontoAcaoGA_3;
typedef struct {
    uint8_t iniciais[8 + UVRIA_PONTEIROS(2)], estado; int8_t fim; uint8_t desconhecido_a[2]; uint32_t bandeiras;
    int32_t passo_base; uint32_t quadro_livre; int16_t velocidade;
    int16_t seguinte,rot_inicial,rot_final; uvria_PontoAcaoGA_3 pontos[4];
    int32_t qtd_pontos; int16_t *raiz; int16_t *giros;
    int16_t total_giros,desconhecido_5e,intervalo; int16_t desconhecido_62; uint16_t rot_corrida; uint16_t desconhecido_66;int16_t velocidade_min,velocidade_max,desconhecido_6c,tipo;
    int16_t chegada_min,chegada_max,lado,fase,limite_giro; uint8_t desconhecido_7a[10];
} uvria_AnimGA_3;
UVRIA_TAMANHO32(uvria_AnimGA_3,0x84);
UVRIA_LAYOUT32(uvria_AnimGA_3,tipo,0x6e);

typedef struct {int16_t id_anim;} uvria_IdGA_3;
typedef struct {uint8_t d0[8];uvria_IdGA_3 *indices;} uvria_GrupoGA_3;
typedef struct { int v0[10], limite_drible, v2[21], limite_defesa, v3[9]; } uvria_TendGA_3;
UVRIA_LAYOUT32(uvria_TendGA_3,limite_defesa,0x80);
typedef struct { uint8_t d0[0x9164 + UVRIA_PONTEIROS(105)]; int espera_defesa; } uvria_JogoGA_3;
UVRIA_LAYOUT32(uvria_JogoGA_3,espera_defesa,0x9164);
#endif
