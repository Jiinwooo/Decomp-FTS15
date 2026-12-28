/* Ações de câmera com todos os campos que o roteiro preenche. */
#ifndef UVRIA_CNISCAMACTION_CARGA_H
#define UVRIA_CNISCAMACTION_CARGA_H
#include "uvria_CNISScene.h"
#include "uvria_CNISCamActionWait.h"
#include "uvria_CXmlUtil.h"
typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable posicao, alvo;
    int16_t duracao, distancia;
    uint16_t distancia_inicio;
    uint8_t suave, desconhecido_33;
    uint16_t tremor;
    uint8_t desconhecido_36[0x50 - 0x36];
    uint32_t contagem, periodo;
} uvria_CNISCamActionFollow_carga;
UVRIA_LAYOUT32(uvria_CNISCamActionFollow_carga, contagem, 0x50);
UVRIA_TAMANHO32(uvria_CNISCamActionFollow_carga, 0x58);
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t porcentagem, desconhecido_15;
    int16_t distancia, duracao, afastamento[2], rotacao[2], altura_inicio;
    int32_t altura;
    int16_t distancia_inicio, distancia_fim;
    uint8_t suave, desconhecido_2d[3];
    uvria_TPoint3D alvo_inicio;
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionFollowBasic_carga;
UVRIA_LAYOUT32(uvria_CNISCamActionFollowBasic_carga, altura, 0x24);
UVRIA_TAMANHO32(uvria_CNISCamActionFollowBasic_carga, 0x4c);
typedef struct {
    uvria_CNISCamAction acao;
    int16_t distancia, duracao;
    uint16_t distancia_inicio, distancia_fim;
    uint8_t suave, desconhecido_1d[3];
    uvria_TPoint3D pontos[4];
    uint16_t tremor;
    uint8_t desconhecido_52[2];
    uvria_TPoint3D origem_tremor;
    uint32_t contagem, periodo;
    uvria_CNISRelVariable posicao, alvo;
} uvria_CNISCamActionMove_carga;
UVRIA_LAYOUT32(uvria_CNISCamActionMove_carga, contagem, 0x60);
UVRIA_TAMANHO32(uvria_CNISCamActionMove_carga, 0x80);
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t porcentagem, desconhecido_15;
    int16_t duracao, distancia, afastamento[2], rotacao[2], altura_inicio;
    int32_t altura;
    uint16_t suave;
    int16_t distancia_inicio, distancia_fim;
    uint8_t desconhecido_2e[2];
    uvria_TPoint3D posicoes[2];
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionMoveBasic_carga;
UVRIA_LAYOUT32(uvria_CNISCamActionMoveBasic_carga, altura, 0x24);
UVRIA_TAMANHO32(uvria_CNISCamActionMoveBasic_carga, 0x58);
typedef struct {
    uvria_CNISCamAction acao;
    uvria_CNISRelVariable posicao, alvo;
    int16_t distancia;
    uint8_t aplicada;
} uvria_CNISCamActionSetPos_carga;
UVRIA_TAMANHO32(uvria_CNISCamActionSetPos_carga, 0x30);
typedef struct {
    uvria_CNISCamAction acao;
    uint8_t porcentagem, desconhecido_15;
    int16_t distancia, afastamento, rotacao;
    uint8_t aplicada, desconhecido_1d;
    int16_t inclinacao;
    float altura;
    uvria_CNISRelVariable alvo;
    uvria_CNISDirection direcao;
} uvria_CNISCamActionSetPosBasic_carga;
UVRIA_TAMANHO32(uvria_CNISCamActionSetPosBasic_carga, 0x34);
#endif
