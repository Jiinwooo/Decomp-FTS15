/* Campos da carreira usados pelas rotinas de temporada. */
#ifndef UVRIA_CSEASON_H
#define UVRIA_CSEASON_H
#include "uvria_CSeasonSchedule.h"
#include "uvria_CTeamManagement.h"

#include "uvria_CSeasonInfo.h"
#include "uvria_CCompFinance.h"
#include "uvria_CCompEmails.h"

typedef struct { uint8_t quantas; int32_t *ligas; uint8_t *contagens; uint16_t **times; } uvria_ArvoreLigas;
typedef struct { int32_t tipo, alvo, situacao; } uvria_TObjetivoCarreira;
typedef struct { int32_t torneio; } uvria_SuspensoesTemporada;
typedef struct { uint32_t desconhecido_0; } uvria_ResumoTemporada;
typedef struct { uint8_t desconhecido_0[0xfd4]; int32_t desenho_gramado; uint8_t desconhecido_fd8[4]; } uvria_EstadioTemporada;
typedef struct { uint8_t desconhecido_0, indice, desconhecido_2, semanas_no_vermelho; } uvria_JanelaTemporada;
typedef struct { int32_t desconhecido_0, etapa, vaga; bool recarrega; } uvria_TCargaTemporada;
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
    uint16_t competicoes_atuais;
    uint8_t modo_tecnico, desconhecido_6af;
    uvria_letra nome_tecnico[32];
    int32_t torneio_exibido;
    int32_t mensagem_atual;
    uint8_t desconhecido_6f8[0xd];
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
    void *torneios[14];
    uint8_t desconhecido_75c[0x50];
    uint8_t amistoso_atual;
    uint8_t premios_mensais, desconhecido_7ae[2];
    uvria_ArvoreLigas arvores[20];
    uvria_CTeamManagement gestao;
    uvria_SuspensoesTemporada suspensoes;
    uint16_t limites_cartoes, desconhecido_1162;
    uvria_TObjetivoCarreira objetivos[3];
    uint8_t quantos_objetivos;
    uint8_t desconhecido_1189[3];
    int32_t objetivos_mensais[9];
    uint8_t quantos_objetivos_mensais;
    uint8_t complemento_contagem_mensal[3];
    uvria_ResumoTemporada resumo;
    int32_t ultima_fase_copa;           /* 0x11b8: 1 = perdeu a final, 2 = caiu na semifinal… */
    bool venceu_continental; uint8_t desconhecido_11bd[3];
    int32_t ultima_fase_continental;
    bool venceu_continental_b; uint8_t desconhecido_11c5[3];
    int32_t ultima_fase_continental_b;
    uint8_t desconhecido_11cc[3], rebaixamentos; uint8_t desconhecido_11d0[0x1c];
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
    uint8_t desconhecido_2214[0x410];
    uint8_t jogos_sem_sofrer_gol;
    uint8_t desconhecido_2625[0x1f];
    uvria_TCargaTemporada carga;
} uvria_CSeason;
UVRIA_LAYOUT32(uvria_CSeason, versao, 0x4);
UVRIA_LAYOUT32(uvria_CSeason, semente, 0x6);
UVRIA_LAYOUT32(uvria_CSeason, temporadas, 0x7);
UVRIA_LAYOUT32(uvria_CSeason, temporadas_no_clube, 0x8);
UVRIA_LAYOUT32(uvria_CSeason, temporada, 0xc);
UVRIA_LAYOUT32(uvria_CSeason, ano_inicial, 0x10);
UVRIA_LAYOUT32(uvria_CSeason, time_do_usuario, 0x12);
UVRIA_LAYOUT32(uvria_CSeason, slot, 0x14);
UVRIA_LAYOUT32(uvria_CSeason, calendario, 0x18);
UVRIA_LAYOUT32(uvria_CSeason, popularidade, 0x6a4);
UVRIA_LAYOUT32(uvria_CSeason, competicoes_iniciais, 0x6a8);
UVRIA_LAYOUT32(uvria_CSeason, competicoes_totais, 0x6aa);
UVRIA_LAYOUT32(uvria_CSeason, competicoes_atuais, 0x6ac);
UVRIA_LAYOUT32(uvria_CSeason, torneio_exibido, 0x6f0);
UVRIA_LAYOUT32(uvria_CSeason, mensagem_atual, 0x6f4);
UVRIA_LAYOUT32(uvria_CSeason, mostrou_objetivos, 0x705);
UVRIA_LAYOUT32(uvria_CSeason, mostrou_emails, 0x706);
UVRIA_LAYOUT32(uvria_CSeason, entregou_premio, 0x707);
UVRIA_LAYOUT32(uvria_CSeason, achou_primeiro_turno, 0x708);
UVRIA_LAYOUT32(uvria_CSeason, arvore_avulsa, 0x70a);
UVRIA_LAYOUT32(uvria_CSeason, ativa, 0x70c);
UVRIA_LAYOUT32(uvria_CSeason, simulando, 0x70d);
UVRIA_LAYOUT32(uvria_CSeason, resumo_mensal, 0x710);
UVRIA_LAYOUT32(uvria_CSeason, amistoso_atual, 0x7ac);
UVRIA_LAYOUT32(uvria_CSeason, gestao, 0x8f0);
UVRIA_LAYOUT32(uvria_CSeason, suspensoes, 0x115c);
UVRIA_LAYOUT32(uvria_CSeason, quantos_objetivos, 0x1188);
UVRIA_LAYOUT32(uvria_CSeason, quantos_objetivos_mensais, 0x11b0);
UVRIA_LAYOUT32(uvria_CSeason, resumo, 0x11b4);
UVRIA_LAYOUT32(uvria_CSeason, estadio, 0x11ec);
UVRIA_LAYOUT32(uvria_EstadioTemporada, desenho_gramado, 0xfd4);
UVRIA_LAYOUT32(uvria_CSeason, bilheteria, 0x21f0);
UVRIA_LAYOUT32(uvria_CSeason, janela, 0x21f4);
UVRIA_LAYOUT32(uvria_CSeason, financas, 0x21fc);
UVRIA_LAYOUT32(uvria_CSeason, jogos_sem_sofrer_gol, 0x2624);
UVRIA_LAYOUT32(uvria_CSeason, carga, 0x2644);
UVRIA_LAYOUT32(uvria_CSeason, nome_tecnico, 0x6b0);
UVRIA_LAYOUT32(uvria_CSeason, emails, 0x2208);
UVRIA_LAYOUT32(uvria_CSeason, jogos_em_casa, 0x21ec);
UVRIA_LAYOUT32(uvria_CSeason, objetivos, 0x1164);
UVRIA_LAYOUT32(uvria_CSeason, torneios, 0x724);
UVRIA_LAYOUT32(uvria_CSeason, obras, 0x21c8);
#endif
