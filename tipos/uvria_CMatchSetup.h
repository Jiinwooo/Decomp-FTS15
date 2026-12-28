/* Tipos de CMatchSetup (FTS15): como a partida vai ser jogada. */
#ifndef UVRIA_CMATCHSETUP_H
#define UVRIA_CMATCHSETUP_H
#include "uvria_CTeamManagement.h"

typedef struct {
    int32_t lado;                       /* 0 casa, 1 fora, 2 ninguém */
    uint8_t opcoes[4];
    uint8_t desconhecido_8, desconhecido_9[3];
    int32_t controle;                   /* 0xc, -1 = nenhum */
} uvria_TControlSettings;
UVRIA_TAMANHO_FIXO(uvria_TControlSettings, 0x10);
enum { UVRIA_LADO_NINGUEM = 2 };
enum { UVRIA_CLIMA_SOL, UVRIA_CLIMA_CHUVA, UVRIA_CLIMA_NEVE, UVRIA_CLIMA_SORTEIA };
enum { UVRIA_MODO_AMISTOSO = 0, UVRIA_MODO_CARREIRA = 2, UVRIA_MODO_TREINO = 7 };   /* nomes prováveis */
typedef struct {
    uint8_t desconhecido_0[0xfc8];
    float longitude, latitude;          /* 0xfc8, do estádio */
    int32_t giro;                       /* 0xfd0, graus que o estádio está virado */
    uint8_t desconhecido_fd4[8];
} uvria_AmbienteDaPartida;
UVRIA_TAMANHO_FIXO(uvria_AmbienteDaPartida, 0xfdc);
typedef struct {
    bool retomada;
    int32_t hora_do_dia;                /* ETimeOfDay */
    bool refletores;
    int32_t modo;                       /* 0xc, -1 sem partida */
    int32_t tipo_jogo;                  /* 0x10, na carreira 3 é copa */
    bool desconhecido_14;
    int32_t desconhecido_18, desconhecido_1c;
    bool desconhecido_20;               /* ligado, 0x24 e 0x28 valem sempre 1 */
    int32_t desconhecido_24;
    bool desconhecido_28, desconhecido_29;
    int32_t duracao_tempo;              /* 0x2c */
    int32_t desconhecido_30;
    bool lesoes, cartoes, impedimentos; /* 0x34 */
    int32_t dificuldade;                /* 0x38 */
    bool replay_chutes, replay_faltas, ajusta_dificuldade;  /* 0x3c */
    uvria_TControlSettings controles[5];        /* 0x40 */
    uvria_AmbienteDaPartida ambiente;   /* 0x90, TEnvConfig */
    int32_t ano, mes;                   /* 0x106c */
    int32_t dia, hora, minuto;          /* 0x1074, dia -1 = sortear o horário */
    int32_t desconhecido_1080;
    int32_t clima;                      /* 0x1084 */
    int32_t ceu;                        /* 0x1088, qual desenho de céu; -1 nenhum */
    int32_t bola;                       /* 0x108c, EBall */
    int32_t desconhecido_1090;
    float sol[3];                       /* 0x1094 */
    int32_t nascer_do_sol, por_do_sol;  /* 0x10a0 */
    int32_t publico, temperatura;       /* 0x10a8 */
    int32_t times[2];                   /* 0x10b0 */
    uvria_CTeamManagement *tecnicos_antes[2], *tecnicos_no_jogo[2];     /* 0x10b8 */
    int32_t uniformes[2], uniformes_goleiro[2], uniforme_juiz;          /* 0x10c8 */
    int32_t uniformes_padrao[2];        /* 0x10dc, o que a escolha automática daria */
    uint8_t desconhecido_10e4[0x10f0 - 0x10e4];
    uint8_t fim_a, fim_b;               /* 0x10f0; o bit 7 de fim_b é outra coisa */
    bool multijogador;
    int32_t jogador_local, total_jogadores;     /* 0x10f4, só no multijogador */
    void *conquistas;                   /* 0x10fc, uvria_CGameFeats do perfil; só na carreira */
    int32_t desconhecido_1100;
    int16_t mudanca_dificuldade;         /* 0x1104 */
    uint8_t desconhecido_1106[2];
} uvria_TMatchSetupInfo;
UVRIA_LAYOUT_FIXO(uvria_TMatchSetupInfo, lesoes, 0x34);
UVRIA_LAYOUT_FIXO(uvria_TMatchSetupInfo, controles, 0x40);
UVRIA_LAYOUT_FIXO(uvria_TMatchSetupInfo, publico, 0x10a8);
UVRIA_LAYOUT32(uvria_TMatchSetupInfo, uniformes, 0x10c8);
UVRIA_LAYOUT32(uvria_TMatchSetupInfo, fim_a, 0x10f0);
UVRIA_TAMANHO32(uvria_TMatchSetupInfo, 0x1108);
#endif
