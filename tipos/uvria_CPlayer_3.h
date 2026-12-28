/* Campos usados nas rotinas de atualização da partida. */
#ifndef UVRIA_CPLAYER_3_H
#define UVRIA_CPLAYER_3_H
#include "uvria_CPlayer.h"
typedef struct { uint8_t desconhecido[8]; int32_t tipo; } uvria_SituacaoJogador_3;
typedef struct {
    int16_t rot_destino; uint16_t rot; uvria_TPoint3D posicao;
    uint32_t quadros; uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[8]; int16_t inclinacao; uint8_t constante, anima_parado, time, numero, trava_estado, desconhecido_2f;
    int32_t estado; int16_t queda, desconhecido_36; int animacao, quadro; int16_t espera, passo;
    int32_t anim_mistura,quadro_mistura; int16_t passo_mistura; int16_t espera_mistura,rot_mistura; int16_t mistura; uint16_t id, desconhecido_56;
    uvria_TPoint destino; int16_t urgencia,urgencia_destino; int32_t face;
    uint8_t cabeca_presa, desconhecido_69[13]; uint16_t desconhecido_76; uvria_TPoint pos_futura; uint8_t cansaco, desconhecido_81[3]; uint32_t ajuste_disputa; uint8_t desconhecido_88[0x44];
    int16_t angulo_queda; uint16_t desconhecido_ce; uint32_t tempo_bola; uint32_t dist_bola; uint8_t desconhecido_d8[0x10]; uvria_TPoint pos_formacao; uint8_t desconhecido_f0[4]; uvria_SituacaoJogador_3 *situacao; int16_t reserva_sprint,desconhecido_fa; int32_t peso; int16_t quadros_parado; uint16_t escala; uint8_t atributos[15];
    uint8_t desconhecido_113; uvria_TPoint ponto_tomada; uint32_t desconhecido_11c; int32_t espera_giro; int32_t proxima_acao; uint8_t muda_acao, novo_quadro;
    uint16_t desconhecido_12a; int32_t tipo_acao; uint8_t acao_bloqueada; int8_t indice_ponto; int16_t rot_acao; int16_t rot_controle; uint8_t receptor,desconhecido_137; uint16_t peso_acao,desconhecido_13a; uvria_TPoint3D alvo; uvria_TPoint origem;
    uvria_TPoint3D ponto_defesa; uvria_TPoint3D chute_vel,chute_giro;
} uvria_CPlayer_3;
UVRIA_TAMANHO32(uvria_CPlayer_3,0x174);
UVRIA_LAYOUT_FIXO(uvria_CPlayer_3, estado, 0x30);
UVRIA_LAYOUT_FIXO(uvria_CPlayer_3, passo, 0x42);
UVRIA_LAYOUT_FIXO(uvria_CPlayer_3, pos_futura, 0x78);
UVRIA_LAYOUT_FIXO(uvria_CPlayer_3, angulo_queda, 0xcc);
UVRIA_LAYOUT32(uvria_CPlayer_3, atributos, 0x104);
UVRIA_LAYOUT32(uvria_CPlayer_3, ponto_defesa, 0x150);
#endif
