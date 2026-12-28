/* O contexto por inteiro: a pilha de telas do menu e as trocas entre o menu e a partida. */
#ifndef UVRIA_CCONTEXT_16_H
#define UVRIA_CCONTEXT_16_H
#include "uvria_CFEPanelScreen.h"
#include "uvria_CMessageBox.h"
#include "uvria_CMyProfile.h"
#include "uvria_CDownloadFileInfo.h"
#include "uvria_CXGSRenderToTexture.h"
#include "uvria_FTS2D.h"

enum { UVRIA_TELAS_16 = 16 };
enum { UVRIA_NO_MENU_16, UVRIA_NA_PARTIDA_16 };         /* m_iCurrentContext */

/* a tela, com a tabela virtual inteira; quem herda começa com ela */
typedef struct uvria_Tela_16 uvria_Tela_16;
typedef struct {
    void (*destroi)(uvria_Tela_16 *);
    void (*destroi_e_apaga)(uvria_Tela_16 *);
    void (*Init)(uvria_Tela_16 *, void *a, void *b);
    void (*InitHelpText)(uvria_Tela_16 *);
    void (*InitCompControl)(uvria_Tela_16 *);
    bool (*IsFullscreen)(uvria_Tela_16 *);              /* 0x14: cobre a tela de baixo */
    void (*Process)(uvria_Tela_16 *);
    void (*Render)(uvria_Tela_16 *);                    /* 0x1c */
    void (*RenderOver3D)(uvria_Tela_16 *);
    void (*Render3D)(uvria_Tela_16 *);
    void (*Exit)(uvria_Tela_16 *);                      /* 0x28 */
} uvria_Tela_16_vt;
UVRIA_LAYOUT32(uvria_Tela_16_vt, Exit, 0x28);
struct uvria_Tela_16 {
    const uvria_Tela_16_vt *vt;
    uvria_CFETitle *titulo;
    uvria_CFEHelpTextManager *ajuda;
    int32_t quadros;                    /* 0x0c: quantas vezes foi desenhada */
    int32_t desconhecido_10;
    uvria_CFEScroller *rolagens;
    intptr_t desconhecido_18; int32_t total_rolagens;
    int32_t id;                         /* 0x20 */
    bool rolagem_ligada;
    int32_t desconhecido_28;
    void *resto[];                      /* 0x2c: o que cada tela acrescenta, uma palavra por vaga */
};
UVRIA_LAYOUT32(uvria_Tela_16, id, 0x20);
UVRIA_LAYOUT32(uvria_Tela_16, resto, 0x2c);

typedef struct {
    bool iniciado;                      /* o menu já apareceu uma vez */
    uvria_Tela_16 *telas[UVRIA_TELAS_16];       /* 0x04: a de cima é a última */
    int32_t ids[UVRIA_TELAS_16];        /* 0x44 */
    int32_t sentido;                    /* 0x84: 1 avança, 2 volta */
    int32_t destino;                    /* 0x88 */
    int32_t total;                      /* 0x8c */
    int32_t manter;                     /* 0x90: daqui para baixo ficam quando o menu sai; -1 nenhuma */
    bool pronto;                        /* 0x94: a primeira tela já foi aberta */
    int32_t proxima;                    /* 0x98 */
    bool vai_para_a_partida, apaga_a_de_cima, anima_a_proxima, desenha_a_de_baixo;      /* 0x9c */
    int32_t desconhecido_a0[2];
    uvria_AlvoTextura *alvo;            /* 0xa8 */
} uvria_Contexto_16;
UVRIA_LAYOUT32(uvria_Contexto_16, ids, 0x44);
UVRIA_LAYOUT32(uvria_Contexto_16, total, 0x8c);
UVRIA_LAYOUT32(uvria_Contexto_16, vai_para_a_partida, 0x9c);
UVRIA_LAYOUT32(uvria_Contexto_16, alvo, 0xa8);
UVRIA_TAMANHO32(uvria_Contexto_16, 0xac);

typedef struct { uint8_t desconhecido_0[0x10f8 + UVRIA_PONTEIROS(3)]; } uvria_TimeNaPartida_16;
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_TimeNaPartida_16 times[2];    /* 0x2840 */
    uint8_t desconhecido_4a30[0x86d4 - 0x4a30 + UVRIA_PONTEIROS(35)];
    bool pediu_pausa;                   /* 0x86d4 */
    uint8_t desconhecido_86d5[0x8a91 - 0x86d5 + UVRIA_PONTEIROS(17)];
    uint8_t estado;                     /* 0x8a91 */
    uint8_t desconhecido_8a92[0x8ab0 - 0x8a92];
    int32_t fim;                        /* 0x8ab0: a partida acabou */
    uint8_t desconhecido_8ab4[0x8abe - 0x8ab4];
    bool em_partida;                    /* 0x8abe */
} uvria_JogoDoContexto_16;
UVRIA_LAYOUT32(uvria_JogoDoContexto_16, fim, 0x8ab0);
UVRIA_LAYOUT32(uvria_JogoDoContexto_16, em_partida, 0x8abe);

typedef struct {
    int32_t desconhecido_0[2 + UVRIA_PONTEIROS(2) / 4];
    int32_t x, y, largura, altura, desconhecido_18;
} uvria_Janela_16;                      /* CXGSRenderTarget: onde se desenha */
#endif
