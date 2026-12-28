/* Ato, cena e som inteiros, como o roteiro preenche. */
#ifndef UVRIA_CNISSCENE_CARGA_H
#define UVRIA_CNISSCENE_CARGA_H
#include "uvria_CNISPlayerSeq.h"
#include "uvria_CNISCamAction.h"
typedef struct { uint32_t id; int32_t *animacoes; uint8_t variantes; } uvria_ListaAnim_carga;
typedef struct { uvria_ListaAnim_carga **lista; uint8_t total; } uvria_CNISAnimManager_carga;
UVRIA_TAMANHO32(uvria_ListaAnim_carga, 0xc);
UVRIA_TAMANHO32(uvria_CNISAnimManager_carga, 8);
typedef struct {
    int32_t tipo, quadro, som, numero;
    bool tocou;
} uvria_CNISSound_carga;
UVRIA_TAMANHO_FIXO(uvria_CNISSound_carga, 0x14);
enum { UVRIA_SONS_CENA = 4, UVRIA_ATORES_CENA = 33, UVRIA_CENAS_ATO = 20 };
typedef struct { uvria_CNISSound_carga *faixas[UVRIA_SONS_CENA]; } uvria_SonsCena_carga;
typedef struct { uint16_t selecao; int16_t numero; } uvria_TSeqPlayerData_carga;      /* selecao: time nos bits 0 a 4, jogador nos bits 5 a 10 */
typedef struct { uvria_CPlayer *atores[UVRIA_ATORES_CENA]; } uvria_ListaDeAtores_nis;
typedef struct { uvria_TSeqPlayerData_carga selecoes[UVRIA_ATORES_CENA]; } uvria_ListaDeSelecoes_nis;
typedef struct uvria_CNISAct_carga uvria_CNISAct_carga;
typedef struct {
    uvria_CNISAct_carga *ato;
    int32_t maximo;
    int16_t tempo, duracao;
    uint8_t total, principais, desconhecido_e[2];
    uvria_TSeqPlayerData_carga *selecoes;
    uvria_CNISPlayerSeq *sequencias[UVRIA_ATORES_CENA];
    uvria_CPlayer **atores;
    uvria_CNISCamAction *camera, *camera_inicial;
    bool camera_ativa;
    uint8_t desconhecido_a5[3];
    uint32_t reserva_area[2], reserva_outros[2];
    int16_t avisos[2];                  /* 0xb8, CallbackID */
    uint32_t opcoes;
    uvria_CNISRelVariable fogos, fontes[2], podio;
    uvria_CNISDirection direcao_podio;
    uvria_CNISRelVariable confete;
    uvria_CNISDirection direcao_base;
    uvria_CNISRelVariable base;
    bool valida;                        /* 0x110 */
    uint8_t desconhecido_111[3];
    uvria_CNISRelVariable *centro_area;
    uint8_t raio_area;
    int8_t lados_outros[5];
    uint8_t total_outros, por_time[5];  /* 0x11e */
    int8_t direcao;
    bool calcula_direcao, termina_se_seguindo, nao_altera_campo;
    uint8_t modo;                       /* bit 1: devolve os jogadores ao lugar */
    bool restaura_bola;
    uint8_t desconhecido_12a[2];
    uvria_SonsCena_carga *sons;
    int32_t total_sons[UVRIA_SONS_CENA];
} uvria_CNISScene_carga;
UVRIA_LAYOUT32(uvria_CNISScene_carga, camera, 0x9c);
UVRIA_LAYOUT32(uvria_CNISScene_carga, avisos, 0xb8);
UVRIA_LAYOUT32(uvria_CNISScene_carga, valida, 0x110);
UVRIA_LAYOUT32(uvria_CNISScene_carga, por_time, 0x11f);
UVRIA_LAYOUT32(uvria_CNISScene_carga, sons, 0x12c);
UVRIA_TAMANHO32(uvria_CNISScene_carga, 0x140);
struct uvria_CNISAct_carga {
    uint32_t tempo;
    uint8_t total, atual, jogadores[2][6], equipe, quantos_a, quantos_b;
    uint8_t pula_para;                  /* 0x15 */
    bool nao_pula;
    uint8_t desconhecido_17;
    uint32_t opcoes;                    /* 0x18 */
    bool repete, restaura_jogadores, restaura_bola, congela_bola;
    uvria_CNISScene_carga *cenas[UVRIA_CENAS_ATO];
    bool nao_altera_campo;
    uint8_t desconhecido_71[3];
    uvria_CNISAnimManager_carga *animacoes;
    bool carregado;                     /* 0x78 */
};
UVRIA_LAYOUT32(uvria_CNISAct_carga, repete, 0x1c);
UVRIA_LAYOUT32(uvria_CNISAct_carga, animacoes, 0x74);
UVRIA_TAMANHO32(uvria_CNISAct_carga, 0x7c);
#endif
