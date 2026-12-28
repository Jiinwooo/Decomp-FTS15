#ifndef UVRIA_PROCESS_H
#define UVRIA_PROCESS_H
#include "uvria_pontos.h"
typedef struct { float u,v; } uvria_UVProcess;
typedef struct { float pos[3],normal[3]; uvria_UVProcess uv; } uvria_VerticeProcess;
typedef struct { uvria_VerticeProcess base; float tangente[3],tangente_w; } uvria_VerticeRelevo;
UVRIA_TAMANHO_FIXO(uvria_VerticeProcess,32);
UVRIA_LAYOUT_FIXO(uvria_VerticeRelevo,tangente,32);
UVRIA_TAMANHO_FIXO(uvria_VerticeRelevo,48);
#endif
