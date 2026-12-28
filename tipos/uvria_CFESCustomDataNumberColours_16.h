/* Modo Editar: as cores do número e do contorno em cada um dos quatro uniformes. */
#ifndef UVRIA_CFESCUSTOMDATANUMBERCOLOURS_16_H
#define UVRIA_CFESCUSTOMDATANUMBERCOLOURS_16_H
#include "uvria_CFESCustomDataHub_16.h"

typedef struct uvria_SeletorDeCor_16 uvria_SeletorDeCor_16;
typedef struct {
    void (*destroi)(uvria_SeletorDeCor_16 *);
    void (*destroi_e_apaga)(uvria_SeletorDeCor_16 *);
    bool (*Process)(uvria_SeletorDeCor_16 *);           /* diz se a cor mudou */
} uvria_SeletorDeCor_16_vt;
struct uvria_SeletorDeCor_16 {                          /* CFEColourSelector */
    const uvria_SeletorDeCor_16_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0xa4 - 0x24];
    uint32_t cor;                       /* 0xa4 */
    bool arrastando, tocado;
    float x, y;
    uvria_CXGSTexture *paleta, *cursor;
    int32_t lado;
};
UVRIA_LAYOUT32(uvria_SeletorDeCor_16, cor, 0xa4);
UVRIA_TAMANHO32(uvria_SeletorDeCor_16, 0xc0);

/* os oito quadros vão aos pares, número e contorno: casa, fora, goleiro em casa, goleiro fora */
enum { UVRIA_CORES_DE_NUMERO_16 = 8 };
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Time_16 *time;                /* 0xec */
    uvria_Ficha_16 jogador;             /* 0xf0: quem veste o uniforme */
    uvria_CFEPanel *quadros[UVRIA_CORES_DE_NUMERO_16];  /* 0x164 */
    uint32_t cores_dos_quadros[UVRIA_CORES_DE_NUMERO_16];       /* 0x184: a cor da camisa, atrás do número */
    uvria_SeletorDeCor_16 *seletor;     /* 0x1a4 */
    bool em_casa, goleiro;              /* 0x1a8: o uniforme que o boneco veste */
    bool mudou;                         /* 0x1aa */
    int32_t escolhido, apertado;        /* 0x1ac: quadros; -1 nenhum */
} uvria_TelaDeCores_16;
UVRIA_LAYOUT32(uvria_TelaDeCores_16, quadros, 0x164);
UVRIA_LAYOUT32(uvria_TelaDeCores_16, seletor, 0x1a4);
UVRIA_LAYOUT32(uvria_TelaDeCores_16, escolhido, 0x1ac);
UVRIA_TAMANHO32(uvria_TelaDeCores_16, 0x1b4);

typedef struct { uint32_t itens[4][2]; } uvria_CoresDosNumeros_16;
#endif
