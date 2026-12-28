/* Controlador das cenas: guarda os roteiros de cada situação e toca o escolhido. */
#ifndef UVRIA_CNISINTERFACE_H
#define UVRIA_CNISINTERFACE_H
#include "uvria_CNISScene_carga.h"
#include "uvria_CTeam.h"
#include "uvria_CPlayer.h"
/* ENISType: a situação da partida */
enum {
    UVRIA_NIS_INTRO, UVRIA_NIS_FIM, UVRIA_NIS_FALTA, UVRIA_NIS_TIPO_3, UVRIA_NIS_NENHUM, UVRIA_NIS_GOL, UVRIA_NIS_SUBSTITUICAO, UVRIA_NIS_TIPO_7,
    UVRIA_NIS_TIPO_8, UVRIA_NIS_PENALTI, UVRIA_NIS_TIPO_10, UVRIA_NIS_TITULO, UVRIA_NIS_DESTAQUE, UVRIA_NIS_TIPO_13, UVRIA_NIS_TIPO_14, UVRIA_NIS_TIPO_15,
    UVRIA_NIS_TIPO_16
};
enum { UVRIA_ATOS_NIS = 0x34 };         /* ENISAct: uma pasta de roteiros para cada */
typedef struct uvria_CNISInterface uvria_CNISInterface;
typedef void uvria_AvisoCena(uvria_CNISScene_carga *cena, int aviso);
typedef void uvria_AvisoFim(int tipo);
typedef struct {
    void (*Start)(uvria_CNISInterface *, int tipo, uvria_AvisoCena *cena, uvria_AvisoFim *fim);
    int (*Process)(uvria_CNISInterface *);
    void (*End)(uvria_CNISInterface *);
    int (*Render)(uvria_CNISInterface *);
    bool (*IsActive)(uvria_CNISInterface *);
    bool (*IsLoaded)(uvria_CNISInterface *);
    void *destroi;
    void (*destroi_e_apaga)(uvria_CNISInterface *);
    void (*InitActiveAct)(uvria_CNISInterface *, int ato);
    void (*LoadFileSystem)(uvria_CNISInterface *);
} uvria_CNISInterface_vt;
struct uvria_CNISInterface {
    const uvria_CNISInterface_vt *vt;
    int32_t modo;                       /* 0 carrega tudo no começo, 1 teste, 2 carrega na hora */
    uvria_CNISAct_carga *ato;
    int32_t qual_ato, tipo;             /* 0xc */
    uint8_t quantos[UVRIA_ATOS_NIS];    /* 0x14 */
    char **nomes[UVRIA_ATOS_NIS];       /* 0x48 */
    int32_t inicio, ultimo;             /* 0x118 */
    bool pular;
    uvria_AvisoCena *aviso_cena;        /* 0x124 */
    uvria_AvisoFim *aviso_fim;
    uvria_CNISAct_carga **atos[UVRIA_ATOS_NIS];         /* 0x12c */
};
UVRIA_LAYOUT32(uvria_CNISInterface, quantos, 0x14);
UVRIA_LAYOUT32(uvria_CNISInterface, inicio, 0x118);
UVRIA_LAYOUT32(uvria_CNISInterface, aviso_cena, 0x124);
UVRIA_TAMANHO32(uvria_CNISInterface, 0x1fc);
typedef struct { uvria_CNISInterface base; bool pronta; } uvria_CNISInterfaceFly;
UVRIA_LAYOUT32(uvria_CNISInterfaceFly, pronta, 0x1fc);
UVRIA_TAMANHO32(uvria_CNISInterfaceFly, 0x200);
typedef struct { uint8_t equipe, jogadores[2][6], quantos_a, quantos_b; } uvria_CNISInitParams;
UVRIA_TAMANHO_FIXO(uvria_CNISInitParams, 15);

/* A partida, vista pelas cenas. */
typedef struct { uint8_t desconhecido_0[0x91 + UVRIA_PONTEIROS(1)]; bool pulou; uint8_t desconhecido_92[2]; } uvria_Controle_cenas;
UVRIA_TAMANHO32(uvria_Controle_cenas, 0x94);
typedef struct {
    int32_t lance;
    uint8_t desconhecido_4[0x14 - 4 + UVRIA_PONTEIROS(3)];
    uvria_CPlayer *escalacao[2][11];    /* 0x14 */
    uint8_t desconhecido_6c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];
    uvria_CTeam times[2];
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local, desconhecido_863d[3];           /* 0x863c */
    void *controle;
    uvria_Controle_cenas controles[6];  /* 0x8644 */
    uint8_t desconhecido_89bc[0x8a00 - 0x89bc + UVRIA_PONTEIROS(12)];
    int32_t fase;                       /* 0x8a00 */
    uint8_t desconhecido_8a04[0x8a3c - 0x8a04];
    int32_t jogador_lance, time_lance;  /* 0x8a3c */
    uint8_t desconhecido_8a44[0x8a68 - 0x8a44];
    uint8_t time_bola, desconhecido_8a69[0x8a78 - 0x8a69];              /* 0x8a68 */
    uint8_t jogador_bola, desconhecido_8a79[0x8a8d - 0x8a79];           /* 0x8a78 */
    uint8_t time_gol, jogador_gol, desconhecido_8a8f, gol_contra;       /* 0x8a8d */
    uint8_t desconhecido_8a91[0x8aa1 - 0x8a91], marcas_falta;           /* 0x8aa1 */
    uint8_t desconhecido_8aa2[0x8aab - 0x8aa2], lados_trocados, titulo; /* 0x8aab */
    uint8_t desconhecido_8aad[0x8ab4 - 0x8aad], gols[2];                /* 0x8ab4 */
    uint8_t desconhecido_8ab6[0x8ad2 - 0x8ab6];
    int8_t time_faltoso;                /* 0x8ad2 */
    int8_t jogador_faltoso;             /* 0x8ad3 */
    uint8_t jogador_sofreu;             /* 0x8ad4 */
    uint8_t desconhecido_8ad5[0x91e0 - 0x8ad5 + UVRIA_PONTEIROS(12)];
    int32_t minuto;                     /* 0x91e0 */
    uint8_t desconhecido_91e4[0x9204 - 0x91e4], periodo;
    uint8_t desconhecido_9205[0x9350 - 0x9205];
    uint8_t penaltis[2], marcou_penalti[2][8];          /* 0x9350 */
    int8_t cobranca, desconhecido_9363[0x9440 - 0x9363];                /* 0x9362 */
    int8_t cobrador[2];                 /* 0x9440 */
    uint8_t desconhecido_9442[0x944d - 0x9442], ordem_cobradores[0x20]; /* 0x944d */
} uvria_TGame_cenas;
UVRIA_LAYOUT32(uvria_TGame_cenas, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_cenas, lado_local, 0x863c);
UVRIA_LAYOUT32(uvria_TGame_cenas, controles, 0x8644);
UVRIA_LAYOUT32(uvria_TGame_cenas, jogador_lance, 0x8a3c);
UVRIA_LAYOUT32(uvria_TGame_cenas, time_bola, 0x8a68);
UVRIA_LAYOUT32(uvria_TGame_cenas, jogador_bola, 0x8a78);
UVRIA_LAYOUT32(uvria_TGame_cenas, gol_contra, 0x8a90);
UVRIA_LAYOUT32(uvria_TGame_cenas, marcas_falta, 0x8aa1);
UVRIA_LAYOUT32(uvria_TGame_cenas, lados_trocados, 0x8aab);
UVRIA_LAYOUT32(uvria_TGame_cenas, gols, 0x8ab4);
UVRIA_LAYOUT32(uvria_TGame_cenas, jogador_sofreu, 0x8ad4);
UVRIA_LAYOUT32(uvria_TGame_cenas, minuto, 0x91e0);
UVRIA_LAYOUT32(uvria_TGame_cenas, periodo, 0x9204);
UVRIA_LAYOUT32(uvria_TGame_cenas, cobranca, 0x9362);
UVRIA_LAYOUT32(uvria_TGame_cenas, cobrador, 0x9440);
UVRIA_LAYOUT32(uvria_TGame_cenas, ordem_cobradores, 0x944d);
#endif
