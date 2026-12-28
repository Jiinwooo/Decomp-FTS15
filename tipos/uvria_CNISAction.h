#ifndef UVRIA_CNISACTION_H
#define UVRIA_CNISACTION_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CNISAct uvria_CNISAct;
typedef struct uvria_CNISPlayerSeq uvria_CNISPlayerSeq;
typedef struct uvria_CNISAction uvria_CNISAction;
typedef struct {
    void (*destroi)(uvria_CNISAction *);
    void (*destroi_e_apaga)(uvria_CNISAction *);
    void (*Init)(uvria_CNISAction *,uvria_CNISAction *,uvria_CNISPlayerSeq *);
    int (*Process)(uvria_CNISAction *,int);
    void (*CacheData)(uvria_CNISAction *,uvria_CNISAct *);
} uvria_CNISAction_vt;
struct uvria_CNISAction {
    const uvria_CNISAction_vt *vt;
    uvria_CNISAction *anterior;
    uvria_CNISAction *proxima;
    uvria_CNISPlayerSeq *sequencia;
    uint16_t tempo;
    uint8_t atualiza_ao_iniciar, modo_inicial;
};
UVRIA_LAYOUT32(uvria_CNISAction, sequencia, 12);
UVRIA_LAYOUT32(uvria_CNISAction, tempo, 16);
#endif
