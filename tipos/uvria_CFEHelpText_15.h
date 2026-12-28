/* Botão de ajuda do rodapé, inteiro. */
#ifndef UVRIA_CFEHELPTEXT_15_H
#define UVRIA_CFEHELPTEXT_15_H
#include "uvria_CFEComponent.h"

enum {                          /* EHelpTextButton, só os que têm desenho ou regra própria */
    AJUDA_AVANCAR = 0, AJUDA_VOLTAR, AJUDA_INTERROGACAO = 6, AJUDA_FACEBOOK, AJUDA_TWITTER, AJUDA_GOOGLE, AJUDA_CREDITOS = 11, AJUDA_INGRESSO,
    AJUDA_RELOGIO = 14, AJUDA_NIVEL = 16, AJUDA_SO_TEXTO, AJUDA_SEM_TEXTO = 19, AJUDA_MOEDAS = 21, TOTAL_AJUDAS = 24
};
typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    uvria_letra texto[256];
    bool inativo;
    int32_t som;                 /* diferente de zero = toca o som quando soltar em cima */
    int32_t quadro_xp;          /* da animação da barra de nível */
    bool apertado, solto;
    int32_t indice;
} uvria_CFEHelpText_15;
UVRIA_LAYOUT32(uvria_CFEHelpText_15, tipo, 0xa4);
UVRIA_LAYOUT32(uvria_CFEHelpText_15, inativo, 0x2a8);
UVRIA_LAYOUT32(uvria_CFEHelpText_15, quadro_xp, 0x2b0);
UVRIA_LAYOUT32(uvria_CFEHelpText_15, apertado, 0x2b4);
UVRIA_LAYOUT32(uvria_CFEHelpText_15, indice, 0x2b8);
#endif
