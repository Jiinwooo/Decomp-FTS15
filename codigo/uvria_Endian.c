/* Troca os bytes de uma sequência de palavras de 32 bits. */
#include "uvria_fts15_tipos.h"
/* _Z18EndianSwitchDWordsPii @003aac10
*/
uint32_t *uvria_EndianSwitchDWords(uint32_t *dados,int quantidade)
{
    while(quantidade>0){
        uint32_t x=*dados;*dados++=(x<<24)|((x<<8)&0x00ff0000u)|((x>>8)&0x0000ff00u)|(x>>24);quantidade--;
    }
    return dados;
}
