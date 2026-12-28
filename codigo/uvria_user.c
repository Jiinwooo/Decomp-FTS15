/* Callbacks de escrita de pixels PNG; nenhuma operação real de arquivo no teste. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Arquivo_png uvria_Arquivo_png;
typedef struct { void *anteriores[3]; int (*escreve)(uvria_Arquivo_png *,const uint8_t *,uint32_t,uint32_t); } uvria_VT_arquivo_png;
struct uvria_Arquivo_png { const uvria_VT_arquivo_png *vt; };
UVRIA_JOGO(png_get_io_ptr) extern uvria_Arquivo_png *uvria_png_get_io_ptr(void *png);
/* _Z15user_write_dataP14png_struct_defPhj @003efca4
*/
void uvria_user_write_data(void *png,uint8_t *dados,uint32_t tamanho)
{
    if(!tamanho)return;uvria_Arquivo_png *arquivo=uvria_png_get_io_ptr(png);if(arquivo)(void)arquivo->vt->escreve(arquivo,dados,tamanho,0);
}
/* _Z15user_flush_dataP14png_struct_def @003efce4 */
void uvria_user_flush_data(void *png)
{
    (void)png;
}
