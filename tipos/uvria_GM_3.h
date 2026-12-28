/* Geometria, elenco e fluxo do torneio. */
#ifndef UVRIA_GM_3_H
#define UVRIA_GM_3_H
#include "uvria_CPlayer_3.h"
#include "uvria_CBall.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CSeasonSchedule.h"
typedef struct {uvria_TPoint3D posicao,velocidade,giro;int rapidez_plana;uint8_t d28[0x74-0x28];uvria_TPoint projecao;} uvria_BolaGM_3;
typedef struct {
    int quadro;uint8_t d04[4];uvria_CPlayer_3 *arbitro,*bandeira_esq,*bandeira_dir, *jogadores[2][11];
    uint8_t d6c[0x8b18-0x6c + UVRIA_PONTEIROS(70)], atacante[2], d8b1a[2];
    int bola_atual[2][11],gol_proprio[2][11],gol_adversario[2][11],melhor_defesa[2],melhor_ataque[2],menor_atual[2];
    uvria_CPlayer_3 *pressao[2],*futuro[2],*marcador[2];int menor_linha[2];uint8_t lado_posse,defensor[2],d8c5f;
    int quadrado_trave[2],linear_trave[2],distancia_gol[2],bola_prevista[2][11],mais_perto[2],mais_perto_linha[2];uint8_t d8ce0[0x24];
    int menor_prevista[2],indice_previsto[2];uvria_TPoint intersecao[2][11];int alcance[2][11];uint8_t cobertura[2][11],d8e32[2];int indice[2],pressao_final[2];uvria_TPoint bola_livre;uint8_t d8e4c[10],aproxima[2],d8e58[0x2c];int distancia_arbitro;
} uvria_PartidaGM_3;
UVRIA_LAYOUT32(uvria_PartidaGM_3,bola_atual,0x8b1c);
UVRIA_LAYOUT32(uvria_PartidaGM_3,distancia_arbitro,0x8e84);
UVRIA_LAYOUT32(uvria_BolaGM_3,projecao,0x74);
UVRIA_LAYOUT32(uvria_PartidaGM_3,jogadores,0x14);
UVRIA_LAYOUT32(uvria_PartidaGM_3,intersecao,0x8d14);
UVRIA_LAYOUT32(uvria_PartidaGM_3,bola_livre,0x8e44);
#endif
