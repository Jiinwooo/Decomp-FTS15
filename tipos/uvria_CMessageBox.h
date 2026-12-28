/* Caixa de diálogo: textos próprios, opções, efeitos e callbacks do modo personalizado. */
#ifndef UVRIA_CMESSAGEBOX_H
#define UVRIA_CMESSAGEBOX_H
#include "uvria_CFEComponent.h"
typedef struct uvria_CMessageBox uvria_CMessageBox;
typedef bool (*uvria_Resposta_caixa)(int32_t,void *);
typedef void (*uvria_Abrir_caixa)(uvria_CMessageBox *);
typedef void (*uvria_Fechar_caixa)(void);
typedef void (*uvria_Desenho_caixa)(void *);
typedef int32_t (*uvria_Processo_caixa)(void);
enum { UVRIA_CAIXA_MAX_OPCOES=8 };
struct uvria_CMessageBox {
    uvria_CFEComponent peca; void *dados; int32_t tipo; uvria_letra *titulo,*corpo;
    uint8_t reservado_b4[8]; int32_t flags; bool render3d; uint8_t reservado_c1[3];
    uvria_letra *opcoes[UVRIA_CAIXA_MAX_OPCOES]; int32_t total,selecao;float alfa;int32_t estado,reservado_f4;
    bool som_emitido;uint8_t reservado_f9[3];int32_t quadro;void *pulso,*contorno,*brilhos[4];
    int32_t atraso;uvria_Resposta_caixa resposta;uvria_Abrir_caixa abrir;uvria_Fechar_caixa fechar;
    uvria_Processo_caixa processar;uvria_Desenho_caixa desenhar;
};
UVRIA_LAYOUT32(uvria_CMessageBox,dados,0xa4);
UVRIA_LAYOUT32(uvria_CMessageBox,titulo,0xac);
UVRIA_LAYOUT32(uvria_CMessageBox,flags,0xbc);
UVRIA_LAYOUT32(uvria_CMessageBox,opcoes,0xc4);
UVRIA_LAYOUT32(uvria_CMessageBox,total,0xe4);
UVRIA_LAYOUT32(uvria_CMessageBox,som_emitido,0xf8);
UVRIA_LAYOUT32(uvria_CMessageBox,brilhos,0x108);
UVRIA_LAYOUT32(uvria_CMessageBox,resposta,0x11c);
UVRIA_LAYOUT32(uvria_CMessageBox,processar,0x128);
UVRIA_LAYOUT32(uvria_CMessageBox,desenhar,0x12c);
UVRIA_TAMANHO32(uvria_CMessageBox,0x130);
#endif
