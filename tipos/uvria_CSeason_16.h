#ifndef UVRIA_CSEASON_16_H
#define UVRIA_CSEASON_16_H
#include "uvria_CSeason.h"
#include "uvria_CDataBase_16.h"
#include "uvria_CXGSFileSystem.h"
#include "uvria_CMyProfile.h"

typedef struct { uint16_t id; uint8_t setor, gols, desconhecido_4[8]; } uvria_EstatDoJogador_16;     /* TTournamentPlayerStat */
typedef struct {
    uint16_t time;
    uint8_t pontos, por_setor[4], desconhecido_7;
    uvria_EstatDoJogador_16 jogadores[32];
} uvria_EstatDoTime_16;                 /* TTournamentTeamStat */
UVRIA_TAMANHO_FIXO(uvria_EstatDoTime_16, 0x188);
typedef struct {
    uint8_t cabem_times, cabem_grupos, total, grupos;
    uint16_t *times;
    uint8_t *gols, *resultado;          /* por time; 1 passou, 2 passou nos pênaltis */
} uvria_RodadaBasica_16;                /* TTournamentRoundInfoBasic */
UVRIA_LAYOUT32(uvria_RodadaBasica_16, resultado, 0xc);
typedef struct {
    uvria_RodadaBasica_16 basica;
    void *desconhecido_10;
    int32_t **goleadores;               /* 0x14, por time */
} uvria_Rodada_16;                      /* TTournamentRoundInfo */
UVRIA_LAYOUT32(uvria_Rodada_16, goleadores, 0x14);
typedef struct {
    bool liga;
    int32_t id;                         /* ETournamentID */
    uint8_t rodadas, desconhecido_9, desconhecido_a, total;
    uint16_t *times;                    /* 0x0c */
    uint8_t grupos;
    uint8_t *times_por_grupo;
    uint8_t **jogos;                    /* 0x18: por rodada */
    void *tabela, *regras;
    uint8_t rodada;
    uvria_RodadaBasica_16 *inicio;      /* 0x28 */
    uvria_Rodada_16 *atual;
    uvria_RodadaBasica_16 *playoffs;
    bool conta_estatistica;
    uvria_EstatDoTime_16 *estatisticas; /* 0x38 */
    uint8_t desconhecido_3c[0x60 - 0x3c];
} uvria_CTournament;
UVRIA_LAYOUT32(uvria_CTournament, inicio, 0x28);
UVRIA_LAYOUT32(uvria_CTournament, estatisticas, 0x38);
UVRIA_TAMANHO32(uvria_CTournament, 0x60);

typedef struct {
    int32_t id;
    uint8_t lesao, desconhecido_5[3];   /* semanas que faltam */
    int32_t energia;
    uint8_t moral, suspenso[14], amarelos[14];          /* 0x0c */
    uint8_t desconhecido_29[0x35 - 0x29];
    bool emprestado;                    /* 0x35 */
    int32_t dono;                       /* 0x38: time que emprestou */
    int32_t desconhecido_3c;
} uvria_EstadoDoJogador_16;             /* TSeasonPlayerState */
UVRIA_LAYOUT_FIXO(uvria_EstadoDoJogador_16, emprestado, 0x35);
UVRIA_TAMANHO_FIXO(uvria_EstadoDoJogador_16, 0x40);

typedef struct {
    int32_t semana, time, temporada, liga, posicao;
    uvria_CDateInfo data;               /* 0x14 */
    uvria_letra saldo[256];             /* 0x24: já escrito */
    uvria_Ficha_16 craques[4];          /* 0x224: o melhor de cada setor */
    int32_t competicoes, divisao, ano_do_ciclo;         /* 0x3f4 */
} uvria_OfertaDeEmprego_16;             /* TJobOfferInfo */
UVRIA_TAMANHO_FIXO(uvria_OfertaDeEmprego_16, 0x400);
typedef struct { uint8_t desconhecido_0[0xfd0]; int32_t graus, desconhecido_fd4[2]; } uvria_ConfigDoEstadio_16; /* TEnvConfig */
UVRIA_TAMANHO_FIXO(uvria_ConfigDoEstadio_16, 0xfdc);
typedef struct { uvria_TObjetivoCarreira itens[3]; uint8_t quantos, desconhecido_25[3]; } uvria_QuadroDeObjetivos_16;
UVRIA_TAMANHO_FIXO(uvria_QuadroDeObjetivos_16, 0x28);
typedef struct {
    uint8_t valido, desconhecido_1;
    int16_t casa, fora;
    uint8_t gols[2], penaltis[2];       /* 6; em penaltis, 1 passou e 2 passou nos pênaltis */
    uint8_t autores[2][30][4];          /* 0x0a: o id de quem fez cada gol, fora de alinhamento */
    uint8_t desconhecido_fa[2];
} uvria_PlacarDoUsuario_16;             /* TSeasonMatchScoreInfo */
UVRIA_TAMANHO_FIXO(uvria_PlacarDoUsuario_16, 0xfc);
typedef struct { int32_t time, jogador, preco, desconhecido_c; } uvria_OfertaPeloJogador_16;      /* TTransferOfferInfo */
UVRIA_TAMANHO_FIXO(uvria_OfertaPeloJogador_16, 0x10);
typedef struct uvria_CCompAgents_16 uvria_CCompAgents_16;
typedef struct uvria_CClubHistory_16 uvria_CClubHistory_16;

/* ETournamentIndex: a ordem dos torneios nas tabelas do jogo */
enum { UVRIA_LIGA_16, UVRIA_SUPERCOPA_16, UVRIA_TORNEIO_2_16, UVRIA_COPA_16, UVRIA_CONTINENTAL_16, UVRIA_CONTINENTAL_B_16, UVRIA_PLAYOFF_16, UVRIA_PLAYOFF_B_16,
       UVRIA_TORNEIO_8_16, UVRIA_TORNEIO_9_16, UVRIA_AMISTOSO_16, UVRIA_MLS_16, UVRIA_MLS_B_16, UVRIA_ELIMINATORIAS_16, UVRIA_TIPOS_DE_TORNEIO_16 };
/* a ordem dos torneios na memória da temporada, que troca dois pares de lugar */
enum { UVRIA_LUGAR_LIGA_16, UVRIA_LUGAR_LIGA_CONTINENTAL_16, UVRIA_LUGAR_LIGA_CONTINENTAL_B_16, UVRIA_LUGAR_COPA_16, UVRIA_LUGAR_CONTINENTAL_16, UVRIA_LUGAR_CONTINENTAL_B_16,
       UVRIA_LUGAR_SUPERCOPA_16, UVRIA_LUGAR_SUPERCOPA_CONTINENTAL_16, UVRIA_LUGAR_PLAYOFF_16, UVRIA_LUGAR_PLAYOFF_B_16, UVRIA_LUGAR_AMISTOSO_16, UVRIA_LUGAR_MLS_16,
       UVRIA_LUGAR_MLS_B_16, UVRIA_LUGAR_ELIMINATORIAS_16 };
typedef struct {
    int32_t nome, desconhecido_4, ligas[3]; /* 8: ETournamentID da liga de cada divisão */
    int32_t torneios[3][4][UVRIA_TIPOS_DE_TORNEIO_16];  /* 0x14: ETournamentID por divisão, ano do ciclo e ETournamentIndex; -1 = não há */
    int32_t desconhecido_2b4[10], ano_base;
    uint8_t amistosos, desconhecido_2e1[3];             /* 0x2e0 */
} uvria_InfoTemporada_16;               /* MC_tSeasonInfo */
UVRIA_LAYOUT_FIXO(uvria_InfoTemporada_16, amistosos, 0x2e0);
UVRIA_TAMANHO_FIXO(uvria_InfoTemporada_16, 0x2e4);

typedef struct {
    uint16_t time;
    uint8_t jogos, vitorias, derrotas, desconhecido_5;
    uint16_t gols_pro, gols_contra, desconhecido_a[3];
} uvria_LinhaDaTabela_16;               /* TLeagueTableEntry */
UVRIA_TAMANHO_FIXO(uvria_LinhaDaTabela_16, 0x10);
typedef struct {
    uint8_t vagas, rebaixam, repescagem, desconhecido_3[2];
    bool terceiros_trocam_de_copa;      /* quem fica em terceiro no grupo segue na outra continental */
    uint8_t vagas_continental, vagas_continental_b;
} uvria_RegrasDaLiga_16;
UVRIA_TAMANHO_FIXO(uvria_RegrasDaLiga_16, 8);
typedef struct {                        /* MC_tTournamentHardCodedInfo, por ETournamentID */
    int32_t turnos, grupos;
    const uint8_t *jogos;
    int32_t desconhecido_c;
    uvria_RegrasDaLiga_16 regras;       /* 0x10 */
    const char *nome_da_taca;           /* 0x18: usado no arquivo do troféu */
    bool sorteia, liga;
} uvria_TorneioFixo_16;
UVRIA_LAYOUT32(uvria_TorneioFixo_16, regras, 0x10);
UVRIA_TAMANHO32(uvria_TorneioFixo_16, 0x20);
typedef struct { uint8_t valido, desconhecido_1; int16_t casa, fora; uint8_t gols[2], penaltis[2]; } uvria_PlacarDoTurno_16;       /* TSeasonMatchScoreInfo */
UVRIA_TAMANHO_FIXO(uvria_PlacarDoTurno_16, 10);

typedef struct {
    uint32_t formato;
    uint16_t versao;
    uint8_t semente;
    uint8_t temporadas;
    uint8_t temporadas_no_clube;
    uint8_t desconhecido_9[0x3];
    int32_t temporada;
    uint16_t ano_inicial;
    uint16_t time_do_usuario;
    int32_t slot;
    uvria_CSeasonSchedule calendario;
    float popularidade;
    uint16_t competicoes_iniciais;
    uint16_t competicoes_totais;
    uint16_t competicoes_atuais;        /* um bit por tipo de jogo (EScheduleMatchType) */
    uint8_t modo_tecnico, desconhecido_6af;
    uvria_letra nome_tecnico[32];
    int32_t torneio_exibido;
    int32_t mensagem_atual;
    bool mensagem_vista[0xd];           /* 0x6f8 */
    uint8_t mostrou_objetivos;
    uint8_t mostrou_emails;
    uint8_t entregou_premio;
    uint8_t achou_primeiro_turno;
    uint8_t desconhecido_709[0x1];
    int16_t arvore_avulsa;
    bool ativa;
    uint8_t simulando;
    uint8_t desconhecido_70e[0x2];
    uvria_CSeasonMonthlyInfo resumo_mensal;
    uint8_t desconhecido_721[3];
    uvria_CTournament *torneios[14];    /* 0x724, na ordem de UVRIA_LUGAR_… */
    int32_t arvore_amistosos;           /* 0x75c: ESeasonID de onde saem os adversários */
    int32_t amistosos[15];              /* 0x760 */
    bool amistoso_em_casa[15];          /* 0x79c */
    uint8_t total_amistosos;
    uint8_t amistoso_atual;
    bool premios_mensais;               /* 0x7ad: também liga as estatísticas dos torneios */
    uint8_t desconhecido_7ae[2];
    uvria_ArvoreLigas arvores[20];
    uvria_CTeamManagement gestao;
    uvria_SuspensoesTemporada suspensoes;
    uint8_t jogos_por_amarelos, jogos_por_vermelho;     /* 0x1160: quantos fica fora */
    uint16_t desconhecido_1162;
    uvria_QuadroDeObjetivos_16 objetivos, objetivos_mensais;    /* 0x1164, 0x118c */
    uint8_t posicao; bool venceu_copa; uint8_t desconhecido_11b6[2];    /* 0x11b4: daqui até rebaixados é o resumo do ano; 0xff = sem posição */
    int32_t ultima_fase_copa;           /* 0x11b8: 1 = perdeu a final, 2 = caiu na semifinal… */
    bool venceu_continental; uint8_t desconhecido_11bd[3];
    int32_t ultima_fase_continental;
    bool venceu_continental_b; uint8_t desconhecido_11c5[3];
    int32_t ultima_fase_continental_b;
    bool venceu_supercopa, venceu_supercopa_continental, promovido, rebaixado;  /* 0x11cc */
    bool campeao_nacional, campeao_continental;         /* da liga ou da copa; de qualquer uma das duas continentais */
    bool classificado_continental, classificado_continental_b;
    int32_t promovidos[3], rebaixados[3];               /* 0x11d4: os times, -2 = nenhum */
    uvria_EstadioTemporada estadio;
    int32_t obras[8];
    int32_t publico_acumulado;
    int32_t jogos_em_casa;
    int32_t bilheteria;
    uvria_JanelaTemporada janela;
    uint8_t recebeu_oferta[4];
    uvria_CCompFinance * financas;
    void *treinadores;
    void *agentes;
    uvria_CCompEmails *emails;
    void *historico_clubes;
    void *historico_transferencias;
    uvria_PlacarDoTurno_16 placares[UVRIA_TURNOS];      /* 0x2214 */
    uint8_t jogos_sem_sofrer_gol;
    bool avisou_troca_de_copa;
    uint8_t desconhecido_2626[0x1e];
    uvria_TCargaTemporada carga;
} uvria_Temporada_16;                   /* CSeason */
UVRIA_LAYOUT32(uvria_Temporada_16, versao, 0x4);
UVRIA_LAYOUT32(uvria_Temporada_16, semente, 0x6);
UVRIA_LAYOUT32(uvria_Temporada_16, temporadas, 0x7);
UVRIA_LAYOUT32(uvria_Temporada_16, temporadas_no_clube, 0x8);
UVRIA_LAYOUT32(uvria_Temporada_16, temporada, 0xc);
UVRIA_LAYOUT32(uvria_Temporada_16, ano_inicial, 0x10);
UVRIA_LAYOUT32(uvria_Temporada_16, time_do_usuario, 0x12);
UVRIA_LAYOUT32(uvria_Temporada_16, slot, 0x14);
UVRIA_LAYOUT32(uvria_Temporada_16, calendario, 0x18);
UVRIA_LAYOUT32(uvria_Temporada_16, popularidade, 0x6a4);
UVRIA_LAYOUT32(uvria_Temporada_16, competicoes_iniciais, 0x6a8);
UVRIA_LAYOUT32(uvria_Temporada_16, competicoes_totais, 0x6aa);
UVRIA_LAYOUT32(uvria_Temporada_16, competicoes_atuais, 0x6ac);
UVRIA_LAYOUT32(uvria_Temporada_16, torneio_exibido, 0x6f0);
UVRIA_LAYOUT32(uvria_Temporada_16, mensagem_atual, 0x6f4);
UVRIA_LAYOUT32(uvria_Temporada_16, mostrou_objetivos, 0x705);
UVRIA_LAYOUT32(uvria_Temporada_16, mostrou_emails, 0x706);
UVRIA_LAYOUT32(uvria_Temporada_16, entregou_premio, 0x707);
UVRIA_LAYOUT32(uvria_Temporada_16, achou_primeiro_turno, 0x708);
UVRIA_LAYOUT32(uvria_Temporada_16, arvore_avulsa, 0x70a);
UVRIA_LAYOUT32(uvria_Temporada_16, ativa, 0x70c);
UVRIA_LAYOUT32(uvria_Temporada_16, simulando, 0x70d);
UVRIA_LAYOUT32(uvria_Temporada_16, resumo_mensal, 0x710);
UVRIA_LAYOUT32(uvria_Temporada_16, amistoso_atual, 0x7ac);
UVRIA_LAYOUT32(uvria_Temporada_16, gestao, 0x8f0);
UVRIA_LAYOUT32(uvria_Temporada_16, suspensoes, 0x115c);
UVRIA_LAYOUT32(uvria_Temporada_16, objetivos_mensais, 0x118c);
UVRIA_LAYOUT32(uvria_Temporada_16, posicao, 0x11b4);
UVRIA_LAYOUT32(uvria_Temporada_16, venceu_supercopa, 0x11cc);
UVRIA_LAYOUT32(uvria_Temporada_16, promovidos, 0x11d4);
UVRIA_LAYOUT32(uvria_Temporada_16, estadio, 0x11ec);
UVRIA_LAYOUT32(uvria_Temporada_16, bilheteria, 0x21f0);
UVRIA_LAYOUT32(uvria_Temporada_16, janela, 0x21f4);
UVRIA_LAYOUT32(uvria_Temporada_16, financas, 0x21fc);
UVRIA_LAYOUT32(uvria_Temporada_16, jogos_sem_sofrer_gol, 0x2624);
UVRIA_LAYOUT32(uvria_Temporada_16, carga, 0x2644);
UVRIA_LAYOUT32(uvria_Temporada_16, nome_tecnico, 0x6b0);
UVRIA_LAYOUT32(uvria_Temporada_16, emails, 0x2208);
UVRIA_LAYOUT32(uvria_Temporada_16, jogos_em_casa, 0x21ec);
UVRIA_LAYOUT32(uvria_Temporada_16, objetivos, 0x1164);
UVRIA_LAYOUT32(uvria_Temporada_16, torneios, 0x724);
UVRIA_LAYOUT32(uvria_Temporada_16, obras, 0x21c8);
UVRIA_LAYOUT32(uvria_Temporada_16, mensagem_vista, 0x6f8);
UVRIA_LAYOUT32(uvria_Temporada_16, arvore_amistosos, 0x75c);
UVRIA_LAYOUT32(uvria_Temporada_16, total_amistosos, 0x7ab);
UVRIA_LAYOUT32(uvria_Temporada_16, arvores, 0x7b0);
UVRIA_LAYOUT32(uvria_Temporada_16, placares, 0x2214);
UVRIA_TAMANHO32(uvria_Temporada_16, 0x2654);
#endif
