/* Textos das telas: as versões seguras de quem usava texto como formato. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned cabe,const uvria_letra *formato,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);

/* _Z17FESU_DrawTextBoldPKwffj @001d377c : a original usa o texto como formato. O deslocamento do negrito é zero. */
void uvria_FESU_DrawTextBold(const uvria_letra *texto,float x,float y,uint32_t cor)
{
    uvria_XGSFont_SetColour(cor,0);
    uvria_XGSFont_PrintfUnicode(x+0.0f,y,u"%s",texto);
    uvria_XGSFont_PrintfUnicode(x,y,u"%s",texto);
}

/* _Z24FESU_GetTeamPositionTexttPw @001d3a70 : 1st, 2nd, 3rd, 4th... A original usa o sufixo como formato, sem limite.
*/
uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao,uvria_letra *destino)
{
    uint16_t final=posicao%10; int32_t qual=0x941; uvria_letra sufixo[4];
    if(final==1&&posicao!=11)qual=0x93e;
    else if(final==2&&posicao!=12)qual=0x93f;
    else if(final==3&&posicao!=13)qual=0x940;
    uvria_xsnprintf(sufixo,4,u"%s",uvria_FTSstring(qual));
    uvria_xsprintf_c(destino,"%i%s",posicao,sufixo);
    return destino;
}
