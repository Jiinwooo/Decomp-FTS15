#ifndef UVRIA_CFEPLAYERCONTRACTDIALOG_3_H
#define UVRIA_CFEPLAYERCONTRACTDIALOG_3_H
#include "uvria_TPlayerInfo.h"
#include "uvria_CMessageBox.h"
#include "uvria_CFEButton.h"
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[16];
    float altura,largura;
    uint8_t desconhecido_bc[0xf0-0xbc + UVRIA_PONTEIROS(2)];
} uvria_Menu_contrato_3;
UVRIA_LAYOUT32(uvria_Menu_contrato_3,altura,0xb4);
UVRIA_LAYOUT32(uvria_Menu_contrato_3,largura,0xb8);
UVRIA_TAMANHO32(uvria_Menu_contrato_3,0xf0);
typedef struct {uint8_t prefixo[0x2c];uint8_t anos;uint8_t desconhecido_2d[3];int32_t salario;uint8_t desconhecido_34[12];} uvria_Estado_contrato_3;
UVRIA_LAYOUT_FIXO(uvria_Estado_contrato_3,salario,0x30);
#endif
