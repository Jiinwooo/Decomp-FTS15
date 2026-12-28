/* Transferência de um trecho do PNG com limites definidos pelo cursor. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t *atual;uint32_t restam,lidos,escritos;} uvria_CursorLimitadoPNG;
UVRIA_LAYOUT32(uvria_CursorLimitadoPNG,escritos,12);
UVRIA_JOGO(png_get_io_ptr) extern uvria_CursorLimitadoPNG *uvria_png_get_io_ptr(void *);
/* _Z11PNGReadFuncP14png_struct_defPhj @003ab274
*/
void uvria_PNGReadFunc(void *png,uint8_t *bytes,uint32_t n)
{
    uvria_CursorLimitadoPNG *c=uvria_png_get_io_ptr(png);
    if(n>c->restam)return;
    __builtin_memcpy(bytes,c->atual,n);
    c->atual+=n;c->restam-=n;c->lidos+=n;
}
