/* Visões usadas nas bolas paradas e na avaliação de faltas. */
#ifndef UVRIA_LOG_3_H
#define UVRIA_LOG_3_H
#include "uvria_CTRL_3.h"
#include "uvria_CBallProj.h"
typedef struct {uint16_t id;uint8_t d02[0x6e - 2],situacao,d6f[5];} uvria_FichaLOG_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_FichaLOG_3 *elenco;uint8_t d04[0x8 + UVRIA_PONTEIROS(2)];} uvria_EquipeLOG_3;
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez;uint8_t d28[0xb8-0x28];int tempo_evento,desvio;uint8_t dc0[0xe4-0xc0];} uvria_BolaLOG_3;
typedef struct {uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];uvria_EquipeLOG_3 equipes[2];uint8_t d4a30[0x89bc - 0x4a30 + UVRIA_PONTEIROS(40)];uvria_GrupoControles_3 grupos[2];uint8_t d89fc[4];int fase,etapa;uint8_t d8a08[4];uvria_TPoint parada;uint8_t d8a14[8];int passo_fase;uint8_t d8a20[0x18];int tempo,numero,lado;uint8_t d8a44[0x8ad0-0x8a44];int16_t vantagem;uint8_t lado_falta,infrator,vitima,d8ad5[3];uvria_TPoint local_falta;uvria_CPlayer_3 *j_infrator,*j_vitima;uint8_t marcou,d8ae9[0x17];int rot;uvria_TPoint toque;int animacao;int rot_ajustada;uint8_t d8b14[0x8cd0-0x8b14 + UVRIA_PONTEIROS(6)];int proximo[2];uint8_t d8cd8[0x8e3c-0x8cd8];int pressao[2];uint8_t d8e44[0x44];uvria_TPoint ponto_anterior;uint8_t d8e90[4];uvria_TPoint ponto_atual;uint8_t d8e9c[0x9484-0x8e9c + UVRIA_PONTEIROS(4)];uvria_TPoint alvo_penalti;uint8_t d948c[8];int forca;} uvria_PartidaLOG_3;
UVRIA_LAYOUT32(uvria_PartidaLOG_3,rot,0x8b00);
UVRIA_LAYOUT32(uvria_PartidaLOG_3,ponto_atual,0x8e94);
UVRIA_TAMANHO32(uvria_BolaLOG_3,0xe4);
#endif
