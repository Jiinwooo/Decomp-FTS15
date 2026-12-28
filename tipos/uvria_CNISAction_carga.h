/* Ações de cena com todos os campos que o roteiro preenche. */
#ifndef UVRIA_CNISACTION_CARGA_H
#define UVRIA_CNISACTION_CARGA_H
#include "uvria_CNISActionFakeSub.h"
#include "uvria_CNISActionFollow.h"
#include "uvria_CNISActionHappy.h"
#include "uvria_CNISActionHide.h"
#include "uvria_CNISActionIdle.h"
#include "uvria_CNISActionSad.h"
#include "uvria_CNISActionSetPos.h"
#include "uvria_CNISActionStop.h"
#include "uvria_CNISActionWait.h"
#include "uvria_CNISActionWalkWithBall.h"
#include "uvria_CXmlUtil.h"
typedef struct {
    uvria_CNISAction acao;
    uint16_t duracao;
    uint8_t canto_longe, canto_perto;
    uvria_TPoint destino;
    uint8_t olha_bola, gesticula;
} uvria_CNISActionManagerFollow_carga;
UVRIA_TAMANHO32(uvria_CNISActionManagerFollow_carga, 0x24);
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
    uvria_CNISDirection direcao, face;
    uint8_t modo, urgencia;             /* modo: 0 até um ponto, 1 direção e distância, 2 inválida */
    int16_t duracao, rotacao;
    uint16_t distancia;
    uvria_TPoint destino;
} uvria_CNISActionMove_carga;
UVRIA_TAMANHO32(uvria_CNISActionMove_carga, 0x38);
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
    uvria_TPoint destino, alvo;
    uint8_t iniciou, desconhecido_31;
    uint16_t animacao;
    uint32_t id_animacao;
} uvria_CNISActionPickUpBall_carga;
UVRIA_TAMANHO32(uvria_CNISActionPickUpBall_carga, 0x38);
typedef struct {
    uvria_CNISAction acao;
    uint32_t animacao;
    int16_t limite;
    int8_t cache;
    uint8_t desconhecido_1b;
    int32_t animacao_atual;
    bool tocando;
    int8_t percentual;
    uint8_t modo, desconhecido_23;
    uvria_CNISRelVariable origem, destino;
    int16_t quadro_impulso;
    uint8_t desconhecido_3e[2];
    uvria_TPoint3D passo;
    bool aplicou;
    uint8_t desconhecido_4d;
    int16_t duracao;
} uvria_CNISActionPlayAnim_carga;
UVRIA_TAMANHO32(uvria_CNISActionPlayAnim_carga, 0x50);
typedef struct {
    uvria_CNISAction acao;
    uvria_CNISRelVariable posicao;
    int8_t urgencia;
    uint8_t desconhecido_21[3];
    uint32_t animacao;
    uvria_TPoint alvo;
    bool iniciou;
} uvria_CNISActionPutBallDown_carga;
UVRIA_TAMANHO32(uvria_CNISActionPutBallDown_carga, 0x34);
typedef struct {
    uvria_CNISAction acao;
    bool troca_lados;
} uvria_CNISActionSetFormationPos_carga;
UVRIA_TAMANHO32(uvria_CNISActionSetFormationPos_carga, 0x18);
#endif
