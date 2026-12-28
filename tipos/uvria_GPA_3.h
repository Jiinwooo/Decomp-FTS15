/* Ações da partida: seleção e conclusão do chute. */
#ifndef UVRIA_GPA_3_H
#define UVRIA_GPA_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CBallProj.h"
typedef struct {uint8_t d0[0x18 + UVRIA_PONTEIROS(1)];uvria_TPoint alvo;} uvria_ControleChute_3;
typedef struct {uint8_t ativo,pad1[3];uvria_TPoint alvo;uint8_t padc[4];int16_t jogador;uint8_t pad12[2];int tempo;uint8_t pad18[16 + UVRIA_PONTEIROS(1)];} uvria_PasseChute_3;
typedef struct {
    int quadro;uint8_t d4[0x10 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x8a00-0x6c + UVRIA_PONTEIROS(68)];
    int fase,etapa;uint8_t d8a08[0x30];int tempo,numero,lado;uint8_t d8a44[0x1c];int ultima_acao;uint8_t d8a64[0x3a], rasteiro, aereo, especial, d8aa1[0x8aec-0x8aa1 + UVRIA_PONTEIROS(2)];int16_t drible_rot;int8_t drible_time,drible_numero;uvria_TPoint drible_inicio;uint8_t d8af8[0x8c3c-0x8af8];uvria_CPlayer_3 *pressao[2];uint8_t d8c44[0x24 + UVRIA_PONTEIROS(4)];int distancia_trave[2];uint8_t d8c70[0x80];int tempo_intercepta[2];uint8_t d8cf8[0x8ecc-0x8cf8 + UVRIA_PONTEIROS(1)];int16_t lado_cancelado,motivo_cancelado,alvo_cancelado;uint8_t d8ed2[2];uvria_PasseChute_3 passe[2];uint8_t d8f24[0x9170-0x8f24 + UVRIA_PONTEIROS(1)];int sem_passe,sem_chute;uint8_t d9178[0x10];int passes[2];uint8_t d9190[4];int bola_sem_toque,limite_bola,tempo_aereo;
} uvria_PartidaChute_3;
typedef struct {int d0[3 + UVRIA_PONTEIROS(2) / 4];uint32_t flags;} uvria_AnimChute_3;
UVRIA_LAYOUT32(uvria_PartidaChute_3,tempo_intercepta,0x8cf0);
UVRIA_LAYOUT32(uvria_PartidaChute_3,tempo_aereo,0x919c);
UVRIA_LAYOUT32(uvria_ControleChute_3,alvo,0x18);
#endif
