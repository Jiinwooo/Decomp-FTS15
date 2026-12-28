#ifndef UVRIA_THREAD_H
#define UVRIA_THREAD_H
#include "uvria_fts15_tipos.h"
typedef struct { void *id; int (*executar)(void *); void *contexto; bool terminou; } uvria_Thread;
UVRIA_LAYOUT32(uvria_Thread,terminou,12);
#endif
