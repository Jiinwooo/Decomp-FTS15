/* Tipos de CPlayer (FTS15): o jogador em campo. Ângulos vão de 0 a 0x3fff (volta inteira). */
#ifndef UVRIA_CPLAYER_H
#define UVRIA_CPLAYER_H
#include "uvria_fts15_tipos.h"
#include "uvria_pontos.h"

enum {                                  /* estado; só os que o código já escrito usa */
    UVRIA_JOGADOR_PARADO = 0,
    UVRIA_JOGADOR_CORRENDO = 4,
    UVRIA_JOGADOR_CAINDO = 11,
    UVRIA_JOGADOR_CENA = 15
};
enum { UVRIA_VOLTA = 0x4000, UVRIA_MEIA_VOLTA = 0x2000 };

typedef struct {
    int16_t rot_destino;                /* -1 parado, -2 vai para `destino` */
    uint16_t rot;
    uvria_TPoint3D posicao;             /* 4 */
    uint32_t quadros;                   /* 0x10 */
    uvria_TPoint3D velocidade;          /* 0x14 */
    int16_t cabeca_quadros, cabeca_rot, cabeca_destino;     /* 0x20 */
    bool cabeca_vira;                   /* 0x26 */
    uint8_t desconhecido_27[3];
    bool velocidade_constante, anima_parado;    /* 0x2a */
    uint8_t desconhecido_2c, desconhecido_2d;
    bool trava_estado;                  /* 0x2e */
    uint8_t desconhecido_2f;
    int32_t estado;                     /* 0x30 */
    int16_t queda, desconhecido_36;
    int32_t animacao, quadro;           /* 0x38; quadro de 0 a 0x10000 */
    int16_t espera, passo;              /* 0x40 */
    int32_t mistura_animacao, mistura_quadro;   /* 0x44 */
    uint8_t desconhecido_4c[6];
    int16_t mistura;                    /* 0x52 */
    int16_t desconhecido_54, desconhecido_56;
    uvria_TPoint destino;               /* 0x58 */
    int16_t urgencia, urgencia_destino; /* 0x60 */
    int32_t face;                       /* 0x64, ângulo ou -1 */
    bool cabeca_presa;                  /* 0x68 */
    uint8_t desconhecido_69[3];
    int32_t reacao_quadros;             /* 0x6c */
    int16_t reacao[3], desconhecido_76; /* 0x70 */
    uint8_t desconhecido_78[8];
    uint8_t cansaco;                    /* 0x80 */
    uint8_t desconhecido_81[11];
    int32_t espaco[16];                 /* 0x8c, distância livre em cada direção */
    uint8_t desconhecido_cc[4];
    uint32_t bola_distancia;            /* 0xd0, nome provável */
    uint8_t desconhecido_d4[0x24 + UVRIA_PONTEIROS(1)];
    int16_t desconhecido_f8, desconhecido_fa;
    int32_t energia;                    /* 0xfc, cheia em 37500 */
    int16_t desconhecido_100, desconhecido_102;
    uint8_t desconhecido_104, desconhecido_105, desconhecido_106, desconhecido_107, desconhecido_108[3];
    uint8_t pique;                      /* 0x10b, atributo 2 */
    uint8_t desconhecido_10c[6];
    uint8_t desconhecido_112[0x16];
    bool desconhecido_128, desconhecido_129;
    uint8_t desconhecido_12a[2];
    int32_t acao;                       /* 0x12c, EACTION */
    uint8_t acao_a, acao_b;             /* 0x130 */
    int16_t acao_rot;
    uint8_t desconhecido_134[2], acao_c, desconhecido_137[0x3d];
} uvria_CPlayer;
UVRIA_LAYOUT_FIXO(uvria_CPlayer, estado, 0x30);
UVRIA_LAYOUT_FIXO(uvria_CPlayer, espaco, 0x8c);
UVRIA_LAYOUT32(uvria_CPlayer, energia, 0xfc);
UVRIA_LAYOUT32(uvria_CPlayer, acao, 0x12c);
UVRIA_LAYOUT32(uvria_CPlayer, acao_c, 0x136);
UVRIA_TAMANHO32(uvria_CPlayer, 0x174);

typedef struct {
    int32_t desconhecido_0, b, a, rot;
    uvria_TPoint3D destino, velocidade; /* 0x10 */
} uvria_TActionSetup;

typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(2)];
    int32_t quadro_livre;               /* 0x14: a partir daqui aceita outra ação */
    uint8_t desconhecido_18[8];
    uint16_t quadro_acao;               /* 0x20: toque na bola, batida no chão */
    uint8_t desconhecido_22[0x62 + UVRIA_PONTEIROS(2)];
} uvria_TAnimData;
UVRIA_LAYOUT32(uvria_TAnimData, quadro_acao, 0x20);
UVRIA_TAMANHO32(uvria_TAnimData, 0x84);
#endif
