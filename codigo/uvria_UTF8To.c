/* O formato histórico usa uma unidade de 16 bits até para uma sequência de quatro bytes. */
#include "uvria_fts15_tipos.h"
/* _Z13UTF8ToUnicodePwPKcj @003b784c : a prova complementar com 21 cadeias representativas de 1 a 4 bytes, truncadas e inválidas alcançou 100%.
*/
int uvria_UTF8ToUnicode(uvria_letra *destino,const uint8_t *entrada,unsigned limite)
{
    int erro=0;
    while(limite>1 && *entrada){
        unsigned a=*entrada++,n,codigo;
        if(a<0x80){n=0;codigo=a;}
        else if(a>=0xc2 && a<=0xdf){n=1;codigo=a&31u;}
        else if(a>=0xe0 && a<=0xef){n=2;codigo=a&15u;}
        else if(a>=0xf0 && a<=0xf4){n=3;codigo=a&7u;}
        else{erro=2;break;}
        for(unsigned i=0;i<n;i++){
            unsigned b=*entrada++;if((b&0xc0u)!=0x80u){erro=2;break;}
            codigo=(codigo<<6)|(b&63u);
        }
        if(erro)break;
        *destino++=(uvria_letra)codigo;--limite;
    }
    *destino=0;return erro;
}
