/* Leitura PNG: o cursor fornecido por libpng avança pela quantidade copiada. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t *atual;} uvria_CursorPNG;
UVRIA_JOGO(png_get_io_ptr) extern uvria_CursorPNG *uvria_png_get_io_ptr(void *png);

/* _Z20PNG_PrintVersionInfov @003ef5c0 */
void uvria_PNG_PrintVersionInfo(void){}

/* _Z14PNG_FillBufferP14png_struct_defPhj @003ef608
*/
void uvria_PNG_FillBuffer(void *png,uint8_t *destino,unsigned n)
{
    uvria_CursorPNG *cursor=uvria_png_get_io_ptr(png);
    __builtin_memcpy(destino,cursor->atual,n);cursor->atual+=n;
}
