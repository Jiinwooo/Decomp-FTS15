#ifndef UVRIA_GDIFF_3_H
#define UVRIA_GDIFF_3_H
#include "uvria_CTRL_3.h"
typedef struct {
    int nivel,fracao,pontos,passo,alcance,ritmo,espera;
    int sorteio_curto,sorteio_longo,ruido,distancia,antecedencia,toque;
    int fator,janela,erro,arranque,forca,ajuste,desarme,variacao[3];
} uvria_DificuldadeGDIFF_3;
UVRIA_TAMANHO32(uvria_DificuldadeGDIFF_3,0x5c);
typedef struct {
    uint8_t d0[0xec];int pesos[17];uint8_t d130[0x5bc-0x130];int reacao,sem_posse,com_posse,ruido,alcance,limite_passes,limite_chute;
    uint8_t d5d8[12];int chance;uint8_t d5e8[0x608-0x5e8];
} uvria_PesosGDIFF_3;
UVRIA_LAYOUT32(uvria_PesosGDIFF_3,chance,0x5e4);
typedef struct {uint8_t d0[0x7a2c + UVRIA_PONTEIROS(74)];uvria_PesosGDIFF_3 equipe[2];uint8_t d863c[0x8a08-0x863c + UVRIA_PONTEIROS(19)];int transicao;uint8_t d8a0c[0x2c];int tempo,numero,lado,portador[2];uint8_t d8a4c[0x8c68-0x8a4c + UVRIA_PONTEIROS(8)];int espaco[2];uint8_t d8c70[0x9174-0x8c70 + UVRIA_PONTEIROS(4)];int posse,tempo_lance;} uvria_PartidaGDIFF_3;
UVRIA_LAYOUT32(uvria_PartidaGDIFF_3,tempo,0x8a38);
typedef struct {uvria_TPoint3D posicao,velocidade;int giro[3],rapidez_plana;} uvria_BolaGDIFF_3;
#endif
