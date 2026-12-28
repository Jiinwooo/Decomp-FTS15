#ifndef UVRIA_CNISANIMMANAGER_H
#define UVRIA_CNISANIMMANAGER_H
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t chave; int *animacoes; uint8_t total; } uvria_NISGrupoAnim;
typedef struct { uvria_NISGrupoAnim **grupos; uint8_t total; } uvria_CNISAnimManager;
UVRIA_LAYOUT32(uvria_NISGrupoAnim, animacoes, 4);
UVRIA_LAYOUT32(uvria_CNISAnimManager, total, 4);
#endif
