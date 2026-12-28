#ifndef UVRIA_GAI_3_H
#define UVRIA_GAI_3_H
#include "uvria_GA_3.h"
#include "uvria_CMatchSetup.h"
typedef struct { uvria_TPoint3D posicao,velocidade;int giro[3],rapidez_plana;uint8_t d28[0x74-0x28];uvria_TPoint futura;int altura_futura;uint8_t d80[0x28];int tempo_previsao;uint8_t dac[12];int tempo_chute,largura_chute;uint8_t dc0[12];uvria_TPoint chegada;int tempo_chegada; } uvria_BolaGAI_3;
UVRIA_LAYOUT32(uvria_BolaGAI_3,futura,0x74);
typedef struct {
    int16_t rot_destino;uint16_t rot;uvria_TPoint3D posicao;uint32_t quadros;uvria_TPoint3D velocidade;
    uint8_t d20[12],time,numero,trava,d2f;int estado;int16_t queda,d36;int anim;uint8_t d3c[0x2c],cabeca_presa,d69[0xd0-0x69];uint32_t tempo_bola;int dist_bola,estado_ia;uint8_t ddc[2];int16_t tempo_defesa;uint8_t de0[4];int reacao;uint8_t de8[0x1c + UVRIA_PONTEIROS(1)];uint8_t atributos[15];uint8_t d113;uvria_TPoint ponto_tomada;int dist_tomada;
    int espera_giro,proxima_acao;uint8_t d128[12];int16_t rot_controle; uint8_t d136[62];
} uvria_GoleiroGAI_3;
UVRIA_LAYOUT32(uvria_GoleiroGAI_3,tempo_defesa,0xde);
UVRIA_LAYOUT32(uvria_GoleiroGAI_3,rot_controle,0x134);
typedef struct {uint8_t d0[12];uvria_GoleiroGAI_3 *atleta;int8_t numero;uint8_t d11[0x40],pressiona;} uvria_ControleGAI_3;
typedef struct {uint8_t d0,total,cpu,d3;uvria_ControleGAI_3 *controles[6]; int32_t individual;} uvria_ControlesGAI_3;
typedef struct {uvria_GoleiroGAI_3 *jogadores[11];} uvria_ElencoGAI_3;
typedef struct {uint8_t ativo,d1[15];int16_t numero;uint8_t d12[22 + UVRIA_PONTEIROS(1)];} uvria_LocoGAI_3;
typedef struct {int dist;uint8_t d4[0x28];} uvria_ZonaGAI_3;
typedef struct {uint16_t id;} uvria_InfoGAI_3;
typedef struct {uint8_t d0[0x28];unsigned defesas;uint8_t d2c[0x1c];unsigned participacoes;} uvria_StatsGAI_3;
typedef struct { uint8_t inicio_do_item[0x10ec];uvria_InfoGAI_3 *info;uint8_t resto[0x8 + UVRIA_PONTEIROS(2)];} uvria_EquipeGAI_3;
typedef struct {
    uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_ElencoGAI_3 elenco[2];uvria_GoleiroGAI_3 *goleiros[2];uint8_t d74[0x2840 - 0x74 + UVRIA_PONTEIROS(8)];uvria_EquipeGAI_3 equipes[2];
    uint8_t d4a30[0x89bc - 0x4a30 + UVRIA_PONTEIROS(40)];uvria_ControlesGAI_3 inputs[2];uint8_t d89fc[4];int modo;uint8_t d8a04[0x14];int efeito;uint8_t d8a1c[0x1c];int tempo,numero,lado;uint8_t d8a44[0x24];int time_toque;
    uint8_t d8a6c[16];int lado_defesa;uint8_t d8a80[10], trava, d8a8b[7], recuo, d8a93[0x19], disputa, d8aad[0x50 + UVRIA_PONTEIROS(2)], especial, d8afe[0x1e];uvria_ZonaGAI_3 zonas[2];uint8_t d8b74[0x8c4c-0x8b74 + UVRIA_PONTEIROS(4)];uvria_GoleiroGAI_3 *rival[2];uint8_t d8c54[0x14];int espaco[2],ritmos[2];uint8_t d8c78[0x68];int candidato[2];uint8_t d8ce8[8];int tempo_equipe[2];uint8_t d8cf8[0x8e3c-0x8cf8];int vantagem[2];uint8_t d8e44[18], apoio[2], d8e58[0x7c + UVRIA_PONTEIROS(1)];uvria_LocoGAI_3 loco[2];uint8_t d8f24[0x915c-0x8f24 + UVRIA_PONTEIROS(1)];int atraso_toque,d9160,espera_defesa;uint8_t d9168[0x70];int evento;
    uint8_t d91dc[0x9430-0x91dc],penalti,d9431[3];int cobrador;uint8_t d9438[0x34];int canto,altura;
    uint8_t d9474[0x24];int reacao,aleatorio;
} uvria_JogoGAI_3;
UVRIA_LAYOUT32(uvria_JogoGAI_3,equipes,0x2840);
UVRIA_LAYOUT32(uvria_JogoGAI_3,espera_defesa,0x9164);
UVRIA_LAYOUT32(uvria_JogoGAI_3,altura,0x9470);
UVRIA_LAYOUT32(uvria_JogoGAI_3,aleatorio,0x949c);
#endif
