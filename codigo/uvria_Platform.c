/* Libera a instância apenas quando ela é dona do bloco auxiliar. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t descritor[0x9c + UVRIA_PONTEIROS(2)];void *auxiliar;} uvria_MalhaPlataforma;
UVRIA_LAYOUT32(uvria_MalhaPlataforma,auxiliar,0x9c);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
/* _Z25PlatformMesh_FreeInstanceP16CXGSPlatformMesh @00389094 */
void uvria_PlatformMesh_FreeInstance(uvria_MalhaPlataforma *m)
{
    if(m->auxiliar){uvria_apaga_vetor(m->auxiliar);uvria_apaga(m);}
}
