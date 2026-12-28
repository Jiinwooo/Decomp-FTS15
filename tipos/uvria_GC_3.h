#ifndef UVRIA_GC_3_H
#define UVRIA_GC_3_H
#include "uvria_CTRL_3.h"
typedef struct {uint16_t id;uint8_t restante[0x72];} uvria_DadosAtletaGC_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_DadosAtletaGC_3 *elenco;uint8_t d4[0x8 + UVRIA_PONTEIROS(2)];} uvria_EquipeGC_3;
typedef struct {int quadro;uint8_t d4[16 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *jogadores[2][11];uint8_t d6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];uvria_EquipeGC_3 equipes[2];
    uint8_t d4a30[0x8640 - 0x4a30 + UVRIA_PONTEIROS(33)];uvria_ControlePartida_3 *local;uint8_t d8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];uvria_GrupoControles_3 grupos[2];
    uint8_t d89fc[4];int modo,fase;uint8_t d8a08[16];int efeito,etapa;uint8_t d8a20[0x18];
    int tempo,numero,lado;uint8_t d8a44[0x5a], comentario, d8a9f[12], vez, disputa, d8aad[0x8aec-0x8aad + UVRIA_PONTEIROS(2)];int16_t drible_rot;int8_t drible_time,drible_numero;uvria_TPoint drible_inicio;uint8_t d8af8[8];int angulo;uint8_t d8b04[8];int espera;
    uint8_t d8b10[0x8c3c-0x8b10];uvria_CPlayer_3 *pressao[2];uint8_t d8c44[8 + UVRIA_PONTEIROS(2)];uvria_CPlayer_3 *marcador[2];uint8_t d8c54[0x14];int espaco[2],ritmo[2];uint8_t d8c78[0x8cd0-0x8c78];int marcado[2];uint8_t d8cd8[0x9170-0x8cd8 + UVRIA_PONTEIROS(4)];int idade_bola,idade_posse,idade_lance;uint8_t d917c[0x1c];int intervalo_drible;uint8_t d919c[4];int posse_equipe[2];uint8_t d91a8[0x9364-0x91a8],origem[2],d9366[0x943c-0x9366];
    int cobrador;uint8_t d9440[0x1c];uvria_TPoint toque_gol;uint8_t d9464[8];int canto,altura;
    uvria_TPoint toque_chute,mira;uvria_TPoint3D alvo;int inicio,forca;
} uvria_PartidaGC_3;
UVRIA_LAYOUT32(uvria_PartidaGC_3,grupos,0x89bc);
UVRIA_LAYOUT32(uvria_PartidaGC_3,angulo,0x8b00);
UVRIA_LAYOUT32(uvria_PartidaGC_3,alvo,0x9484);
typedef struct {uvria_TPoint3D posicao,velocidade;int derivados[3],rapidez_plana,rapidez_total;uint8_t d2c[0x9c-0x2c];int alcance_chute;} uvria_BolaGC_3;
#endif
