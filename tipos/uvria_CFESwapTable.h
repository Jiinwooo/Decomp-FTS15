/* Tabela com duas seleções independentes e posição inicial de toque. */
#ifndef UVRIA_CFESWAPTABLE_H
#define UVRIA_CFESWAPTABLE_H
#include "uvria_CFETableCell.h"
typedef struct {int32_t coluna,linha;} uvria_Selecao_troca;
typedef struct {
    uvria_CFETable tabela;uint8_t desconhecido_110[8];
    uvria_Selecao_troca primeira,segunda;float toque_x,toque_y;
} uvria_CFESwapTable;
UVRIA_LAYOUT32(uvria_CFESwapTable,primeira,0x118);
UVRIA_LAYOUT32(uvria_CFESwapTable,segunda,0x120);
UVRIA_LAYOUT32(uvria_CFESwapTable,toque_x,0x128);
UVRIA_TAMANHO32(uvria_CFESwapTable,0x130);
typedef struct {
    void (*destroi)(uvria_CFESwapTable*);void (*destroi_e_apaga)(uvria_CFESwapTable*);
    bool (*Process)(uvria_CFESwapTable*);void (*Render)(uvria_CFESwapTable*);
    void (*SetW)(uvria_CFESwapTable*,float);void (*SetH)(uvria_CFESwapTable*,float);
    float (*GetXOffset)(uvria_CFESwapTable*);float (*GetYOffset)(uvria_CFESwapTable*);
    void (*SetPosition)(uvria_CFESwapTable*,float,float,int32_t);void (*Swap)(uvria_CFESwapTable*,int32_t,int32_t,int32_t,int32_t,int32_t);
    void (*SetFirstSelectionIsGoalkeeper)(uvria_CFESwapTable*,bool);uvria_TPoint (*GetSecondarySelection)(uvria_CFESwapTable*);
    void (*SetSecondarySelection)(uvria_CFESwapTable*,int32_t,int32_t);
} uvria_CFESwapTable_vt;
UVRIA_TAMANHO32(uvria_CFESwapTable_vt,0x34);
#endif
