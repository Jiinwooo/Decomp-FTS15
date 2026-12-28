/* Parâmetros dos efeitos e os três registradores de quatro componentes. */
#ifndef UVRIA_CGFXPOSTPROCESS_H
#define UVRIA_CGFXPOSTPROCESS_H
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t componente[4]; } uvria_RegistroEfeito;
typedef struct { uint8_t desconhecido_00[6]; uint8_t registro; } uvria_EfeitoSimbolo;
typedef struct { const uvria_EfeitoSimbolo *simbolo; } uvria_EfeitoID;
typedef struct {
    uint8_t desconhecido_00[0xa0 + UVRIA_PONTEIROS(12)]; uint16_t material_profundidade;
    uint8_t desconhecido_a2[38]; float bloom_ganho,bloom_limiar;
    bool habilita_foco; uint8_t desconhecido_d1[3]; float foco_inicio,foco_fim,foco_intensidade;
    bool habilita_nevoa; uint8_t desconhecido_e1[3]; float nevoa_inicio,nevoa_fim,nevoa_densidade;
    unsigned nevoa_cor; uvria_RegistroEfeito constantes[3]; void *texturas[4];
} uvria_CGfxPostProcess;
UVRIA_LAYOUT32(uvria_CGfxPostProcess,constantes,0xf4);
UVRIA_LAYOUT32(uvria_CGfxPostProcess,texturas,0x124);
#endif
