/* Opções de transferência: botão marcável e controle que agrega os botões. */
#ifndef UVRIA_CFETRANSFERSEARCHSELECTION_H
#define UVRIA_CFETRANSFERSEARCHSELECTION_H
#include "uvria_CFEPanel.h"
#include "uvria_CFEButton.h"
typedef struct uvria_OpcaoDaBusca uvria_OpcaoDaBusca;
typedef struct {
    void (*destroi)(uvria_OpcaoDaBusca *);void (*destroi_e_apaga)(uvria_OpcaoDaBusca *);
    bool (*Process)(uvria_OpcaoDaBusca *);void (*Render)(uvria_OpcaoDaBusca *);
    void (*SetW)(uvria_OpcaoDaBusca *,float);void (*SetH)(uvria_OpcaoDaBusca *,float);
    float (*GetXOffset)(uvria_OpcaoDaBusca *);float (*GetYOffset)(uvria_OpcaoDaBusca *);
} uvria_OpcaoDaBusca_vt;
struct uvria_OpcaoDaBusca {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb6-0xa4];bool marcada;
    uint8_t desconhecido_b7[0x4c4-0xb7];
};
UVRIA_LAYOUT32(uvria_OpcaoDaBusca,marcada,0xb6);
UVRIA_TAMANHO32(uvria_OpcaoDaBusca,0x4c4);
typedef struct {
    uint32_t tamanho_do_item,quantos;
    uvria_OpcaoDaBusca opcoes[4];
} uvria_VetorOpcoesBusca;
typedef struct {
    uvria_CFEComponent peca;
    uvria_OpcaoDaBusca *opcoes;
    bool multipla;
    int32_t indice;
    uint32_t mascara;
    int32_t total;
} uvria_CFETransferSearchSelection;
UVRIA_LAYOUT32(uvria_CFETransferSearchSelection,opcoes,0xa4);
UVRIA_LAYOUT32(uvria_CFETransferSearchSelection,indice,0xac);
UVRIA_LAYOUT32(uvria_CFETransferSearchSelection,total,0xb4);
#endif
