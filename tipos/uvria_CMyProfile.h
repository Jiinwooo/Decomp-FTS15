/* Tipos do perfil do jogador (FTS15): créditos, XP, estatísticas, conquistas e opções. É o profiledata.dat. */
#ifndef UVRIA_CMYPROFILE_H
#define UVRIA_CMYPROFILE_H
#include "uvria_fts15_tipos.h"

typedef struct {                        /* TMatchInfo: um resultado para guardar */
    int16_t time_casa, time_fora;
    int16_t casa, fora;                 /* gols */
    int16_t penaltis_casa, penaltis_fora;       /* nome provável */
} uvria_TMatchInfo;
UVRIA_TAMANHO_FIXO(uvria_TMatchInfo, 0xc);

typedef struct {
    int32_t iniciados, jogos, abandonados;
    int32_t vitorias, empates, derrotas;        /* 0xc */
    int32_t gols_pro, gols_contra;              /* 0x18 */
    int32_t sem_sofrer;                         /* 0x20 */
    int32_t desconhecido_24, desconhecido_28;
    uint8_t desconhecido_2c[4];
    uvria_TMatchInfo maior_vitoria, maior_derrota, ultimo;      /* 0x30 */
} uvria_CUserStats;
UVRIA_LAYOUT_FIXO(uvria_CUserStats, maior_vitoria, 0x30);
UVRIA_TAMANHO_FIXO(uvria_CUserStats, 0x54);

enum { UVRIA_ESTATISTICAS = 9, UVRIA_ESTATISTICA_ONLINE = 8 };      /* EStatsType: 0 tudo?, 1 a 5 contra o jogo, 6 a 8 contra gente */
typedef struct {
    uvria_letra nome[0x100];                                    /* do adversário */
    int32_t time_casa, time_fora;                               /* 0x200, -2 = vazio */
    int32_t gols_casa, gols_fora;
    int32_t resultado, tipo, meu_time;                          /* 0x210 */
} uvria_TPartidaOnline;                                         /* uma das últimas partidas contra gente */
UVRIA_LAYOUT_FIXO(uvria_TPartidaOnline, resultado, 0x210);
UVRIA_TAMANHO_FIXO(uvria_TPartidaOnline, 0x21c);
enum { UVRIA_PARTIDAS_ONLINE = 5 };
typedef struct { uvria_letra nome[0x100]; int32_t vezes; } uvria_TAdversario;
typedef struct { int32_t time, vezes; } uvria_TTimeUsado;
UVRIA_TAMANHO_FIXO(uvria_TAdversario, 0x204);
typedef struct { int16_t quantos; uvria_TAdversario *lista; } uvria_CMultiplayerMatchInfo;
typedef struct { int16_t quantos; uvria_TTimeUsado *lista; } uvria_CMultiplayerTeamsUsed;
enum { UVRIA_VALORES_ESTATISTICA = 0x40 };
typedef struct { int32_t jogador; int16_t time; int32_t valor; } uvria_RecordeDoJogador;
typedef struct { uint8_t desconhecido_0[0x48]; int32_t valor; } uvria_RecordeDaCompra;  /* THighStatInfoName: tem os nomes */
UVRIA_TAMANHO_FIXO(uvria_RecordeDaCompra, 0x4c);
typedef struct {                                                /* CManagerModeStats */
    uvria_RecordeDoJogador gols_no_jogo, gols_na_liga;          /* 0 */
    uvria_RecordeDoJogador passes_no_jogo, passes_na_liga;      /* 0x18 */
    uvria_RecordeDaCompra compras[3];                           /* 0x30, por EHighStatNameType */
    int16_t quantos_valores;                                    /* 0x114 */
    int32_t *valores;                                           /* títulos por ETournamentID */
    int32_t maior_investimento, obras;              /* 0x11c; obras começadas no estádio */
} uvria_NumerosDoTreinador;
UVRIA_LAYOUT32(uvria_NumerosDoTreinador, quantos_valores, 0x114);
UVRIA_LAYOUT32(uvria_NumerosDoTreinador, obras, 0x120);
typedef struct {
    uvria_CUserStats total[UVRIA_ESTATISTICAS];                 /* desde sempre */
    uvria_CUserStats periodo[UVRIA_ESTATISTICAS];               /* 0x2f4, soma junto com a outra */
    uvria_CMultiplayerMatchInfo adversarios;                    /* 0x5e8 */
    uvria_CMultiplayerTeamsUsed times_usados;                   /* 0x5f0 */
    int8_t quantas_online;                                      /* 0x5f8, até 5 */
    uvria_TPartidaOnline online[UVRIA_PARTIDAS_ONLINE];         /* 0x5fc, a mais nova primeiro */
    uvria_NumerosDoTreinador treinador;                         /* 0x1088 */
    bool nao_atualiza_do_servidor;                              /* 0x11ac, nome provável */
    uint8_t desconhecido_11ad[0x23];
} uvria_CProfileStats;
UVRIA_LAYOUT_FIXO(uvria_CProfileStats, adversarios, 0x5e8);
UVRIA_LAYOUT32(uvria_CProfileStats, online, 0x5fc);
UVRIA_LAYOUT32(uvria_CProfileStats, nao_atualiza_do_servidor, 0x11ac);
UVRIA_LAYOUT32(uvria_CProfileStats, treinador, 0x1088);
UVRIA_TAMANHO32(uvria_CProfileStats, 0x11d0);

enum { UVRIA_CONQUISTAS = 30, UVRIA_LIDAS = 0x40 };
typedef struct {
    const void *vt;
    uint8_t desconhecido_4, concluidas[UVRIA_CONQUISTAS], desconhecido_23;
    uvria_letra ids[UVRIA_CONQUISTAS][0x100];                   /* 0x24, da loja */
} uvria_CGameFeats;
UVRIA_LAYOUT32(uvria_CGameFeats, ids, 0x24);
UVRIA_TAMANHO32(uvria_CGameFeats, 0x3c24);
typedef struct {
    uvria_CGameFeats conquistas;
    int32_t quantas;                                            /* 0x3c24 */
    bool *marcas;
} uvria_CProfileFeats;
UVRIA_TAMANHO32(uvria_CProfileFeats, 0x3c2c);
typedef struct {
    uvria_CGameFeats conquistas;
    int32_t teclas[11];                                         /* 0x3c24 */
    bool viu_tutorial, viu_botoes, viu_toque, fez_treino;       /* 0x3c50 */
} uvria_CProfileInput;
UVRIA_TAMANHO32(uvria_CProfileInput, 0x3c54);

typedef struct { int32_t ano, mes, dia, hora, minuto, desconhecido_14; } uvria_TMatchDateTime;
UVRIA_TAMANHO_FIXO(uvria_TMatchDateTime, 0x18);
enum { UVRIA_DIFICULDADE_ADAPTA = 0 };
typedef struct {
    uint32_t modo_dificuldade;
    uint16_t dificuldade;                                       /* 4, de 0 a 400 */
    int32_t duracao;                                            /* 8, índice de MP_iHalfLengths */
    int32_t idioma;
    uint32_t replay_chutes, replay_faltas, desconhecido_18, desconhecido_1c, desconhecido_20;      /* 0x10 */
    uint32_t desconhecido_24, desconhecido_28, desconhecido_2c, desconhecido_30, desconhecido_34;
    uint32_t desconhecido_38, desconhecido_3c, desconhecido_40, desconhecido_44, desconhecido_48;
    uvria_TMatchDateTime quando;                                /* 0x4c */
    uint32_t volumes[3];                                        /* 0x64, de 0 a 10 */
    uint8_t desconhecido_70, desconhecido_71, desconhecido_72, desconhecido_73, desconhecido_74;
    uint32_t desconhecido_78;                                    /* 0x78; os 3 bytes antes são só alinhamento */
    uint32_t desconhecido_7c, google_plus, desconhecido_84, desconhecido_88;
    uint32_t entra_google_plus, facebook, desconhecido_94;      /* 0x8c, o primeiro é nome provável */
    uvria_letra nomes[3][0x100];                                /* 0x98 */
    uint32_t desconhecido_698;
} uvria_CProfileGameSettings;
UVRIA_LAYOUT_FIXO(uvria_CProfileGameSettings, desconhecido_38, 0x38);
UVRIA_LAYOUT_FIXO(uvria_CProfileGameSettings, quando, 0x4c);
UVRIA_LAYOUT_FIXO(uvria_CProfileGameSettings, desconhecido_70, 0x70);
UVRIA_LAYOUT_FIXO(uvria_CProfileGameSettings, nomes, 0x98);
UVRIA_TAMANHO_FIXO(uvria_CProfileGameSettings, 0x69c);

typedef struct {
    int32_t versao;                                             /* gravada como 2 */
    int32_t versao_jogo;                                        /* 4 */
    int16_t time_favorito;                                      /* 8, menor que zero = nenhum */
    int32_t desconhecido_c;
    int32_t tipo_usuario;                                       /* 0x10, 1 = já comprou */
    int32_t desconhecido_14;
    int32_t vitorias_antes;                                     /* 0x18, as que já havia ao trocar de versão */
    uvria_CProfileStats estatisticas;                           /* 0x1c */
    uvria_CProfileFeats conquistas;                             /* 0x11ec */
    uvria_CProfileInput teclado;                                /* 0x4e18 */
    bool treino_penalti[4];                                     /* 0x8a6c */
    int32_t creditos, desconhecido_8a74, creditos_ganhos, creditos_gastos;      /* 0x8a70 */
    uint8_t desconhecido_8a80;
    bool treino_avisado;                                        /* 0x8a81: o primeiro treino já foi para as estatísticas */
    uint8_t desconhecido_8a82;
    bool contratou, emprestou, fez_obra;                        /* 0x8a83: a primeira vez de cada um já foi para as estatísticas */
    uint8_t desconhecido_8a86;
    int32_t desconhecido_8a88;                                  /* -1 = nada */
    uint8_t desconhecido_8a8c[4];
    uint32_t ajudas_vistas;                                     /* 0x8a90 */
    int32_t xp;
    int32_t desconhecido_8a98[8][4];
    uint8_t desconhecido_8b18[0x8b9c - 0x8b18], desconhecido_8b9c, desconhecido_8b9d;
    int32_t desconhecido_8ba0, desconhecido_8ba4;
    bool desconhecido_8ba8, credito_gratis_na_tela;
    bool itens[14];                                             /* 0x8baa, EUnlockable; 0 = passe VIP */
    int32_t treinos;                                            /* 0x8bb8 */
    uint8_t desconhecido_8bbc[0x8bd8 - 0x8bbc];
    uvria_CProfileGameSettings opcoes;                          /* 0x8bd8 */
    uint8_t desconhecido_9274[0x20];
} uvria_CMyProfile;
UVRIA_LAYOUT32(uvria_CMyProfile, teclado, 0x4e18);
UVRIA_LAYOUT32(uvria_CMyProfile, ajudas_vistas, 0x8a90);
UVRIA_LAYOUT32(uvria_CMyProfile, credito_gratis_na_tela, 0x8ba9);
UVRIA_LAYOUT32(uvria_CMyProfile, itens, 0x8baa);
UVRIA_LAYOUT32(uvria_CMyProfile, opcoes, 0x8bd8);
UVRIA_TAMANHO32(uvria_CMyProfile, 0x9294);

enum { UVRIA_USUARIO_PAGO = 1 };
/* EFeat: conquistas que o perfil marca */
enum { UVRIA_FEITO_NIVEL5 = 0x11, UVRIA_FEITO_NIVEL10, UVRIA_FEITO_NIVEL15, UVRIA_FEITO_NIVEL20, UVRIA_FEITO_10_TREINOS = 0x1b, UVRIA_FEITO_VIP = 0x1d };
#endif
