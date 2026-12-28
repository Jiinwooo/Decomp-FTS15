#ifndef UVRIA_CNPCINTERFACE_H
#define UVRIA_CNPCINTERFACE_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_CNPCInterface uvria_CNPCInterface;
typedef struct {
    void (*Process)(uvria_CNPCInterface *, float);
    void (*Render)(uvria_CNPCInterface *);
    void (*destroi)(uvria_CNPCInterface *);
    void (*destroi_e_apaga)(uvria_CNPCInterface *);
    void (*ProcessAct)(uvria_CNPCInterface *);
    void (*Start)(uvria_CNPCInterface *, int, int);
    void (*ProcessInput)(uvria_CNPCInterface *);
} uvria_CNPCInterface_vt;
struct uvria_CNPCInterface { const uvria_CNPCInterface_vt *vt; };
#endif
