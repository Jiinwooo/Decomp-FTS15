/* Teclado de entrada de texto dos menus, com os campos que o toque e o desenho usam. */
#ifndef UVRIA_CFEKEYBOARD_15_H
#define UVRIA_CFEKEYBOARD_15_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t tecla;                      /* 0xa4: a que está sob o dedo */
    uint8_t desconhecido_a5[3];
    uint64_t tick_inicio, tick_cursor;
    bool cursor;
    uint8_t desconhecido_b9[3];
    int32_t maximo;                     /* 0xbc */
    uvria_letra texto[512], dica[512];
    int32_t tipo, fonte;                /* 0x8c0; tipo é EKeyboardType */
    bool alterado;
    uint8_t desconhecido_8c9[3];
    int32_t conjunto;
    bool maiusculas_presas;
    uint8_t desconhecido_8d1[3];
    float deslocamentos[4], y_texto;
    bool mostra_teclado, mostra_campo;  /* 0x8e8 */
    bool flag_8ea, tem_maiusculas, tem_simbolos, senha, sempre_mostra;
    uint8_t desconhecido_8ef;
    int32_t quadros_segurando;
    uvria_CFEComponent *componente;     /* 0x8f4 */
    uvria_TRect caixa;
} uvria_CFEKeyboard_15;
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, tick_inicio, 0xa8);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, maximo, 0xbc);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, texto, 0xc0);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, dica, 0x4c0);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, alterado, 0x8c8);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, conjunto, 0x8cc);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, deslocamentos, 0x8d4);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, mostra_teclado, 0x8e8);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, mostra_campo, 0x8e9);
UVRIA_LAYOUT32(uvria_CFEKeyboard_15, componente, 0x8f4);
UVRIA_TAMANHO32(uvria_CFEKeyboard_15, 0x908);
#endif
