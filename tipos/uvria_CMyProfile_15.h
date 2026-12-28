#ifndef UVRIA_CMYPROFILE_15_H
#define UVRIA_CMYPROFILE_15_H
#include "uvria_CMyProfile.h"

typedef struct { uint8_t modo, troca_automatica, opcao_4, opcao_3, opcao_2; } uvria_Controles_15;       /* na ordem do perfil; modo 0 = botões, 1 = toque */

/* as mesmas opções de uvria_CProfileGameSettings, com os nomes que o menu dá a cada uma */
typedef struct {
    int32_t modo_dificuldade;
    uint16_t dificuldade;
    int32_t duracao, idioma;                                    /* 8 */
    int32_t replay_chutes, replay_faltas, desconhecido_18, desconhecido_1c, desconhecido_20;       /* 0x10 */
    int32_t radar, nomes_dos_jogadores, desconhecido_2c, desconhecido_30, placar;       /* 0x24; nomes prováveis */
    int32_t camera, zoom, desconhecido_40, desconhecido_44, clima;      /* 0x38 */
    uvria_TMatchDateTime quando;                                /* 0x4c */
    int32_t volumes[3];                                         /* 0x64, de 0 a 10 */
    uvria_Controles_15 controles;                               /* 0x70 */
    uint8_t desconhecido_75[0x8c - 0x75];
    int32_t google_plus;                                        /* 0x8c */
    uint8_t desconhecido_90[8];
    uvria_letra nomes[3][0x100];                                /* 0x98 */
    int32_t desconhecido_698;
} uvria_Ajustes_do_perfil_15;
UVRIA_LAYOUT_FIXO(uvria_Ajustes_do_perfil_15, camera, 0x38);
UVRIA_LAYOUT_FIXO(uvria_Ajustes_do_perfil_15, quando, 0x4c);
UVRIA_LAYOUT_FIXO(uvria_Ajustes_do_perfil_15, google_plus, 0x8c);
UVRIA_TAMANHO_FIXO(uvria_Ajustes_do_perfil_15, 0x69c);

typedef struct {                                                /* uvria_CProfileInput, com o fim separado em avisos */
    uvria_CGameFeats conquistas;
    int32_t teclas[11];                                         /* 0x3c24 */
    bool viu_treino[3];                                         /* 0x3c50, nome provável */
    bool viu_escolha_de_times;
} uvria_Teclado_do_perfil_15;
UVRIA_TAMANHO32(uvria_Teclado_do_perfil_15, 0x3c54);

typedef struct { int32_t jogador, desconhecido_4, vezes; } uvria_Recorde_de_jogador_15;
typedef struct { uvria_letra nome[36]; int32_t valor; } uvria_Recorde_com_nome_15;
UVRIA_TAMANHO_FIXO(uvria_Recorde_com_nome_15, 0x4c);

typedef struct {
    uvria_CUserStats total[UVRIA_ESTATISTICAS];                 /* desde sempre */
    uvria_CUserStats periodo[UVRIA_ESTATISTICAS];               /* 0x2f4, soma junto com a outra */
    uvria_CMultiplayerMatchInfo adversarios;                    /* 0x5e8 */
    uvria_CMultiplayerTeamsUsed times_usados;                   /* 0x5f0 */
    int8_t quantas_online;                                      /* 0x5f8, até 5 */
    uvria_TPartidaOnline online[UVRIA_PARTIDAS_ONLINE];         /* 0x5fc, a mais nova primeiro */
    uvria_Recorde_de_jogador_15 artilheiro, desconhecido_1094, garcom, desconhecido_10ac;      /* 0x1088; os nomes são prováveis */
    uvria_Recorde_com_nome_15 compra, gols, passes;             /* 0x10b8; idem */
    int16_t quantos_valores;                                    /* 0x119c */
    int32_t *valores;
    int32_t premio, desconhecido_11a8;                          /* 0x11a4 */
    bool nao_atualiza_do_servidor;                              /* 0x11ac, nome provável */
    uint8_t desconhecido_11ad[0x23];
} uvria_Estatisticas_do_perfil_15;
UVRIA_LAYOUT32(uvria_Estatisticas_do_perfil_15, compra, 0x10b8);
UVRIA_LAYOUT32(uvria_Estatisticas_do_perfil_15, quantos_valores, 0x119c);
UVRIA_LAYOUT32(uvria_Estatisticas_do_perfil_15, premio, 0x11a4);
UVRIA_TAMANHO32(uvria_Estatisticas_do_perfil_15, 0x11d0);

typedef struct {
    int32_t versao;                                             /* gravada como 2 */
    int32_t versao_jogo;                                        /* 4 */
    int16_t time_favorito;                                      /* 8, menor que zero = nenhum */
    int32_t desconhecido_c;
    int32_t tipo_usuario;                                       /* 0x10, 1 = já comprou */
    int32_t desconhecido_14;
    int32_t vitorias_antes;                                     /* 0x18, as que já havia ao trocar de versão */
    uvria_Estatisticas_do_perfil_15 estatisticas;                       /* 0x1c */
    uvria_CProfileFeats conquistas;                             /* 0x11ec */
    uvria_Teclado_do_perfil_15 teclado;                                /* 0x4e18 */
    bool treino_penalti[4];                                     /* 0x8a6c */
    int32_t creditos, desconhecido_8a74, creditos_ganhos, creditos_gastos;      /* 0x8a70 */
    int32_t desconhecido_8a80;
    uint8_t desconhecido_8a84[2], desconhecido_8a86;
    int32_t desconhecido_8a88;                                  /* -1 = nada */
    uint8_t desconhecido_8a8c;
    bool viu_facebook, viu_twitter;                             /* 0x8a8d: já ganhou os créditos da visita */
    uint8_t desconhecido_8a8f;
    uint32_t ajudas_vistas;                                     /* 0x8a90 */
    int32_t xp;
    int32_t desconhecido_8a98[8][4];
    uint8_t desconhecido_8b18[0x8b9c - 0x8b18], desconhecido_8b9c, desconhecido_8b9d;
    int32_t creditos_a_dar, xp_a_dar;                           /* 0x8ba0 */
    bool boas_vindas, credito_gratis_na_tela;
    bool itens[6];                                              /* 0x8baa, EUnlockable; 0 = passe VIP */
    int32_t dia_do_desafio;                                     /* 0x8bb0: último dia em que jogou a partida diária */
    uint8_t desconhecido_8bb4[4];
    int32_t treinos;                                            /* 0x8bb8 */
    uint8_t desconhecido_8bbc[0x8bd8 - 0x8bbc];
    uvria_Ajustes_do_perfil_15 opcoes;                          /* 0x8bd8 */
    uint8_t desconhecido_9274[0x20];
} uvria_Perfil_15;
UVRIA_LAYOUT32(uvria_Perfil_15, teclado, 0x4e18);
UVRIA_LAYOUT32(uvria_Perfil_15, viu_facebook, 0x8a8d);
UVRIA_LAYOUT32(uvria_Perfil_15, dia_do_desafio, 0x8bb0);
UVRIA_LAYOUT32(uvria_Perfil_15, xp, 0x8a94);
UVRIA_LAYOUT32(uvria_Perfil_15, opcoes, 0x8bd8);
UVRIA_TAMANHO32(uvria_Perfil_15, 0x9294);
#endif
