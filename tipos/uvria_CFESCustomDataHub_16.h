/* A tela principal do Modo Editar: a escolha do time, os quatro bonecos e o menu do que mudar. */
#ifndef UVRIA_CFESCUSTOMDATAHUB_16_H
#define UVRIA_CFESCUSTOMDATAHUB_16_H
#include "uvria_CCustomData_16.h"
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_tela.h"
#include "uvria_CFETeamSelectGrid.h"
#include "uvria_CFE3DPlayer_2.h"
#include "uvria_CMessageBox.h"
#include "uvria_CMyProfile.h"
#include "uvria_CXGSJobQueue.h"
#include "uvria_CContext_16.h"

/* o uniforme do boneco: EPlayerKitID */
enum { UVRIA_VESTE_CASA_16, UVRIA_VESTE_FORA_16, UVRIA_VESTE_GOLEIRO_CASA_16, UVRIA_VESTE_GOLEIRO_FORA_16 };
/* o que ms_eCurrentLeague mostra: divisões e, a partir de 0x1b, as copas e supercopas (ECustomLeague) */
enum { UVRIA_SEM_LIGA_16 = -1, UVRIA_TACA_EUROPA_16 = 0x24, UVRIA_SUPERTACA_EUROPA_16, UVRIA_TACA_AMERICA_16 = 0x2b };

typedef struct { uvria_Ficha_16 itens[8]; } uvria_OitoFichas_16;        /* são sempre 32; o número aqui é só para o teste encher */
typedef struct {
    uvria_CFEPanelScreen tela;
    uint8_t desconhecido_ec[0xfc - 0xec];
    uvria_Menu_da_tela *menu;           /* 0xfc */
    uint8_t desconhecido_100[0x114 - 0x100];
    bool sem_ajuda;                     /* 0x114: não mostra a explicação da primeira vez */
    float giros[2];                     /* 0x118: ângulos, em radianos */
    uint8_t desconhecido_120;
    bool trocou_o_time;                 /* 0x121 */
    uvria_Time_16 time;                 /* 0x124: montado para a tela de elenco */
    uvria_CTeamManagement gestao;       /* 0x121c */
    uvria_Ficha_16 jogadores[UVRIA_VAGAS_16];   /* 0x1a88 */
} uvria_TelaDeEdicao_16;
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, menu, 0xfc);
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, giros, 0x118);
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, trocou_o_time, 0x121);
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, time, 0x124);
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, gestao, 0x121c);
UVRIA_LAYOUT32(uvria_TelaDeEdicao_16, jogadores, 0x1a88);
UVRIA_TAMANHO32(uvria_TelaDeEdicao_16, 0x2908);

typedef struct { uvria_CFEPanel *itens[8]; } uvria_PaineisDeEdicao_16;

enum { UVRIA_TEXTURAS_PRONTAS_16, UVRIA_TEXTURAS_CARREGANDO_16, UVRIA_TEXTURAS_CARREGADAS_16 };
typedef struct { uvria_Trava_16 trava; int32_t estado; } uvria_CargaDeTexturas_16;      /* ms_tAsyncTextureLoadInfo */
UVRIA_LAYOUT32(uvria_CargaDeTexturas_16, estado, 0x24);

typedef struct { uint8_t desconhecido_0[0x1c]; int32_t tamanho_uniforme; } uvria_Especificacao_16;     /* GFXSPEC */
#endif
