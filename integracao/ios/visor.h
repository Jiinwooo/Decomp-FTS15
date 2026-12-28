#ifndef UVRIA_VISOR_H
#define UVRIA_VISOR_H
#include "ponte.h"
typedef int (*UvriaOperacao)(void *camada);
int uvria_visor_criar(void *camada,UvriaOperacao alocar,UvriaOperacao apresentar,unsigned *fb);
void uvria_visor_liberar(void);
int uvria_visor_desenhar(void);
#endif
