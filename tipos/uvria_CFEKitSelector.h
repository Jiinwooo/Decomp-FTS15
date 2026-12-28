/* Seletor de uniformes: dois times, quatro texturas e um modelo de exibição. */
#ifndef UVRIA_CFEKITSELECTOR_H
#define UVRIA_CFEKITSELECTOR_H
#include "uvria_CFEComponent.h"
typedef struct uvria_Modelo_uniforme uvria_Modelo_uniforme;
typedef struct uvria_Alvo_uniforme uvria_Alvo_uniforme;
typedef struct {
    uvria_CFEComponent peca; bool duplo; uint8_t desconhecido_a5[3];
    int32_t times[2]; float angulo,velocidade;
    uvria_CFEComponent *paineis[2]; uvria_CXGSVector32 direcao_luz; float rotacao_luz;
    int32_t estados[2],passos[2],texturas[2][2]; uvria_Modelo_uniforme *modelo;
    int32_t uniformes[2]; uvria_Alvo_uniforme *alvos[2]; int32_t selecao;
} uvria_CFEKitSelector;
UVRIA_LAYOUT32(uvria_CFEKitSelector,paineis,0xb8);
UVRIA_LAYOUT32(uvria_CFEKitSelector,direcao_luz,0xc0);
UVRIA_LAYOUT32(uvria_CFEKitSelector,texturas,0xe0);
UVRIA_LAYOUT32(uvria_CFEKitSelector,modelo,0xf0);
UVRIA_LAYOUT32(uvria_CFEKitSelector,uniformes,0xf4);
UVRIA_LAYOUT32(uvria_CFEKitSelector,alvos,0xfc);
UVRIA_LAYOUT32(uvria_CFEKitSelector,selecao,0x104);
typedef struct {
    void (*destroi)(uvria_CFEKitSelector *); void (*destroi_e_apaga)(uvria_CFEKitSelector *);
    bool (*Process)(uvria_CFEKitSelector *); void (*Render)(uvria_CFEKitSelector *);
    void (*SetW)(uvria_CFEKitSelector *,float); void (*SetH)(uvria_CFEKitSelector *,float);
    float (*GetXOffset)(uvria_CFEKitSelector *); float (*GetYOffset)(uvria_CFEKitSelector *);
} uvria_CFEKitSelector_vt;
UVRIA_TAMANHO32(uvria_CFEKitSelector_vt,0x20);
#endif
