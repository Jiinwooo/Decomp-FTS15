/* Texto do placar, dias do calendário e dimensões de texturas. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int indice);
/* _Z19GetStringFromResult12EMatchResult @00246304
*/
const uvria_letra * uvria_GetStringFromResult(int resultado)
{
    switch(resultado){case 2:return uvria_FTSstring(0x540);case 1:return uvria_FTSstring(0x52b);case 0:return uvria_FTSstring(0x52a);default:return NULL;}
}
/* _Z10GetNumDaysi6EMonth @00348d24
*/
int uvria_GetNumDays_mes(int ano,unsigned mes)
{
    switch(mes) {
    case 0: case 2: case 4: case 6: case 7: case 9: case 11: return 31;
    case 3: case 5: case 8: case 10: return 30;
    case 1: return ano%4==0 ? 29 : 28;
    default: return -1;
    }
}
/* _Z18GetDataSize_IPhoneiii @003a9748
*/
int uvria_GetDataSize_IPhone(int largura,int altura,int formato)
{
    int bits;switch(formato){case 0:case 1:case 2:case 6:case 13:case 22:bits=16;break;
    case 4:case 8:case 16:case 17:case 23:case 24:case 252:bits=4;break;
    case 5:case 9:case 10:case 12:case 25:case 26:case 253:bits=8;break;case 11:bits=24;break;
    case 14:case 15:bits=2;break;default:bits=32;}
    return (int32_t)((uint32_t)largura*(uint32_t)altura*(unsigned)bits)>>3;
}
/* _Z20GetMaxNumMips_IPhoneiii @003a9820
*/
int uvria_GetMaxNumMips_IPhone(int largura,int altura,int formato)
{
    (void)formato;int maior=largura>altura?largura:altura;
    int niveis=1;while(maior>1){maior>>=1;++niveis;}return niveis;
}
/* _Z29GetCompressedImageSize_IPhoneiii @003a9884
*/
unsigned uvria_GetCompressedImageSize_IPhone(int formato,unsigned largura,unsigned altura)
{
    unsigned linha=32;
    if(formato==16||formato==17){if(largura>8)linha=largura*4u;}else if(largura>16)linha=largura*2u;
    if(altura<9)altura=8;return (linha*altura+7u)>>3;
}
