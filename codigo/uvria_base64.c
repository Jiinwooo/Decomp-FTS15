/* Estado inicial da codificação textual base64. */
#include "uvria_fts15_tipos.h"
typedef struct {uint32_t passo;uint8_t parcial;} uvria_Estado_base64;
/* _Z23base64_init_decodestateP18base64_decodestate @003c55ec */
void uvria_base64_init_decodestate(uvria_Estado_base64 *estado)
{
    estado->passo=0;estado->parcial=0;
}
