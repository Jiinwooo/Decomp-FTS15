/* Conversão de palavras de 16 bits para UTF-8. */
#include "uvria_fts15_tipos.h"

/* _Z13UnicodeToUTF8PcPKwj @003b7ba8
 * Defeito da original: exige um byte adicional além do terminador; também codifica cada meia-palavra de um par surrogate separadamente.
*/
bool uvria_UnicodeToUTF8(char *destino,const uvria_letra *origem,uint32_t capacidade)
{
    if (capacidade<2) { *destino=0; return false; }
    while (*origem) {
        uint16_t c=*origem;
        uint8_t b[3];
        uint32_t n;
        if (c<0x80) { n=1; b[0]=(uint8_t)c; }
        else if (c<0x800) {
            n=2; b[0]=(uint8_t)(0xc0|(c>>6)); b[1]=(uint8_t)(0x80|(c&0x3f));
        } else {
            n=3; b[0]=(uint8_t)(0xe0|(c>>12)); b[1]=(uint8_t)(0x80|((c>>6)&0x3f)); b[2]=(uint8_t)(0x80|(c&0x3f));
        }
        if (capacidade<=n+1) { *destino=0; return true; }
        origem++;
        for (uint32_t i=0;i<n;i++) destino[i]=(char)b[i];
        destino+=n;
        capacidade-=n;
        if (capacidade<2) break;
    }
    *destino=0;
    return false;
}
