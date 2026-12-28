#ifndef UVRIA_CNISCAMACTION_H
#define UVRIA_CNISCAMACTION_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CNISCamAction uvria_CNISCamAction;
typedef struct uvria_CNISScene uvria_CNISScene;
typedef struct {
    void (*Init)(uvria_CNISCamAction *,uvria_CNISCamAction *,uvria_CNISScene *);
    int (*Process)(uvria_CNISCamAction *,int);
    void (*destroi)(uvria_CNISCamAction *);
    void (*destroi_e_apaga)(uvria_CNISCamAction *);
} uvria_CNISCamAction_vt;
struct uvria_CNISCamAction {
    const uvria_CNISCamAction_vt *vt;
    uvria_CNISScene *cena;
    uint16_t tempo;
    uint8_t valida, desconhecido_b;
    uvria_CNISCamAction *seguinte, *anterior;
};
UVRIA_LAYOUT32(uvria_CNISCamAction, tempo, 8);
UVRIA_LAYOUT32(uvria_CNISCamAction, anterior, 16);
#endif
