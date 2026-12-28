/* Modula somente o canal alfa da cor. */
#include "uvria_fts15_tipos.h"
/* _Z10ScaleAlphaRjf @00373820
*/
void uvria_ScaleAlpha(uint32_t *cor,float escala)
{
    float valor=(float)(*cor>>24)*escala;
    uint32_t alfa;
    if(!(valor>=1))alfa=0;
    else if(valor>=(float)UINT8_MAX)alfa=UINT8_MAX;
    else alfa=(uint32_t)valor;
    *cor=(*cor&0x00ffffffu)|(alfa<<24);
}
