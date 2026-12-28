/* Personagem em campo: modelos por nível de detalhe, animação e aparência. */
#ifndef UVRIA_CGFXCHARACTER_3_H
#define UVRIA_CGFXCHARACTER_3_H
#include "uvria_CXGSTextureManager.h"
#include "uvria_pontos.h"
#define UVRIA_DETALHES 5            /* níveis de detalhe de cada parte */
#define UVRIA_CORPOS 6
#define UVRIA_CABELOS 17
#define UVRIA_CABECAS 8
#define UVRIA_ADERECOS 12
typedef struct { uint8_t desconhecido_00[0x70 + UVRIA_PONTEIROS(8)]; struct uvria_HierarquiaChar_3 **hierarquia; } uvria_ModeloChar_3;
UVRIA_LAYOUT32(uvria_ModeloChar_3, hierarquia, 0x70);
typedef struct {                    /* a ficha do jogador, com os campos de aparência */
    uint16_t id;
    uvria_letra nome[17], nome_camisa[17];                  /* 0x24 */
    uint8_t desconhecido_46[3];
    uint8_t rosto, cabeca, barba, cor_cabelo, cabelo, pele; /* 0x49 */
    uint8_t altura;                                         /* 0x4f, em cm */
    uint8_t desconhecido_50, roupa_tecnico;
    uint8_t desconhecido_52[3];
    uint8_t numero, manga;                                  /* 0x55; manga 1 curta, 2 comprida */
    uint8_t desconhecido_57[0x71 - 0x57];
    uint8_t chuteira;                                       /* 11 = sorteia */
    int8_t luvas;                                           /* -1 = sorteia */
} uvria_FichaChar_3;
UVRIA_LAYOUT_FIXO(uvria_FichaChar_3, nome_camisa, 0x24);
UVRIA_LAYOUT_FIXO(uvria_FichaChar_3, altura, 0x4f);
UVRIA_LAYOUT_FIXO(uvria_FichaChar_3, roupa_tecnico, 0x51);
UVRIA_LAYOUT_FIXO(uvria_FichaChar_3, numero, 0x55);
UVRIA_LAYOUT_FIXO(uvria_FichaChar_3, luvas, 0x72);
typedef struct {
    uint8_t desconhecido_00[2]; uint16_t direcao;
    uint8_t desconhecido_04[0x20 - 4]; int16_t vira_corpo; uint16_t direcao_corpo;      /* 0x20 */
    uint8_t desconhecido_24[4]; int16_t inclina;                                        /* 0x28 */
    uint8_t desconhecido_2a[0x2e - 0x2a], fora; uint8_t desconhecido_2f[0x54 - 0x2f]; int16_t variante;
} uvria_AtletaChar_3;
UVRIA_LAYOUT_FIXO(uvria_AtletaChar_3, vira_corpo, 0x20);
UVRIA_LAYOUT_FIXO(uvria_AtletaChar_3, inclina, 0x28);
UVRIA_LAYOUT_FIXO(uvria_AtletaChar_3, variante, 0x54);
typedef struct { int32_t animacao; float tempo; int32_t mistura, variante; } uvria_AnimacaoChar_3;     /* TCharAnimSpec; mistura em 1/1024 */
typedef struct {
    uvria_ModeloChar_3 *sombra;
    uvria_ModeloChar_3 *corpo[UVRIA_DETALHES], *cabelo[UVRIA_DETALHES], *cabeca[UVRIA_DETALHES];
    uvria_CXGSVector32x2 *uvs[3 * UVRIA_DETALHES];
    int32_t detalhe_corpo, detalhe_cabelo, detalhe_cabeca;      /* 0x7c */
    int32_t id, equipe, tipo, numero;                           /* 0x88; tipo 2 = torcida ou figurante */
    uvria_AtletaChar_3 *atleta;                                 /* 0x98 */
    int32_t atlas;                                              /* lugar na textura grande */
    bool goleiro, tecnico, juiz;                                /* 0xa0 */
    uint32_t aderecos;                                          /* 0xa4, um bit para cada */
    bool desconhecido_a8;
    float altura;                                               /* 0xac, 1 = normal */
    uvria_AnimacaoChar_3 principal, segunda;                    /* 0xb0; segunda.animacao -1 = sem mistura */
    float angulo_mistura, peso_mistura;
    uvria_CXGSMatrix32 ossos[36];                               /* 0xd8 */
    uint8_t desconhecido_9d8[0x9e4 - 0x9d8];
    int32_t cache_peso, cache_anim_mistura, cache_anim, cache_fase, cache_x, cache_y;
    uint32_t cache_rot;
    int32_t uniforme;                                           /* 0xa00 */
    int32_t textura_pele, textura_barba; uint32_t cor_barba;    /* 0xa04 */
    int32_t cor_cabelo, textura_chuteira, textura_luvas, textura_terno;
    int32_t modelo_corpo, modelo_cabelo, modelo_cabeca, rosto;  /* 0xa20 */
    uint8_t desconhecido_a30[0xa90 - 0xa30];
} uvria_Char_3;
UVRIA_TAMANHO32(uvria_Char_3, 0xa90);
UVRIA_LAYOUT32(uvria_Char_3, uvs, 0x40);
UVRIA_LAYOUT32(uvria_Char_3, atleta, 0x98);
UVRIA_LAYOUT32(uvria_Char_3, aderecos, 0xa4);
UVRIA_LAYOUT32(uvria_Char_3, altura, 0xac);
UVRIA_LAYOUT32(uvria_Char_3, ossos, 0xd8);
UVRIA_LAYOUT32(uvria_Char_3, cache_peso, 0x9e4);
UVRIA_LAYOUT32(uvria_Char_3, uniforme, 0xa00);
UVRIA_LAYOUT32(uvria_Char_3, modelo_corpo, 0xa20);

typedef struct { uvria_ModeloChar_3 *nivel[UVRIA_DETALHES]; } uvria_ParteChar_3;
#endif
