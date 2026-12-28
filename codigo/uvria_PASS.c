/* Potência vertical e rotação dos passes. */
#include "uvria_fts15_tipos.h"
/* _Z12PASS_Z_POWERii @00297cc0 */
int uvria_PASS_Z_POWER(int distancia,int altura)
{
    int32_t numerador=(int32_t)((uint32_t)distancia * 96u);
    return numerador/1024-altura/128+128;
}
/* _Z12PASS_FW_SPINi @00297ce8 */
int uvria_PASS_FW_SPIN(int velocidade)
{
    (void)velocidade;
    return 0;
}
