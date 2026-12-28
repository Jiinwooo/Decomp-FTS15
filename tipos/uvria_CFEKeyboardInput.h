/* Componente de configuração das teclas do jogo. */
#ifndef UVRIA_CFEKEYBOARDINPUT_H
#define UVRIA_CFEKEYBOARDINPUT_H
#include "uvria_CFETable.h"
typedef struct uvria_TabelaTeclas uvria_TabelaTeclas;
typedef struct {
    void (*destroi)(uvria_TabelaTeclas *);void (*destroi_e_apaga)(uvria_TabelaTeclas *);
    bool (*Process)(uvria_TabelaTeclas *);void (*Render)(uvria_TabelaTeclas *);
    void (*SetW)(uvria_TabelaTeclas *,float);void (*SetH)(uvria_TabelaTeclas *,float);
    float (*GetXOffset)(uvria_TabelaTeclas *);float (*GetYOffset)(uvria_TabelaTeclas *);
    void (*SetPosition)(uvria_TabelaTeclas *,float,float,int32_t);void (*Swap)(uvria_TabelaTeclas *,int32_t,int32_t,int32_t,int32_t,int32_t);
    void (*SetFirstSelectionIsGoalkeeper)(uvria_TabelaTeclas *,bool);uvria_TPoint (*GetSecondarySelection)(uvria_TabelaTeclas *);void (*SetSecondarySelection)(uvria_TabelaTeclas *,int32_t,int32_t);
} uvria_TabelaTeclas_vt;
typedef struct {
    const uvria_TabelaTeclas_vt *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;              /* 0x14 */
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;             /* 0x20 */
    uint8_t desconhecido_24[0x68 - 0x24];
    int32_t ancora;                     /* 0x68, EOffset */
    int32_t desvio_x, desvio_y;
    uvria_TRect toque;                  /* 0x74 */
    uvria_TRect desenho_inicial;        /* 0x84: de onde as transições partem */
    uvria_TRect toque_inicial;          /* 0x94 */
} uvria_PecaTeclas;
struct uvria_TabelaTeclas {
    uvria_PecaTeclas peca;
    uvria_Efeito_tabela *brilho;
    uvria_Efeito_tabela *pulso;
    int32_t colunas;
    int32_t linhas;
    int32_t total;
    uvria_CFETableCell_tabela **celulas;
    uint8_t desconhecido_bc[4 + UVRIA_PONTEIROS(1)];
    int32_t tipo_selecao;
    int32_t tipo_destaque;
    uvria_TPoint selecao;
};
UVRIA_LAYOUT32(uvria_TabelaTeclas,selecao.y,0xcc);
typedef struct {uvria_CFEComponent peca;uvria_TabelaTeclas *tabela;} uvria_CFEKeyboardInput;
UVRIA_LAYOUT32(uvria_CFEKeyboardInput,tabela,0xa4);
#endif
