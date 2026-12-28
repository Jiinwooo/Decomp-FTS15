#ifndef UVRIA_COL_3_H
#define UVRIA_COL_3_H
#include "uvria_COL.h"
#include "uvria_CPlayer_3.h"
typedef struct {
    int16_t rot_destino; uint16_t rot; uvria_TPoint3D posicao;
    uint32_t quadros; uvria_TPoint3D velocidade;
    uint8_t desconhecido_20[8]; int16_t inclinacao; uint8_t constante, anima_parado, time, numero, trava_estado, desconhecido_2f;
    int32_t estado; int16_t queda, desconhecido_36; int animacao, quadro; int16_t espera, passo;
    int32_t anim_mistura,quadro_mistura; int16_t passo_mistura; int16_t espera_mistura,rot_mistura; int16_t mistura; uint16_t id, desconhecido_56;
    uvria_TPoint destino; int16_t urgencia,urgencia_destino; int32_t face;
    uint8_t cabeca_presa, desconhecido_69[13]; uint16_t desconhecido_76; uvria_TPoint pos_futura; uint8_t cansaco, desconhecido_81[3]; uint32_t ajuste_disputa; uint32_t distancia_frente;int espacos[16];
    int16_t angulo_queda; uint16_t desconhecido_ce; uint32_t tempo_bola; uint32_t dist_bola; int estilo_choque;uint8_t ddc[0x18]; uvria_SituacaoJogador_3 *situacao; int16_t reserva_sprint,desconhecido_fa; int32_t peso; int16_t quadros_parado; uint16_t escala; uint8_t atributos[15];
    uint8_t desconhecido_113; uvria_TPoint ponto_tomada; uint32_t desconhecido_11c; int32_t espera_giro; int32_t proxima_acao; uint8_t muda_acao, novo_quadro;
    uint16_t desconhecido_12a; int32_t tipo_acao; uint8_t acao_bloqueada; int8_t indice_ponto; int16_t rot_acao; int16_t rot_controle; uint16_t desconhecido_136,peso_acao,desconhecido_13a; uvria_TPoint3D alvo; uvria_TPoint origem;
    uvria_TPoint3D ponto_defesa; uvria_TPoint3D chute_vel,chute_giro;
} uvria_AtletaColisao_3;

UVRIA_TAMANHO32(uvria_AtletaColisao_3,0x174);
UVRIA_LAYOUT32(uvria_AtletaColisao_3,espacos,0x8c);
typedef struct {uint8_t pronto[36];uvria_TPoint3D pontos[36];} uvria_PontosOssos_3;
#include "uvria_CBall.h"
typedef struct {uint8_t d0[0x10 + UVRIA_PONTEIROS(2)];int passo;uint8_t d14[0x20-0x14];uint16_t acao;uint8_t d22[0x6e - 0x22 + UVRIA_PONTEIROS(2)];uint16_t tipo;} uvria_AnimContato_3;
typedef struct {int quadro,total_jogadores;uvria_AtletaColisao_3 *arbitro,*outros_arbitros[2],*jogadores[2][11];uint8_t d6c[0x1e7c-0x6c + UVRIA_PONTEIROS(10)];uint32_t distancias[25][25];uint8_t d2840[0x4a30-0x2840 + UVRIA_PONTEIROS(6)];uvria_AtletaColisao_3 atletas[33];uint8_t d7a24[0x8a00-0x7a24 + UVRIA_PONTEIROS(19)];int fase,etapa,evento;uint8_t d8a0c[0x8a38-0x8a0c];int tempo,numero,lado;uint8_t d8a44[12];int origem_posse;uint8_t d8a54[0x8a68-0x8a54];int lado_toque;uint8_t d8a6c[12];int8_t numero_toque;uint8_t d8a79[0x8c3c-0x8a79 + UVRIA_PONTEIROS(2)];uvria_AtletaColisao_3 *pressao[2];uint8_t d8c44[0x8e58-0x8c44 + UVRIA_PONTEIROS(4)], proximo[2][11], a_frente[2][11], d8e84[4];uvria_TPoint3D inicio,fim;int r1,r2;uvria_AtletaColisao_3 *ultimo;uint8_t d8eac[0x8ecc-0x8eac];int16_t id_a,tipo,id_b;uint8_t d8ed2[0x9174-0x8ed2 + UVRIA_PONTEIROS(3)];int tempo_posse,tempo_toque;uint8_t d917c[0x9194-0x917c];int espera;} uvria_JogoContato_3;
UVRIA_LAYOUT32(uvria_JogoContato_3,ultimo,0x8ea8);
UVRIA_LAYOUT32(uvria_JogoContato_3,tempo_posse,0x9174);
#endif
