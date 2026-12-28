/* Teclado de entrada de texto dos menus. */
#ifndef UVRIA_CFEKEYBOARD_H
#define UVRIA_CFEKEYBOARD_H
#include "uvria_CFEComponent.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t ultima_tecla;               /* 0xa4 */
    uint8_t desconhecido_a5[3];
    uint64_t tick_inicio, tick_repeticao;
    bool repeticao;
    uint8_t desconhecido_b9[3];
    int32_t maximo;                     /* 0xbc */
    uvria_letra texto[512], dica[512];
    int32_t tipo, fonte;                /* 0x8c0; tipo é EKeyboardType */
    bool alterado;
    uint8_t desconhecido_8c9[3];
    int32_t conjunto;
    bool flag_8d0;
    uint8_t desconhecido_8d1[3];
    float deslocamentos[4], y;
    bool mostra_teclado, mostra_campo;  /* 0x8e8 */
    bool flag_8ea, flag_8eb, flag_8ec, flag_8ed, flag_8ee;
    uint8_t desconhecido_8ef;
    int32_t auxiliar;
    uvria_CFEComponent *componente;     /* 0x8f4 */
    uint8_t desconhecido_8f8[16];
} uvria_CFEKeyboard;
UVRIA_LAYOUT32(uvria_CFEKeyboard, tick_inicio, 0xa8);
UVRIA_LAYOUT32(uvria_CFEKeyboard, maximo, 0xbc);
UVRIA_LAYOUT32(uvria_CFEKeyboard, texto, 0xc0);
UVRIA_LAYOUT32(uvria_CFEKeyboard, dica, 0x4c0);
UVRIA_LAYOUT32(uvria_CFEKeyboard, alterado, 0x8c8);
UVRIA_LAYOUT32(uvria_CFEKeyboard, conjunto, 0x8cc);
UVRIA_LAYOUT32(uvria_CFEKeyboard, deslocamentos, 0x8d4);
UVRIA_LAYOUT32(uvria_CFEKeyboard, mostra_teclado, 0x8e8);
UVRIA_LAYOUT32(uvria_CFEKeyboard, mostra_campo, 0x8e9);
UVRIA_LAYOUT32(uvria_CFEKeyboard, componente, 0x8f4);
UVRIA_TAMANHO32(uvria_CFEKeyboard, 0x908);
#endif
