/* Formação coletiva, linhas táticas e decisões sem a bola. */
#ifndef UVRIA_AITEAM_3_H
#define UVRIA_AITEAM_3_H
#include "uvria_CTeam.h"
#include "uvria_pontos.h"
#include "uvria_CMatchSetup.h"
typedef struct {uvria_TPoint p;int estado,ativo,espera;uint8_t d14[8];} uvria_ZonaTatica_3;
typedef struct {int16_t rot_destino;uint16_t rot;uvria_TPoint3D posicao;uint32_t quadros;uvria_TPoint3D velocidade;uint8_t d20[12],time,numero,fora,d2f;
int estado;uint8_t d34[0x58-0x34];uvria_TPoint destino;int16_t urgencia,urgencia_alvo;uint8_t d64[4],posse,d69[0x84-0x69];uint32_t distancia2;uint8_t d88[0xd0-0x88];int alcance;uint8_t dd4[4];
int estado_ia;uint8_t ativo_ia,dDD[7];int espera;uvria_TPoint alvo;int dist;uvria_ZonaTatica_3 *zona;uint8_t df8[0x174-0xf8];} uvria_AtletaTatica_3;
typedef struct {uint8_t d0[12];uvria_AtletaTatica_3 *j;} uvria_ControleTatica_3;
typedef struct {uint8_t automatico,total,d2[2];uvria_ControleTatica_3 *controles[6];int permite;} uvria_GrupoTatica_3;
typedef struct {uvria_TPoint p;int raio,quadrado;} uvria_ObstaculoTatica_3;
typedef struct {uvria_TPoint p;int16_t tempo;int8_t tipo,numero;} uvria_CorridaTatica_3;
typedef struct {int livre,rot;uvria_TPoint alvo;int perto;uvria_TPoint previsao;int apoio,peso;} uvria_EspacoTatico_3;
typedef struct {uint8_t d0[0x130];uvria_EspacoTatico_3 espaco[11];uvria_TPoint foco;int linha_atras,linha_frente,linha_meio;uvria_TPoint largura[3];
uvria_ZonaTatica_3 zonas[11];int8_t defesas,meias,atacantes,inicio_defesa,inicio_meio,inicio_ataque;int8_t zona_de_jogador[11],jogador_de_zona[11];int total_zonas;uint8_t ativos[11],d447;uvria_ObstaculoTatica_3 evitar[10];int total_evitar;uint8_t d4ec[0x51c-0x4ec];uvria_CorridaTatica_3 corridas[4];uint8_t d54c[0x59c-0x54c];uint16_t estrategia;uint8_t d59e[0x5bc-0x59e];int tempo_foco;uint8_t d5c0[0x608-0x5c0];} uvria_FormacaoTatica_3;
typedef struct {int quadro,total;uvria_AtletaTatica_3 *oficiais[3],*jogadores[2][11],*goleiros[2],*extras[2][4];
uint8_t d94[0x2840-0x94];uvria_CTeam times[2];uvria_AtletaTatica_3 atletas[33];uint8_t d7a24[8];uvria_FormacaoTatica_3 ia[2];
uint8_t lado_controle,d863d[3];void *controle;uint8_t d8644[0x89bc-0x8644 + UVRIA_PONTEIROS(6)];uvria_GrupoTatica_3 grupos[2];uint32_t d89fc;int fase,subfase;int fase_anterior;uvria_TPoint reinicio;uint8_t d8a14[0x8a38-0x8a14];int quadros_reinicio,batedor;int lado_reinicio;uint8_t d8a44[12];volatile int evento;uint8_t d8a54[0x8a89-0x8a54], formando, d8a8a[8], barreira, d8a93[0x8c3c-0x8a93 + UVRIA_PONTEIROS(2)];uvria_AtletaTatica_3 *pressao[2];uint8_t d8c44[8 + UVRIA_PONTEIROS(2)];uvria_AtletaTatica_3 *excluido[2];uint8_t d8c54[0x8cf0-0x8c54];int tempo_projecao[2];uint8_t d8cf8[0x8e4c-0x8cf8];int linha_corrida[2];uint8_t d8e54[0x8ece - 0x8e54 + UVRIA_PONTEIROS(1)];uint16_t paralisada;uint8_t d8ed0[0x9158-0x8ed0 + UVRIA_PONTEIROS(2)];uvria_AtletaTatica_3 *goleiro_ia;uint8_t d915c[0x9174-0x915c];int tempo_posse,tempo_disputa;uint8_t d917c[0x9214-0x917c];int limite[2];} uvria_PartidaTatica_3;
UVRIA_TAMANHO32(uvria_FormacaoTatica_3,0x608);
UVRIA_TAMANHO32(uvria_AtletaTatica_3,0x174);
UVRIA_LAYOUT32(uvria_PartidaTatica_3,ia[0].foco,0x7ce8);
UVRIA_LAYOUT32(uvria_PartidaTatica_3,limite,0x9214);
#endif
