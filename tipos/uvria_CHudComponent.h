/* Tipos de CHudComponent (FTS15): base de tudo que aparece por cima da partida. Quem herda começa com `uvria_CHudComponent peca;`. */
#ifndef UVRIA_CHUDCOMPONENT_H
#define UVRIA_CHUDCOMPONENT_H
#include "uvria_fts15_tipos.h"

typedef struct uvria_CHudComponent uvria_CHudComponent;
enum { UVRIA_HUD_ESCONDIDO, UVRIA_HUD_ENTRANDO, UVRIA_HUD_VISIVEL, UVRIA_HUD_SAINDO };
typedef struct {                        /* tabela virtual */
    void (*destroi)(uvria_CHudComponent *);
    void (*destroi_e_apaga)(uvria_CHudComponent *);
    void (*Init)(uvria_CHudComponent *, int32_t);
    void (*Process)(uvria_CHudComponent *, int32_t);
    void (*Render)(uvria_CHudComponent *);
    void (*SetState)(uvria_CHudComponent *, int32_t estado, int32_t quadros);
} uvria_CHudComponent_vt;

struct uvria_CHudComponent {
    const uvria_CHudComponent_vt *vt;
    intptr_t desconhecido_4;
    int32_t estado;                     /* 0x08 */
    int32_t termina, comecou;           /* 0x0c: em quadros do jogo, -1 = nenhum */
};
UVRIA_LAYOUT32(uvria_CHudComponent, estado, 8);
UVRIA_TAMANHO32(uvria_CHudComponent, 0x14);
#endif
