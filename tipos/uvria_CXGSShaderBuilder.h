#ifndef UVRIA_CONSTRUTOR_SHADER_H
#define UVRIA_CONSTRUTOR_SHADER_H
#include "uvria_fts15_tipos.h"
#include <stdarg.h>
typedef struct {const void **fragmentos; int total; bool opcao; unsigned proximo; void (*relatar)(void *,const char *,va_list); void *contexto; bool erro;} uvria_ConstrutorShader;
UVRIA_LAYOUT32(uvria_ConstrutorShader,relatar,16);
#endif
