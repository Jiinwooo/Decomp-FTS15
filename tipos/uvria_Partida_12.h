#ifndef UVRIA_PARTIDA_12_H
#define UVRIA_PARTIDA_12_H
#include "uvria_pontos.h"

typedef struct { int32_t minuto, tipo; } uvria_Gol_12;
typedef void (*uvria_AvisoFalta_12)(int time, int infrator, int vitima);

typedef struct {                    /* Um botão do controle. */
    uint8_t valor;                          /* 0x0 */
    uint8_t tipo;                           /* 0x1 */
    uint8_t apertou;                        /* 0x2 */
    uint8_t ativo;                          /* 0x3 */
    int16_t angulo;                         /* 0x4 */
} uvria_BotaoControle_12;
UVRIA_TAMANHO32(uvria_BotaoControle_12, 0x6);

typedef struct {                    /* Zona da formação. */
    uvria_TPoint p;                         /* 0x0 */
    int32_t estado;                         /* 0x8 */
    int32_t ativo;                          /* 0xc */
    int32_t espera;                         /* 0x10 */
    int32_t prioridade;                     /* 0x14 */
    uint8_t dono;                           /* 0x18 */
    uint8_t desconhecido_19[0x1c - 0x19];
} uvria_Zona_12;
UVRIA_TAMANHO32(uvria_Zona_12, 0x1c);

typedef struct {                    /* A ação que o atleta está fazendo ou vai fazer. */
    int32_t tipo;                           /* 0x0 */
    uint8_t bloqueada;                      /* 0x4 */
    int8_t indice_ponto;                    /* 0x5 */
    int16_t rot;                            /* 0x6 */
    int16_t rot_controle;                   /* 0x8 */
    uint8_t receptor;                       /* 0xa */
    uint8_t desconhecido_b;
    uint16_t peso;                          /* 0xc */
    uint8_t desconhecido_e[0x10 - 0xe];
    uvria_TPoint3D alvo;                    /* 0x10 */
    uvria_TPoint origem;                    /* 0x1c */
    uvria_TPoint3D ponto_defesa;            /* 0x24 */
    uvria_TPoint3D vel;                     /* 0x30 */
    uvria_TPoint3D giro;                    /* 0x3c */
} uvria_Acao_12;
UVRIA_TAMANHO32(uvria_Acao_12, 0x48);

typedef struct {                    /* CPlayer: o atleta em campo. */
    int16_t rot_destino;                    /* 0x0 */
    uint16_t rot;                           /* 0x2 */
    uvria_TPoint3D posicao;                 /* 0x4 */
    uint32_t quadros;                       /* 0x10 */
    uvria_TPoint3D velocidade;              /* 0x14 */
    int16_t cabeca_quadros;                 /* 0x20 */
    int16_t cabeca_rot;                     /* 0x22 */
    int16_t cabeca_destino;                 /* 0x24 */
    uint8_t cabeca_vira;                    /* 0x26 */
    uint8_t desconhecido_27;
    int16_t inclinacao;                     /* 0x28 */
    uint8_t velocidade_constante;           /* 0x2a */
    uint8_t anima_parado;                   /* 0x2b */
    uint8_t time;                           /* 0x2c */
    uint8_t numero;                         /* 0x2d */
    uint8_t expulso;                        /* 0x2e */
    uint8_t desconhecido_2f;
    int32_t estado;                         /* 0x30 */
    int16_t queda;                          /* 0x34 */
    uint8_t desconhecido_36[0x38 - 0x36];
    int32_t animacao;                       /* 0x38 */
    int32_t quadro;                         /* 0x3c */
    int16_t espera;                         /* 0x40 */
    int16_t passo;                          /* 0x42 */
    int32_t mistura_animacao;               /* 0x44 */
    int32_t mistura_quadro;                 /* 0x48 */
    int16_t passo_mistura;                  /* 0x4c */
    int16_t espera_mistura;                 /* 0x4e */
    int16_t rot_mistura;                    /* 0x50 */
    int16_t mistura;                        /* 0x52 */
    uint16_t id;                            /* 0x54 */
    uint8_t desconhecido_56[0x58 - 0x56];
    uvria_TPoint destino;                   /* 0x58 */
    int16_t urgencia;                       /* 0x60 */
    int16_t urgencia_destino;               /* 0x62 */
    int32_t face;                           /* 0x64 */
    uint8_t posse;                          /* 0x68 */
    uint8_t desconhecido_69[0x6c - 0x69];
    int32_t reacao_quadros;                 /* 0x6c */
    int16_t reacao[3];                      /* 0x70 */
    uint8_t desconhecido_76[0x78 - 0x76];
    uvria_TPoint pos_futura;                /* 0x78 */
    uint8_t cansaco;                        /* 0x80 */
    uint8_t desconhecido_81[0x84 - 0x81];
    uint32_t ajuste_disputa;                /* 0x84 */
    uint32_t dist_marcador;                 /* 0x88 */
    int32_t espaco[16];                     /* 0x8c */
    int16_t angulo_queda;                   /* 0xcc */
    uint8_t desconhecido_ce[0xd0 - 0xce];
    uint32_t tempo_bola;                    /* 0xd0 */
    uint32_t dist_bola;                     /* 0xd4 */
    int32_t estado_ia;                      /* 0xd8 */
    uint8_t ativo_ia;                       /* 0xdc */
    uint8_t desconhecido_dd;
    int16_t tempo_defesa;                   /* 0xde */
    int16_t ameaca;                         /* 0xe0 */
    uint8_t desconhecido_e2[0xe4 - 0xe2];
    int32_t espera_ia;                      /* 0xe4 */
    uvria_TPoint pos_formacao;              /* 0xe8 */
    int32_t dist_formacao;                  /* 0xf0 */
    uvria_Zona_12 *situacao;                /* 0xf4 */
    int16_t reserva_sprint;                 /* 0xf8 */
    uint8_t desconhecido_fa[0xfc - 0xfa];
    int32_t energia;                        /* 0xfc */
    int16_t quadros_parado;                 /* 0x100 */
    uint16_t escala;                        /* 0x102 */
    uint8_t atributos[15];                  /* 0x104 */
    uint8_t desconhecido_113;
    uvria_TPoint ponto_tomada;              /* 0x114 */
    int32_t dist_tomada;                    /* 0x11c */
    int32_t espera_giro;                    /* 0x120 */
    int32_t proxima_acao;                   /* 0x124 */
    uint8_t muda_acao;                      /* 0x128 */
    uint8_t novo_quadro;                    /* 0x129 */
    uint8_t desconhecido_12a[0x12c - 0x12a];
    uvria_Acao_12 acao;                     /* 0x12c */
} uvria_Atleta_12;
UVRIA_TAMANHO32(uvria_Atleta_12, 0x174);

typedef struct {                    /* TController: um controle, humano ou da IA. */
    uint8_t opcoes[4];                      /* 0x0 */
    uint8_t extra;                          /* 0x4 */
    uint8_t ordem;                          /* 0x5 */
    uint8_t origem;                         /* 0x6 */
    uint8_t lado;                           /* 0x7 */
    uint8_t movimento;                      /* 0x8 */
    uint8_t desconhecido_9[0xc - 0x9];
    uvria_Atleta_12 *jogador;               /* 0xc */
    int8_t numero;                          /* 0x10 */
    uint8_t desconhecido_11;
    uint8_t fixo;                           /* 0x12 */
    int8_t anterior;                        /* 0x13 */
    uint8_t alvo;                           /* 0x14 */
    uint8_t desconhecido_15[0x18 - 0x15];
    uvria_TPoint ponto_alvo;                /* 0x18 */
    uint8_t desconhecido_20[0x24 - 0x20];
    uint8_t pedido;                         /* 0x24 */
    uint8_t desconhecido_25[0x28 - 0x25];
    uint32_t quadro_troca;                  /* 0x28 */
    uint32_t quadro_toque;                  /* 0x2c */
    uint8_t apertados;                      /* 0x30 */
    uint8_t carga;                          /* 0x31 */
    int16_t rot_alavanca;                   /* 0x32 */
    uvria_BotaoControle_12 botoes[4];       /* 0x34 */
    uint8_t contato;                        /* 0x4c */
    uint8_t bloqueio;                       /* 0x4d */
    uint8_t defesa;                         /* 0x4e */
    uint8_t confirmou;                      /* 0x4f */
    uint8_t largou;                         /* 0x50 */
    uint8_t sem_ataque;                     /* 0x51 */
    uint8_t acao;                           /* 0x52 */
    uint8_t desconhecido_53;
    int32_t tipo_drible;                    /* 0x54 */
    uint16_t direcoes[4];                   /* 0x58 */
    uint16_t rot_controle_anterior;         /* 0x60 */
    uint8_t acao_anterior;                  /* 0x62 */
    uint8_t ultimo_numero;                  /* 0x63 */
    uint16_t rot_firme;                     /* 0x64 */
    uint16_t quadros_firme;                 /* 0x66 */
    uint8_t mascara;                        /* 0x68 */
    uint8_t desconhecido_69[0x70 - 0x69];
    int32_t salvo;                          /* 0x70 */
    int32_t eixo;                           /* 0x74 */
    int32_t forca;                          /* 0x78 */
    int16_t rot_na_tela;                    /* 0x7c */
    uint8_t desconhecido_7e[0x80 - 0x7e];
    int32_t forca_na_tela;                  /* 0x80 */
    int32_t espera_troca;                   /* 0x84 */
    uvria_TPoint toque;                     /* 0x88 */
    uint8_t pausa;                          /* 0x90 */
    uint8_t avanca;                         /* 0x91 */
    uint8_t pode_pular;                     /* 0x92 */
    uint8_t desconhecido_93[0x94 - 0x93];
} uvria_Controle_12;
UVRIA_TAMANHO32(uvria_Controle_12, 0x94);

typedef struct {                    /* Os controles de um time. */
    uint8_t manual;                         /* 0x0 */
    uint8_t total;                          /* 0x1 */
    uint8_t sem_ataque;                     /* 0x2 */
    uint8_t desconhecido_3;                 /* 0x3 */
    uvria_Controle_12 *lista[5];            /* 0x4 */
    uvria_Controle_12 *cpu;                 /* 0x18 */
    int32_t individual;                     /* 0x1c */
} uvria_Grupo_12;
UVRIA_TAMANHO32(uvria_Grupo_12, 0x20);

typedef struct {                    /* TPlayerInfo: a ficha do atleta. */
    uint16_t id;                            /* 0x0 */
    uvria_letra nome[17];                   /* 0x2 */
    uvria_letra nome_curto[17];             /* 0x24 */
    uint8_t desconhecido_46[0x52 - 0x46];
    int8_t setor;                           /* 0x52 */
    int8_t posicao;                         /* 0x53 */
    uint8_t posicao_natural;                /* 0x54 */
    uint8_t desconhecido_55[0x57 - 0x55];
    uint8_t pe;                             /* 0x57 */
    uint8_t aceleracao;                     /* 0x58 */
    uint8_t velocidade;                     /* 0x59 */
    uint8_t folego;                         /* 0x5a */
    uint8_t forca;                          /* 0x5b */
    uint8_t desarme;                        /* 0x5c */
    uint8_t dominio;                        /* 0x5d */
    uint8_t chute;                          /* 0x5e */
    uint8_t cruzamento;                     /* 0x5f */
    uint8_t passe;                          /* 0x60 */
    uint8_t bola_parada;                    /* 0x61 */
    uint8_t cabeceio;                       /* 0x62 */
    uint8_t defesa;                         /* 0x63 */
    uint8_t maos;                           /* 0x64 */
    uint8_t presenca;                       /* 0x65 */
    uint8_t desconhecido_66[0x68 - 0x66];
    int32_t condicao;                       /* 0x68 */
    uint8_t gols;                           /* 0x6c */
    uint8_t assistencias;                   /* 0x6d */
    uint8_t cartao;                         /* 0x6e */
    uint8_t desconhecido_6f;
    uint8_t substituicao;                   /* 0x70 */
    uint8_t desconhecido_71[0x74 - 0x71];
} uvria_Ficha_12;
UVRIA_TAMANHO32(uvria_Ficha_12, 0x74);

typedef struct {                    /* CTeam: o time da partida. */
    int32_t id;                             /* 0x0 */
    uint8_t desconhecido_4[0xf1 - 0x4];
    uint8_t formacao;                       /* 0xf1 */
    uint8_t estilo;                         /* 0xf2 */
    uint8_t desconhecido_f3;
    int32_t papeis[5];                      /* 0xf4 */
    uint8_t total_jogadores;                /* 0x108 */
    uint8_t desconhecido_109[0x10ec - 0x109];
    uvria_Ficha_12 *elenco;                 /* 0x10ec */
    void *ponteiro_10f0;                    /* 0x10f0 */
    void *tecnico;                          /* 0x10f4 */
} uvria_Time_12;
UVRIA_TAMANHO32(uvria_Time_12, 0x10f8);

typedef struct {                    /* Espaço livre em volta de um atleta. */
    int32_t livre;                          /* 0x0 */
    int32_t rot;                            /* 0x4 */
    uvria_TPoint alvo;                      /* 0x8 */
    int32_t perto;                          /* 0x10 */
    uvria_TPoint previsao;                  /* 0x14 */
    int32_t apoio;                          /* 0x1c */
    int32_t peso;                           /* 0x20 */
} uvria_Espaco_12;
UVRIA_TAMANHO32(uvria_Espaco_12, 0x24);

typedef struct {                    /* Área que a formação evita. */
    uvria_TPoint p;                         /* 0x0 */
    int32_t raio;                           /* 0x8 */
    int32_t quadrado;                       /* 0xc */
} uvria_Obstaculo_12;
UVRIA_TAMANHO32(uvria_Obstaculo_12, 0x10);

typedef struct {                    /* Quem marca quem. */
    int16_t alvo;                           /* 0x0 */
    int16_t jogador;                        /* 0x2 */
    int16_t tempo;                          /* 0x4 */
    int16_t peso;                           /* 0x6 */
} uvria_Marcacao_12;
UVRIA_TAMANHO32(uvria_Marcacao_12, 0x8);

typedef struct {                    /* Corrida pedida a um atleta. */
    uvria_TPoint p;                         /* 0x0 */
    int16_t tempo;                          /* 0x8 */
    int8_t tipo;                            /* 0xa */
    int8_t numero;                          /* 0xb */
} uvria_Corrida_12;
UVRIA_TAMANHO32(uvria_Corrida_12, 0xc);

typedef struct {                    /* O plano da IA de um time. */
    uint8_t habilita;                       /* 0x0 */
    uint8_t desconhecido_1[0x4 - 0x1];
    uvria_TPoint pos[11];                   /* 0x4 */
    uint8_t desconhecido_5c[0x64 - 0x5c];
    int32_t aval_chute;                     /* 0x64 */
    int32_t abertura_chute;                 /* 0x68 */
    uint8_t desconhecido_6c[0x74 - 0x6c];
    int32_t aval_drible;                    /* 0x74 */
    int32_t nota_a_frente;                  /* 0x78 */
    uint8_t numero_a_frente;                /* 0x7c */
    uint8_t desconhecido_7d[0x80 - 0x7d];
    uvria_TPoint ponto_a_frente;            /* 0x80 */
    int32_t nota_segura;                    /* 0x88 */
    uint8_t numero_seguro;                  /* 0x8c */
    uint8_t desconhecido_8d[0x90 - 0x8d];
    uvria_TPoint ponto_seguro;              /* 0x90 */
    int32_t nota_alta;                      /* 0x98 */
    int32_t numero_alto;                    /* 0x9c */
    int32_t alto_no_espaco;                 /* 0xa0 */
    uvria_TPoint ponto_alto;                /* 0xa4 */
    uint8_t desconhecido_ac[0xec - 0xac];
    int32_t acoes[17];                      /* 0xec */
    uvria_Espaco_12 espaco[11];             /* 0x130 */
    uvria_TPoint foco;                      /* 0x2bc */
    int32_t linha_atras;                    /* 0x2c4 */
    int32_t linha_frente;                   /* 0x2c8 */
    int32_t linha_meio;                     /* 0x2cc */
    uvria_TPoint largura[3];                /* 0x2d0 */
    uvria_Zona_12 zonas[11];                /* 0x2e8 */
    int8_t defesas;                         /* 0x41c */
    int8_t meias;                           /* 0x41d */
    int8_t atacantes;                       /* 0x41e */
    int8_t inicio_defesa;                   /* 0x41f */
    int8_t inicio_meio;                     /* 0x420 */
    int8_t inicio_ataque;                   /* 0x421 */
    int8_t zona_de_jogador[11];             /* 0x422 */
    int8_t jogador_de_zona[11];             /* 0x42d */
    int32_t total_zonas;                    /* 0x438 */
    uint8_t ativos[11];                     /* 0x43c */
    uint8_t desconhecido_447;
    uvria_Obstaculo_12 evitar[10];          /* 0x448 */
    int32_t total_evitar;                   /* 0x4e8 */
    uint8_t desconhecido_4ec[0x51c - 0x4ec];
    uvria_Corrida_12 corridas[4];           /* 0x51c */
    uvria_Marcacao_12 marcacoes[10];        /* 0x54c */
    uint16_t estrategia;                    /* 0x59c */
    uint8_t desconhecido_59e[0x5a4 - 0x59e];
    int32_t precisao_falta;                 /* 0x5a4 */
    uint8_t desconhecido_5a8[4];
    int32_t desconhecido_5ac;               /* 0x5ac: o placar de teste mostra */
    int32_t nota_minima;                    /* 0x5b0 */
    int32_t dist_marcacao;                  /* 0x5b4 */
    int32_t antecipacao;                    /* 0x5b8 */
    int32_t tempo_foco;                     /* 0x5bc */
    uint8_t desconhecido_5c0[0x5d4 - 0x5c0];
    int32_t recuo_pressao;                  /* 0x5d4 */
    uint8_t desconhecido_5d8[0x5e0 - 0x5d8];
    int32_t peso_pressao;                   /* 0x5e0 */
    uint8_t desconhecido_5e4[0x5e8 - 0x5e4];
    int32_t nivel_goleiro;                  /* 0x5e8 */
    uint8_t desconhecido_5ec[0x608 - 0x5ec];
} uvria_Plano_12;
UVRIA_TAMANHO32(uvria_Plano_12, 0x608);

typedef struct {                    /* Bola parada guardada de um time. */
    uint8_t ativo;                          /* 0x0 */
    uint8_t desconhecido_1[0x4 - 0x1];
    uvria_TPoint pos;                       /* 0x4 */
    int32_t rapidez;                        /* 0xc */
    int16_t numero;                         /* 0x10 */
    uint8_t desconhecido_12[0x14 - 0x12];
    int32_t tempo;                          /* 0x14 */
    uint8_t desconhecido_18[0x1c - 0x18];
    int32_t interceptacao;                  /* 0x1c */
    uint8_t desconhecido_20[0x26 - 0x20 + UVRIA_PONTEIROS(1)];
    uint8_t toques_seguidos;                /* 0x26 */
    uint8_t desconhecido_27[0x28 - 0x27];
} uvria_Reinicio_12;
UVRIA_TAMANHO32(uvria_Reinicio_12, 0x28);

typedef struct {                    /* TGame: o estado da partida. */
    int32_t quadro;                         /* 0x0 */
    int32_t total;                          /* 0x4 */
    uvria_Atleta_12 *arbitro;               /* 0x8 */
    uvria_Atleta_12 *oficiais[2];           /* 0xc */
    uvria_Atleta_12 *jogadores[2][11];      /* 0x14 */
    uvria_Atleta_12 *goleiros[2];           /* 0x6c */
    uvria_Atleta_12 *extras[2][4];          /* 0x74 */
    uint8_t desconhecido_94[0x2840 - 0x94];
    uvria_Time_12 times[2];                 /* 0x2840 */
    uvria_Atleta_12 atletas[33];            /* 0x4a30 */
    uint8_t desconhecido_7a24[0x7a28 - 0x7a24];
    uint8_t mudou;                          /* 0x7a28 */
    uint8_t desconhecido_7a29[0x7a2c - 0x7a29];
    uvria_Plano_12 ia[2];                   /* 0x7a2c */
    uint8_t lado_local;                     /* 0x863c */
    uint8_t desconhecido_863d[0x8640 - 0x863d];
    uvria_Controle_12 *local;               /* 0x8640 */
    uvria_Controle_12 controles[6];         /* 0x8644 */
    uvria_Grupo_12 grupos[2];               /* 0x89bc */
    uint8_t bloqueio;                       /* 0x89fc */
    uint8_t desconhecido_89fd;
    uint8_t entrou;                         /* 0x89fe */
    uint8_t desconhecido_89ff;
    int32_t modo;                           /* 0x8a00 */
    int32_t fase;                           /* 0x8a04 */
    int32_t transicao;                      /* 0x8a08 */
    uvria_TPoint bola_parada;               /* 0x8a0c */
    int32_t lado_seguinte;                  /* 0x8a14 */
    int32_t efeito;                         /* 0x8a18 */
    int32_t etapa;                          /* 0x8a1c */
    uint8_t desconhecido_8a20[0x8a28 - 0x8a20];
    uvria_TPoint vetor_falta;               /* 0x8a28 */
    uvria_TPoint ultima_pos_falta;          /* 0x8a30 */
    int32_t tempo;                          /* 0x8a38 */
    int32_t numero;                         /* 0x8a3c */
    int32_t lado;                           /* 0x8a40 */
    int32_t portador[2];                    /* 0x8a44 */
    int32_t lado_ultimo;                    /* 0x8a4c */
    int32_t tipo_toque;                     /* 0x8a50 */
    int32_t quadro_toque;                   /* 0x8a54 */
    int8_t numero_ultimo;                   /* 0x8a58 */
    int8_t lado_penultimo;                  /* 0x8a59 */
    int8_t numero_penultimo;                /* 0x8a5a */
    uint8_t desconhecido_8a5b;
    int32_t toque_anterior;                 /* 0x8a5c */
    uint8_t desconhecido_8a60[0x8a64 - 0x8a60];
    int32_t ultima_jogada;                  /* 0x8a64 */
    int32_t lado_toque;                     /* 0x8a68 */
    uvria_TPoint pos_toque;                 /* 0x8a6c */
    int32_t quadro_toque_pos;               /* 0x8a74 */
    int8_t numero_toque;                    /* 0x8a78 */
    uint8_t desconhecido_8a79[0x8a7c - 0x8a79];
    int32_t lado_posse;                     /* 0x8a7c */
    uint8_t desconhecido_8a80;
    uint8_t ultimo_adversario;              /* 0x8a81 */
    int8_t parceiro;                        /* 0x8a82 */
    uint8_t desconhecido_8a83[0x8a88 - 0x8a83];
    uint8_t lado_no_ataque;                 /* 0x8a88 */
    uint8_t manual;                         /* 0x8a89 */
    uint8_t comando_a;                      /* 0x8a8a */
    uint8_t comando_b;                      /* 0x8a8b */
    uint8_t desconhecido_8a8c;
    uint8_t gol_lado;                       /* 0x8a8d */
    uint16_t gol_numero;                    /* 0x8a8e */
    uint8_t gol_contra;                     /* 0x8a90 */
    uint8_t encerrar;                       /* 0x8a91 */
    uint8_t direto;                         /* 0x8a92 */
    uint8_t cobra_ja;                       /* 0x8a93 */
    uint8_t direto_anterior;                /* 0x8a94 */
    uint8_t barreira;                       /* 0x8a95 */
    uint8_t desconhecido_8a96[0x8a98 - 0x8a96];
    int32_t plano_falta;                    /* 0x8a98 */
    uint8_t passo_barreira;                 /* 0x8a9c */
    uint8_t fora_barreira;                  /* 0x8a9d */
    uint8_t comentario;                     /* 0x8a9e */
    uint8_t fala_reinicio;                  /* 0x8a9f */
    uint8_t gol_de_fora;                    /* 0x8aa0 */
    int8_t cartao;                          /* 0x8aa1 */
    uint8_t cartao_direto;                  /* 0x8aa2 */
    uint8_t replay_falta;                   /* 0x8aa3 */
    uint8_t forcar_falta;                   /* 0x8aa4 */
    uint8_t adiantando;                     /* 0x8aa5 */
    uint8_t falta_indireta;                 /* 0x8aa6 */
    uint8_t replay_infrator;                /* 0x8aa7 */
    uint8_t replay_vitima;                  /* 0x8aa8 */
    int8_t caido_lado;                      /* 0x8aa9 */
    int8_t caido_numero;                    /* 0x8aaa */
    uint8_t vez;                            /* 0x8aab */
    uint8_t disputa;                        /* 0x8aac */
    uint8_t desconhecido_8aad[0x8ab0 - 0x8aad];
    int32_t fim_de_jogo;                    /* 0x8ab0 */
    uint8_t placar[2];                      /* 0x8ab4 */
    uint8_t placar_extra[3][2];             /* 0x8ab6 */
    uint8_t pontape;                        /* 0x8abc */
    uint8_t desconhecido_8abd;
    uint8_t inverte_uniforme;               /* 0x8abe */
    uint8_t desconhecido_8abf[0x8ac4 - 0x8abf];
    uvria_TPoint pos_camera;                /* 0x8ac4 */
    uint8_t desconhecido_8acc[0x8ad0 - 0x8acc];
    uint16_t vantagem;                      /* 0x8ad0 */
    uint8_t falta_lado;                     /* 0x8ad2 */
    uint8_t falta_jogador;                  /* 0x8ad3 */
    uint8_t falta_adversario;               /* 0x8ad4 */
    uint8_t desconhecido_8ad5[0x8ad8 - 0x8ad5];
    uvria_TPoint falta_pos;                 /* 0x8ad8 */
    uvria_Atleta_12 *infrator;              /* 0x8ae0 */
    uvria_Atleta_12 *vitima;                /* 0x8ae4 */
    uint8_t marcou;                         /* 0x8ae8 */
    uint8_t desconhecido_8ae9[0x8aec - 0x8ae9];
    int16_t drible_rot;                     /* 0x8aec */
    int8_t drible_time;                     /* 0x8aee */
    int8_t drible_numero;                   /* 0x8aef */
    uvria_TPoint drible_inicio;             /* 0x8af0 */
    uint8_t lado_saida;                     /* 0x8af8 */
    uint8_t desconhecido_8af9[0x8afc - 0x8af9];
    uint8_t marcador_visivel;               /* 0x8afc */
    uint8_t excluido;                       /* 0x8afd */
    uint8_t excluido_numero;                /* 0x8afe */
    uint8_t excluido_lado;                  /* 0x8aff */
    int32_t angulo_chute;                   /* 0x8b00 */
    uvria_TPoint toque;                     /* 0x8b04 */
    int32_t espera_reinicio;                /* 0x8b0c */
    int32_t rot_ajustada;                   /* 0x8b10 */
    uint8_t companheiro;                    /* 0x8b14 */
    uint8_t desconhecido_8b15[0x8b18 - 0x8b15];
    uint8_t atacante[2];                    /* 0x8b18 */
    uint8_t desconhecido_8b1a[0x8b1c - 0x8b1a];
    int32_t bola_atual[2][11];              /* 0x8b1c */
    int32_t gol_proprio[2][11];             /* 0x8b74 */
    int32_t gol_adversario[2][11];          /* 0x8bcc */
    int32_t melhor_defesa[2];               /* 0x8c24 */
    int32_t melhor_ataque[2];               /* 0x8c2c */
    int32_t menor_atual[2];                 /* 0x8c34 */
    uvria_Atleta_12 *pressao[2];            /* 0x8c3c */
    uvria_Atleta_12 *futuro[2];             /* 0x8c44 */
    uvria_Atleta_12 *marcador[2];           /* 0x8c4c */
    int32_t menor_linha[2];                 /* 0x8c54 */
    uint8_t lado_bola;                      /* 0x8c5c */
    uint8_t defensor[2];                    /* 0x8c5d */
    uint8_t desconhecido_8c5f;
    int32_t quadrado_trave[2];              /* 0x8c60 */
    int32_t distancia_gol[2];               /* 0x8c68 */
    int32_t ritmo[2];                       /* 0x8c70 */
    int32_t bola_prevista[2][11];           /* 0x8c78 */
    int32_t marcado[2];                     /* 0x8cd0 */
    int32_t mais_perto_linha[2];            /* 0x8cd8 */
    int32_t candidato[2];                   /* 0x8ce0 */
    int32_t segundo[2];                     /* 0x8ce8 */
    int32_t tempo_bola_equipe[2];           /* 0x8cf0 */
    int32_t tempo_segundo[2];               /* 0x8cf8 */
    int32_t lado_mais_perto;                /* 0x8d00 */
    int32_t menor_prevista[2];              /* 0x8d04 */
    int32_t indice_previsto[2];             /* 0x8d0c */
    uvria_TPoint intersecao[2][11];         /* 0x8d14 */
    int32_t alcance[2][11];                 /* 0x8dc4 */
    uint8_t cobertura[2][11];               /* 0x8e1c */
    uint8_t desconhecido_8e32[0x8e34 - 0x8e32];
    int32_t indice[2];                      /* 0x8e34 */
    int32_t pressao_final[2];               /* 0x8e3c */
    uvria_TPoint bola_livre;                /* 0x8e44 */
    int32_t linha_corrida[2];               /* 0x8e4c */
    uint8_t ultimo_defensor[2];             /* 0x8e54 */
    uint8_t aproxima[2];                    /* 0x8e56 */
    uint8_t desconhecido_8e58[0x8e84 - 0x8e58];
    int32_t distancia_arbitro;              /* 0x8e84 */
    uvria_TPoint3D ponto_anterior;          /* 0x8e88 */
    uvria_TPoint3D ponto_atual;             /* 0x8e94 */
    uint8_t desconhecido_8ea0[0x8ea8 - 0x8ea0];
    uvria_Atleta_12 *ultimo_contato;        /* 0x8ea8 */
    uint8_t desconhecido_8eac[0x8ecc - 0x8eac];
    int16_t indice_reinicio;                /* 0x8ecc */
    int16_t modo_reinicio;                  /* 0x8ece */
    int16_t quadros_reinicio;               /* 0x8ed0 */
    uint8_t desconhecido_8ed2[0x8ed4 - 0x8ed2];
    uvria_Reinicio_12 reinicio[2];          /* 0x8ed4 */
    int32_t camera;                         /* 0x8f24, o primeiro campo de uma estrutura */
    uint8_t desconhecido_8f28[0x9158 - 0x8f28];
    uvria_Atleta_12 *dono_bola;             /* 0x9158 */
    int32_t tempo_previo;                   /* 0x915c */
    int32_t tempo_a;                        /* 0x9160 */
    int32_t espera_penalti;                 /* 0x9164 */
    int32_t tempo_b;                        /* 0x9168 */
    int32_t tempo_c;                        /* 0x916c */
    int32_t tempo_d;                        /* 0x9170 */
    int32_t posse;                          /* 0x9174 */
    int32_t idade;                          /* 0x9178 */
    uint8_t desconhecido_917c[0x9180 - 0x917c];
    int32_t tempo_equipe[2];                /* 0x9180 */
    int32_t tempo_sem_bola[2];              /* 0x9188 */
    int32_t transicao_equipe;               /* 0x9190 */
    int32_t tempo_drible;                   /* 0x9194 */
    int32_t intervalo_drible;               /* 0x9198 */
    uint8_t desconhecido_919c[0x91a0 - 0x919c];
    int32_t posse_equipe[2];                /* 0x91a0 */
    int32_t trocas;                         /* 0x91a8 */
    int32_t tempo_toque;                    /* 0x91ac */
    uint8_t desconhecido_91b0[0x91c0 - 0x91b0];
    int32_t tempo_perigo;                   /* 0x91c0 */
    uint8_t desconhecido_91c4[0x91c8 - 0x91c4];
    int32_t tempo_escanteio;                /* 0x91c8 */
    int32_t minuto_troca;                   /* 0x91cc */
    int32_t cena_pendente;                  /* 0x91d0 */
    uint8_t desconhecido_91d4[0x91d8 - 0x91d4];
    int32_t evento;                         /* 0x91d8 */
    int32_t tempo_extra;                    /* 0x91dc */
    int32_t minuto;                         /* 0x91e0 */
    uint8_t desconhecido_91e4[0x91f0 - 0x91e4];
    int32_t minutos_extra;                  /* 0x91f0 */
    uint8_t desconhecido_91f4[0x91f6 - 0x91f4];
    uint8_t segundos;                       /* 0x91f6 */
    uint8_t desconhecido_91f7[0x9204 - 0x91f7];
    uint8_t periodo;                        /* 0x9204 */
    uint8_t desconhecido_9205[0x920b - 0x9205];
    uint8_t prorrogacao;                    /* 0x920b */
    uint8_t aviso_tempo;                    /* 0x920c */
    uint8_t desconhecido_920d[0x9210 - 0x920d];
    uint8_t registro_lado;                  /* 0x9210 */
    uint8_t registro_numero;                /* 0x9211 */
    int16_t contador;                       /* 0x9212 */
    int32_t linha[2];                       /* 0x9214 */
    int32_t linha_registrada[2];            /* 0x921c */
    int32_t dist_linha[2][11];              /* 0x9224 */
    uvria_TPoint historico_pos[2][11];      /* 0x927c */
    int32_t quadro_impedimento[2];          /* 0x932c */
    uvria_TPoint ponto_impedimento;         /* 0x9334 */
    int32_t distancia_impedimento;          /* 0x933c */
    uvria_TPoint bola_no_impedimento[2];    /* 0x9340 */
    uint8_t gols_disputa[2];                /* 0x9350 */
    uint8_t resultado_disputa[2][8];        /* 0x9352 */
    uint8_t rotacoes;                       /* 0x9362 */
    uint8_t rodada;                         /* 0x9363 */
    uint8_t ordem_penaltis[2];              /* 0x9364 */
    uint8_t desconhecido_9366[0x9430 - 0x9366];
    uint8_t selecao;                        /* 0x9430 */
    uint8_t desconhecido_9431[0x9434 - 0x9431];
    int32_t cobrador_lado;                  /* 0x9434 */
    int32_t goleiro_lado;                   /* 0x9438 */
    int32_t cobrador_numero;                /* 0x943c */
    int8_t cursores[2];                     /* 0x9440 */
    int8_t fila_cobradores[2][11];          /* 0x9442 */
    uint8_t conta_disputa;                  /* 0x9458 */
    uint8_t acabou_disputa;                 /* 0x9459 */
    uint8_t chutou;                         /* 0x945a */
    uint8_t desconhecido_945b;
    uvria_TPoint centro_controle;           /* 0x945c */
    uint8_t desconhecido_9464[0x946c - 0x9464];
    uvria_TPoint mira_penalti;              /* 0x946c */
    uvria_TPoint escala_penalti;            /* 0x9474 */
    uvria_TPoint origem_penalti;            /* 0x947c */
    uvria_TPoint3D alvo_penalti;            /* 0x9484 */
    int32_t penalti_anterior;               /* 0x9490 */
    int32_t forca_penalti;                  /* 0x9494 */
    int32_t reacao;                         /* 0x9498 */
    int32_t aleatorio;                      /* 0x949c */
    uint8_t desconhecido_94a0[0x94b0 - 0x94a0 + UVRIA_PONTEIROS(1)];
    uvria_AvisoFalta_12 avisa_falta;        /* 0x94b0 */
    uint8_t desconhecido_94b4[0x952c - 0x94b4 + UVRIA_PONTEIROS(1)];
} uvria_Partida_12;
UVRIA_TAMANHO32(uvria_Partida_12, 0x952c);

typedef struct {                    /* Um quadro da trajetória prevista da bola. */
    uvria_TPoint3D posicao;                 /* 0x0 */
    uvria_TPoint3D velocidade;              /* 0xc */
    int32_t restante[4];                    /* 0x18 */
} uvria_Amostra_12;
UVRIA_TAMANHO32(uvria_Amostra_12, 0x28);

typedef struct {                    /* CBall: a bola em jogo. */
    uvria_TPoint3D posicao;                 /* 0x0 */
    uvria_TPoint3D velocidade;              /* 0xc */
    uvria_TPoint3D giro;                    /* 0x18 */
    int32_t rapidez_plana;                  /* 0x24 */
    int32_t rapidez;                        /* 0x28 */
    uvria_TPoint3D velocidade_anterior;     /* 0x2c */
    uvria_TPoint3D aceleracao;              /* 0x38 */
    uvria_TPoint ponto_atual;               /* 0x44 */
    uvria_TPoint ponto_anterior;            /* 0x4c */
    uint8_t desconhecido_54[0x74 - 0x54];
    uvria_TPoint3D futura;                  /* 0x74 */
    uint8_t desconhecido_80[0x9c - 0x80];
    uvria_TPoint parada;                    /* 0x9c */
    int32_t tempo_quique;                   /* 0xa4 */
    int32_t tempo_previsao;                 /* 0xa8 */
    uvria_TPoint3D ponto_saida;             /* 0xac */
    int32_t tempo_chute;                    /* 0xb8 */
    uvria_TPoint3D ponto_chute;             /* 0xbc */
    int32_t espera_som_rede;                /* 0xc8 */
    uvria_TPoint chegada;                   /* 0xcc */
    int32_t tempo_chegada;                  /* 0xd4 */
    uint8_t desconhecido_d8[0xe4 - 0xd8];
} uvria_Bola_12;
UVRIA_TAMANHO32(uvria_Bola_12, 0xe4);

typedef struct {                    /* CBallProj: a trajetória prevista, em anel. */
    uvria_Bola_12 bola;                     /* 0x0 */
    int32_t total;                          /* 0xe4 */
    uint8_t desconhecido_e8[0xec - 0xe8];
    int32_t primeiro;                       /* 0xec */
    uvria_Amostra_12 amostras[320];         /* 0xf0 */
} uvria_Trajetoria_12;
UVRIA_TAMANHO32(uvria_Trajetoria_12, 0x32f0);

typedef struct {                    /* TPStats: os números de um atleta na partida. */
    uint32_t id;                            /* 0x0 */
    int32_t numeros[43];                    /* 0x4 */
    int32_t total_gols;                     /* 0xb0 */
    uvria_Gol_12 gols[64];                  /* 0xb4 */
} uvria_EstatAtleta_12;
UVRIA_TAMANHO32(uvria_EstatAtleta_12, 0x2b4);

typedef struct {                    /* Os números de um time na partida. */
    int32_t numeros[25];                    /* 0x0 */
} uvria_EstatTime_12;
UVRIA_TAMANHO32(uvria_EstatTime_12, 0x64);

typedef struct {                    /* TTournamentRoundInfo: os jogos de uma rodada. */
    uint8_t desconhecido_0[0x2 - 0x0];
    uint8_t total;                          /* 0x2 */
    uint8_t desconhecido_3;
    uint16_t *times;                        /* 0x4 */
    uint8_t *gols;                          /* 0x8 */
} uvria_Rodada_12;
UVRIA_TAMANHO32(uvria_Rodada_12, 0xc);

typedef struct {                    /* CLeagueTable: a classificação de um grupo. */
    uint8_t total_linhas;                   /* 0x0 */
    uint8_t total_ordem;                    /* 0x1 */
    uint8_t desconhecido_2[0x4 - 0x2];
    uvria_TLeagueTableEntry *linhas;        /* 0x4 */
    uint8_t *ordem;                         /* 0x8 */
    uint8_t desconhecido_c;                 /* 0xc */
    uint8_t desconhecido_d[0x10 - 0xd];
} uvria_Tabela_12;
UVRIA_TAMANHO32(uvria_Tabela_12, 0x10);

typedef struct {                    /* STAT_tScores: a rodada da carreira que esta partida decide. */
    uvria_Rodada_12 *rodada;                /* 0x0 */
    uvria_Tabela_12 *tabela;                /* 0x4 */
    uint8_t ativo;                          /* 0x8 */
    uint8_t desconhecido_9[0xc - 0x9];
    int32_t jogos;                          /* 0xc */
} uvria_Placares_12;
UVRIA_TAMANHO32(uvria_Placares_12, 0x10);

typedef struct {                    /* TAnimData: os dados fixos de uma animação. */
    uint8_t desconhecido_0[0xc - 0x0 + UVRIA_PONTEIROS(2)];
    uint16_t marcas;                        /* 0xc */
    uint8_t desconhecido_e[0x14 - 0xe];
    int32_t quadro_livre;                   /* 0x14 */
    uint8_t desconhecido_18[0x1c - 0x18];
    int16_t rot_raiz;                       /* 0x1c */
    uint8_t desconhecido_1e[0x20 - 0x1e];
    uint16_t quadro_acao;                   /* 0x20 */
    uint16_t rot_acao;                      /* 0x22 */
    uint8_t desconhecido_24[0x28 - 0x24];
    int32_t altura;                         /* 0x28 */
    uint8_t desconhecido_2c[0x54 - 0x2c];
    void *raiz;                             /* 0x54 */
    void *giros;                            /* 0x58 */
    uint8_t desconhecido_5c[0x64 - 0x5c];
    int16_t rot_corrida;                    /* 0x64 */
    uint8_t desconhecido_66[0x78 - 0x66];
    int16_t giro_maximo;                    /* 0x78 */
    uint8_t desconhecido_7a[0x84 - 0x7a];
} uvria_Anim_12;
UVRIA_TAMANHO32(uvria_Anim_12, 0x84);

typedef struct {                    /* As animações de um estado e o que ele permite. */
    int16_t marcas;                         /* 0x0 */
    int16_t total;                          /* 0x2 */
    uint8_t desconhecido_4[0x8 - 0x4];
    int16_t *animacoes;                     /* 0x8 */
    int16_t quadro_acao;                    /* 0xc */
    uint8_t desconhecido_e[0x10 - 0xe];
} uvria_EstadoAnim_12;
UVRIA_TAMANHO32(uvria_EstadoAnim_12, 0x10);

typedef struct {                    /* Quem controla cada lado. */
    int32_t lado;                           /* 0x0 */
    uint8_t opcoes[4];                      /* 0x4 */
    uint8_t extra;                          /* 0x8 */
    uint8_t desconhecido_9[0xc - 0x9];
    int32_t controle;                       /* 0xc */
} uvria_Lado_12;
UVRIA_TAMANHO32(uvria_Lado_12, 0x10);

typedef struct {                    /* CMatchSetup::ms_tInfo: como a partida vai ser jogada. */
    uint8_t retomada;                       /* 0x0 */
    uint8_t desconhecido_1[0x4 - 0x1];
    int32_t hora_do_dia;                    /* 0x4 */
    uint8_t refletores;                     /* 0x8 */
    uint8_t desconhecido_9[0xc - 0x9];
    int32_t modo;                           /* 0xc */
    int32_t tipo_jogo;                      /* 0x10 */
    uint8_t desconhecido_14;                /* 0x14 */
    uint8_t desconhecido_15[0x18 - 0x15];
    int32_t gols_fora_ida;                  /* 0x18 */
    int32_t gols_fora_prorrogacao;          /* 0x1c */
    uint8_t vale_gol_fora;                  /* 0x20 */
    uint8_t desconhecido_21[0x24 - 0x21];
    int32_t tem_prorrogacao;                /* 0x24 */
    uint8_t tem_penaltis;                   /* 0x28 */
    uint8_t desconhecido_29;                /* 0x29 */
    uint8_t desconhecido_2a[0x2c - 0x2a];
    int32_t duracao_tempo;                  /* 0x2c */
    int32_t desconhecido_30;                /* 0x30 */
    uint8_t lesoes;                         /* 0x34 */
    uint8_t cartoes;                        /* 0x35 */
    uint8_t impedimentos;                   /* 0x36 */
    uint8_t desconhecido_37;
    int32_t dificuldade;                    /* 0x38 */
    uint8_t replay_chutes;                  /* 0x3c */
    uint8_t replay_faltas;                  /* 0x3d */
    uint8_t ajusta_dificuldade;             /* 0x3e */
    uint8_t desconhecido_3f;
    uvria_Lado_12 controles[5];             /* 0x40 */
    uint8_t desconhecido_90[0x1074 - 0x90];
    int32_t dia;                            /* 0x1074 */
    int32_t hora;                           /* 0x1078 */
    int32_t minuto;                         /* 0x107c */
    uint8_t desconhecido_1080[0x1084 - 0x1080];
    int32_t clima;                          /* 0x1084 */
    uint8_t desconhecido_1088[0x108c - 0x1088];
    int32_t bola;                           /* 0x108c */
    uint8_t desconhecido_1090[0x10a8 - 0x1090];
    int32_t publico;                        /* 0x10a8 */
    int32_t temperatura;                    /* 0x10ac */
    int32_t times[2];                       /* 0x10b0 */
    void *tecnicos_antes[2];                /* 0x10b8 */
    void *tecnicos_no_jogo[2];              /* 0x10c0 */
    int32_t uniformes[2];                   /* 0x10c8 */
    int32_t uniformes_goleiro[2];           /* 0x10d0 */
    int32_t uniforme_juiz;                  /* 0x10d8 */
    uint8_t desconhecido_10dc[0x10f0 - 0x10dc];
    uint8_t fim_a;                          /* 0x10f0 */
    uint8_t fim_b;                          /* 0x10f1 */
    uint8_t multijogador;                   /* 0x10f2 */
    uint8_t desconhecido_10f3;
    int32_t jogador_local;                  /* 0x10f4 */
    int32_t total_jogadores;                /* 0x10f8 */
    void *feitos;                           /* 0x10fc */
    int32_t desconhecido_1100;              /* 0x1100 */
    uint8_t mudou_dificuldade[2];           /* 0x1104 */
    uint8_t desconhecido_1106[0x1108 - 0x1106];
} uvria_Preparo_12;
UVRIA_TAMANHO32(uvria_Preparo_12, 0x1108);
#endif
