/* Formatos de textura registrados na inicialização e conversão de pixels a ARGB. */
#include "uvria_CXGSTexture.h"
UVRIA_JOGO(dado_006d00d8) extern uvria_FormatoTextura uvria_formatoPadrao0;
UVRIA_JOGO(dado_006d00f8) extern uvria_FormatoTextura uvria_formatoPadrao1;
UVRIA_JOGO(dado_006d0118) extern uvria_FormatoTextura uvria_formatoPadrao2;
UVRIA_JOGO(dado_006d0138) extern uvria_FormatoTextura uvria_formatoPadrao3;
UVRIA_JOGO(dado_006d0158) extern uvria_FormatoTextura uvria_formatoPadrao4;
UVRIA_JOGO(dado_006d0178) extern uvria_FormatoTextura uvria_formatoPadrao5;
UVRIA_JOGO(_ZN11CXGSTexture14AddFileHandlerEP23TXGSTexture_FileHandler) extern void uvria_CXGSTexture_AddFileHandler(uvria_FormatoTextura *);
static unsigned expande5(unsigned a){a&=31u;return (a<<3)|(a>>2);}
static unsigned expande6(unsigned a){a&=63u;return (a<<2)|(a>>3);}
static unsigned nibble(unsigned a){return (a&15u)*17u;}

/* _Z40XGSTexHandle_InstallStandardFileHandlersv @003c9b00 */
void uvria_XGSTexHandle_InstallStandardFileHandlers(void)
{
    uvria_FormatoTextura *lista[]={&uvria_formatoPadrao0,&uvria_formatoPadrao1,&uvria_formatoPadrao2,&uvria_formatoPadrao3,&uvria_formatoPadrao4,&uvria_formatoPadrao5};
    for(unsigned i=0;i<sizeof lista/sizeof *lista;i++)uvria_CXGSTexture_AddFileHandler(lista[i]);
}

/* _Z15XGSTex_Conv8888ji @003aa60c
*/
uint32_t uvria_XGSTex_Conv8888(uint32_t cor,int formato)
{
    unsigned a=255,r,g,b;
    switch(formato){
    case 0:r=expande5(cor>>11);g=expande6(cor>>5);b=expande5(cor);break;
    case 1:a=(cor&0x8000u)?255:0;r=expande5(cor>>10);g=expande5(cor>>5);b=expande5(cor);break;
    case 2:a=nibble(cor>>12);r=nibble(cor>>8);g=nibble(cor>>4);b=nibble(cor);break;
    case 11:return cor|0xff000000u;
    case 12:r=g=b=cor&255u;break;
    case 13:a=(cor>>8)&255u;r=g=b=cor&255u;break;
    case 22:r=cor&255u;g=(cor>>8)&255u;b=0;break;
    case 23:r=g=b=nibble(cor);break;
    case 24:a=nibble(cor);r=g=b=0;break;
    case 25:a=nibble(cor);r=g=b=nibble(cor>>4);break;
    case 26:a=cor&255u;r=g=b=0;break;
    default:return cor;
    }
    return (a<<24)|(r<<16)|(g<<8)|b;
}
