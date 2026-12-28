#ifndef UVRIA_CDATABASE_16_H
#define UVRIA_CDATABASE_16_H
#include "uvria_CCustomData.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CXGSFile.h"

enum { UVRIA_SEM_CLUBE_16 = -1, UVRIA_VAGAS_16 = 32 };
/* papéis dentro do elenco: um bit para cada; só os titulares (bit 0) têm os outros */
enum { UVRIA_TITULAR_16 = 1 };

typedef struct {
    uint8_t numero;                     /* da camisa; 0xff = nenhum livre */
    int8_t posicao;
    uint16_t papeis;
} uvria_DadosNoTime_16;                 /* TTeamSpecificPlayerData */
typedef struct {
    int32_t time, total;
    uvria_DadosNoTime_16 dados[UVRIA_VAGAS_16];
    int32_t ids[UVRIA_VAGAS_16];        /* 0x88 */
} uvria_Elenco_16;                      /* TTeamPlayerLink */
UVRIA_LAYOUT_FIXO(uvria_Elenco_16, ids, 0x88);
UVRIA_TAMANHO_FIXO(uvria_Elenco_16, 0x108);
typedef struct {
    int32_t time, total;
    uvria_DadosNoTime_16 *dados;
    int32_t *ids;
} uvria_ElencoLivre_16;                 /* TDynamicTeamPlayerLink */
typedef struct { int32_t jogador, time; } uvria_LigacaoSimples_16;      /* TTeamPlayerLinkSimple */
typedef struct { int32_t ids[8]; } uvria_TimesDoJogador_16;
typedef struct { int32_t jogador, time; uint8_t saiu, desconhecido_9[3]; } uvria_Transferencia_16;  /* TPlayerTransfer */
UVRIA_TAMANHO_FIXO(uvria_Transferencia_16, 0xc);

typedef struct {
    bool vale;
    int32_t destino, origem, jogador;   /* 4: times e id */
    int32_t desconhecido_10[2];
} uvria_Contratacao_16;                 /* TTransferInfo: o histórico da carreira */
UVRIA_LAYOUT_FIXO(uvria_Contratacao_16, jogador, 0xc);
UVRIA_TAMANHO_FIXO(uvria_Contratacao_16, 0x18);

typedef struct {
    uint16_t id;
    uvria_letra nomes[2][17];           /* 2 */
    uint8_t desconhecido_46, nacionalidade, aparencia[5];               /* 0x46 */
    uint8_t idade, altura;              /* 0x4d */
    int8_t posicao;                     /* 0x4f */
    uint8_t desconhecido_50, desconhecido_51, pe;
    uint8_t aceleracao, velocidade, folego, forca;                      /* 0x53 */
    uint8_t desarme, dominio, chute, cruzamento, bola_parada, passe;    /* 0x57 */
    uint8_t cabeceio, defesa, maos, presenca;                           /* 0x5d */
    uint8_t desconhecido_61, desconhecido_62, desconhecido_63;
    uint8_t desconhecido_64[0x70 - 0x64];
} uvria_FichaGravada_16;                /* TPlayerROM */
UVRIA_LAYOUT_FIXO(uvria_FichaGravada_16, pe, 0x52);
UVRIA_LAYOUT_FIXO(uvria_FichaGravada_16, presenca, 0x60);
UVRIA_TAMANHO_FIXO(uvria_FichaGravada_16, 0x70);
typedef struct {
    int32_t versao, desconhecido_4, total;
    uvria_FichaGravada_16 jogadores[8]; /* 0xc: são `total`; aqui e nos outros arquivos, o número é só para o teste */
} uvria_ArquivoJogadores_16;            /* players.dat */

typedef struct {
    uint16_t id;
    uvria_letra nomes[2][17];           /* 2 */
    uint16_t desconhecido_46;
    uint8_t nacionalidade, aparencia[6];/* 0x48 */
    uint8_t idade, altura, desconhecido_51;                             /* 0x4f */
    int8_t setor;                       /* 0x52: 0 goleiro, 1 defesa, 2 meio, 3 ataque */
    int8_t posicao;                     /* 0x53 */
    uint8_t posicao_no_time, numero;    /* 0x54: do elenco */
    uint8_t desconhecido_56, pe;
    uint8_t aceleracao, velocidade, folego, forca;                      /* 0x58 */
    uint8_t desarme, dominio, chute, cruzamento, passe, bola_parada;    /* 0x5c */
    uint8_t cabeceio, defesa, maos, presenca;                           /* 0x62 */
    uint8_t desconhecido_66, desconhecido_67;
    int32_t condicao;                   /* 0x68 */
    uint8_t zerados[3], gancho;         /* 0x6c: jogos de suspensão no torneio da vez */
    uint8_t substituicao;               /* 0x70 */
    uint8_t desconhecido_71, desconhecido_72, desconhecido_73;
} uvria_Ficha_16;                       /* TPlayerInfo */
UVRIA_LAYOUT_FIXO(uvria_Ficha_16, setor, 0x52);
UVRIA_LAYOUT_FIXO(uvria_Ficha_16, aceleracao, 0x58);
UVRIA_LAYOUT_FIXO(uvria_Ficha_16, condicao, 0x68);
UVRIA_LAYOUT_FIXO(uvria_Ficha_16, desconhecido_71, 0x71);
UVRIA_TAMANHO_FIXO(uvria_Ficha_16, 0x74);

typedef struct {
    int32_t id;
    uvria_letra nomes[2][17];           /* 4 */
    uint8_t desconhecido_48, nacionalidade, aparencia[4], idade, altura;
    uint8_t aparencia_50, aparencia_51, desconhecido_52, desconhecido_53;
} uvria_FichaTecnico_16;                /* managers.dat */
UVRIA_TAMANHO_FIXO(uvria_FichaTecnico_16, 0x54);
typedef struct { int32_t versao, total; uvria_FichaTecnico_16 tecnicos[4]; } uvria_ArquivoTecnicos_16;

enum { UVRIA_DESENHO_16 = 0xfdc };
typedef struct {
    int32_t id, liga, rival;
    int32_t ataque, meio, defesa;       /* 0x0c */
    uvria_TKitColours uniformes[4];     /* 0x18: casa, fora e os dos goleiros */
    int32_t formacao;                   /* 0xb8 */
    int32_t modelos[4];                 /* 0xbc */
    int32_t papeis[5];                  /* 0xcc: na ordem do arquivo */
    int32_t desconhecido_e0, desconhecido_e4;
    uint8_t desconhecido_e8[0x100 - 0xe8];
    int32_t desconhecido_100[2], detalhes[4];                           /* 0x108 */
    int32_t desconhecido_118, desconhecido_11c;
    bool classico;                      /* 0x120 */
    int32_t desconhecido_124;
    uint8_t desenho[UVRIA_DESENHO_16];  /* 0x128 */
} uvria_TimeGravado_16;                 /* TTeamROM */
UVRIA_LAYOUT_FIXO(uvria_TimeGravado_16, classico, 0x120);
UVRIA_TAMANHO_FIXO(uvria_TimeGravado_16, 0x1104);
typedef struct { int32_t versao, desconhecido_4, total; uvria_TimeGravado_16 times[4]; } uvria_ArquivoTimes_16;     /* teams.dat */

typedef struct {
    int32_t id;
    uint8_t pais;
    int8_t liga;                        /* ECustomLeague */
    int16_t rival;
    int32_t nota, ataque, meio, defesa; /* 0x08 */
    uvria_TKitColours uniformes[5];     /* 0x18: casa, fora, goleiro casa, goleiro fora, terceiro goleiro */
    int32_t desconhecido_e0;
    uint8_t modelos[5], detalhes[5];    /* 0xe4, na mesma ordem */
    uint8_t desconhecido_ee[2], desconhecido_f0;
    uint8_t formacao, estilo, desconhecido_f3;                          /* 0xf1 */
    int32_t papeis[5];                  /* 0xf4 */
    uint8_t total_jogadores, desconhecido_109;                          /* 0x108 */
    int16_t copas;                      /* 0x10a: 1 = joga a copa 2, 2 = joga a copa 6 */
    bool classico;                      /* 0x10c */
    uint8_t desconhecido_10d[3];
    uint8_t desenho[UVRIA_DESENHO_16];  /* 0x110 */
    uvria_Ficha_16 *jogadores;          /* 0x10ec */
    uvria_Ficha_16 *tecnico;            /* a ficha dele */
    uvria_CTeamManagement *gestao;
} uvria_Time_16;                        /* CTeam */
UVRIA_LAYOUT_FIXO(uvria_Time_16, desconhecido_e0, 0xe0);
UVRIA_LAYOUT_FIXO(uvria_Time_16, formacao, 0xf1);
UVRIA_LAYOUT32(uvria_Time_16, jogadores, 0x10ec);
UVRIA_TAMANHO32(uvria_Time_16, 0x10f8);
typedef struct { uint32_t tamanho_do_time, quantos; uvria_Time_16 times[]; } uvria_VetorDeTimes_16;     /* new CTeam[n] */
typedef struct { uint32_t tamanho_do_time, quantos; uvria_Time_16 times[4]; } uvria_QuatroTimes_16;    /* o mesmo, com número certo para o teste */

typedef struct {
    int32_t versao, total_mais_1;
    int32_t time_livre, total_livres;
    int32_t resto[600];                 /* dados e ids dos livres; depois, de cada elenco: time, total e, se houver alguém, dados e ids das 32 vagas */
} uvria_ArquivoElencos_16;              /* teamplayerlinks_N.dat */

typedef struct { int32_t minimo, maximo, media; } uvria_FaixaAtributo_16;
enum { UVRIA_ATRIBUTOS_16 = 14 };
typedef struct {
    bool iniciado;
    int32_t versoes[5];                 /* 0x04, por EDataFile: times, técnicos, elencos, jogadores */
    int32_t vaga;                       /* 0x18: ESaveSlot */
    uvria_Time_16 *times;               /* 0x1c, em ordem de id */
    uvria_Elenco_16 *elencos;           /* 0x20, em ordem de time */
    uvria_ElencoLivre_16 sem_clube;     /* 0x24 */
    uvria_CCustomData *personalizados;  /* 0x34 */
    uvria_ArquivoJogadores_16 *jogadores;       /* 0x38, em ordem de id */
    int32_t total_elencos, total_times, total_jogadores;    /* 0x3c */
    uint8_t desconhecido_48[4];
    uvria_letra nome_abreviado[32];     /* 0x4c */
    int32_t times_na_liga[28];          /* 0x8c, por liga + 1 */
    int32_t ids_da_liga[28][128];       /* 0xfc, por liga + 1 */
    uvria_FaixaAtributo_16 atributos[UVRIA_ATRIBUTOS_16];   /* 0x38fc */
    int32_t maior_id_time, maior_id;    /* 0x39a4 */
    int32_t menor_nota_time, maior_nota_time;
    int32_t menor_nota_geral[4], maior_nota_geral[4];       /* 0x39b4, por setor */
    int32_t menor_nota[4], maior_nota[4];
    bool elencos_novos, tem_atualizacao;/* 0x39f4 */
} uvria_Banco_16;                       /* CDataBase */
UVRIA_LAYOUT32(uvria_Banco_16, personalizados, 0x34);
UVRIA_LAYOUT32(uvria_Banco_16, atributos, 0x38fc);
UVRIA_LAYOUT32(uvria_Banco_16, elencos_novos, 0x39f4);
UVRIA_TAMANHO32(uvria_Banco_16, 0x39f8);

typedef struct {
    int32_t desconhecido_0;
    int8_t forca, folego, velocidade, aceleracao, dominio, passe, cruzamento, chute, cabeceio, desarme, bola_parada, defesa, maos, presenca;
    uint8_t desconhecido_12[2];
} uvria_Evolucao_16;                    /* TPlayerDeltas */
UVRIA_TAMANHO_FIXO(uvria_Evolucao_16, 0x14);
typedef struct { int32_t id; uvria_letra nomes[2][17]; } uvria_JogadorEmRede_16;
typedef struct {
    uint8_t desconhecido_0[8];
    int32_t time, total;                /* 8 */
    uvria_DadosNoTime_16 dados[UVRIA_VAGAS_16];
    int32_t nota;                       /* 0x90 */
    uvria_JogadorEmRede_16 jogadores[UVRIA_VAGAS_16];       /* 0x94 */
    uvria_Evolucao_16 evolucao[UVRIA_VAGAS_16];             /* 0x994 */
    uvria_CTeamManagement gestao;       /* 0xc14 */
} uvria_TimeEmRede_16;                  /* TXNetTeam */
UVRIA_LAYOUT_FIXO(uvria_TimeEmRede_16, evolucao, 0x994);
UVRIA_LAYOUT32(uvria_TimeEmRede_16, gestao, 0xc14);
UVRIA_TAMANHO32(uvria_TimeEmRede_16, 0x1480);

typedef struct { uint8_t quantas; int32_t *ligas; } uvria_Arvore_banco_16;
typedef struct { int32_t desconhecido_0, total; uint8_t desconhecido_8[8]; uint16_t times[144]; } uvria_Torneio_banco_16;
UVRIA_TAMANHO_FIXO(uvria_Torneio_banco_16, 0x130);
#endif
