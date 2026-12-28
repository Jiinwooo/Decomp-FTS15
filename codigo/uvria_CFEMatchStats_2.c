#include "uvria_CFEComponent.h"
typedef struct {uvria_CFEComponent peca;uint8_t alterna,pad[3];int32_t stats[2][25];uint8_t desconhecido_170[8];uint32_t cores[4];} uvria_MatchStatsBar_2;
UVRIA_LAYOUT32(uvria_MatchStatsBar_2,stats,0xa8);
UVRIA_LAYOUT32(uvria_MatchStatsBar_2,cores,0x178);
typedef struct {uint8_t desconhecido[0x8aab + UVRIA_PONTEIROS(93)];uint8_t lado;} uvria_MatchStatsGame_2;
UVRIA_JOGO(tGame) extern uvria_MatchStatsGame_2 uvria_tGame;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float,float,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z16STAT_GetStatTexti) extern int32_t uvria_STAT_GetStatText(int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
/* _ZN13CFEMatchStats13RenderStatBarEifbi @001f11d4
*/
void uvria_CFEMatchStats_RenderStatBar(uvria_MatchStatsBar_2 *este,int32_t indice,float y,bool percentual,int32_t divisor)
{
    int32_t lado=uvria_tGame.lado;
    int32_t a=este->stats[lado][indice],b=este->stats[lado^1][indice];
    float pa,pb,fracao;
    if(a==0&&b==0) {pa=pb=divisor<0?0.5f:1.0f;fracao=0.5f;}
    else if(divisor<0) {pa=(float)a/(float)(a+b);pb=1.0f-pa;fracao=pa;}
    else {
        int32_t da=este->stats[lado][divisor],db=este->stats[lado^1][divisor];
        pa=da>0?(float)a/(float)da:0.0f;pb=db>0?(float)b/(float)db:0.0f;
        fracao=pa/(pa+pb);
    }
    uvria_CFEComponent *p=&este->peca;
    int32_t largura=(int32_t)(uvria_CFEComponent_GetDrawW(p)-84.0f);
    float max=(float)largura-20.0f;
    float x=uvria_CFEComponent_GetDrawX(p);
    int32_t primeiro=(int32_t)uvria_XMATH_ClampFloat(fracao*(float)largura,20.0f,max);
    int32_t inicio=(int32_t)(x+84.0f);float yy=(float)(int32_t)y;
    uvria_FTS2D_DrawRectCol((float)inicio,yy,(float)primeiro,12.0f,este->cores[0]);
    uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(este->cores[1],uvria_CFEComponent_s_fAlpha_General),0);
    uvria_letra texto[16],rotulo[128];
    if(percentual) uvria_xsprintf_c(texto,"%i%%",(int32_t)(pa*100.0f));else uvria_xsprintf_c(texto,"%i",a);
    uvria_XGSFont_PrintUnicode((float)(primeiro+inicio-3),yy,texto);
    x=uvria_CFEComponent_GetDrawX(p);
    int32_t segundo_x=(int32_t)(((float)primeiro+x)+84.0f);
    int32_t segundo=(int32_t)uvria_XMATH_ClampFloat((float)(largura-primeiro),20.0f,max);
    uvria_FTS2D_DrawRectCol((float)segundo_x,yy,(float)segundo,12.0f,este->cores[2]);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(este->cores[3],uvria_CFEComponent_s_fAlpha_General),0);
    if(percentual) uvria_xsprintf_c(texto,"%i%%",divisor<0?100-(int32_t)(pa*100.0f):(int32_t)(pb*100.0f));
    else uvria_xsprintf_c(texto,"%i",b);
    uvria_XGSFont_PrintUnicode((float)(segundo_x+3),yy,texto);
    uvria_xsprintf(rotulo,uvria_FTSstring(uvria_STAT_GetStatText(indice)));
    (void)uvria_XGSFont_GetUnicodeTextDimensions(rotulo);
    uvria_FESU_SetFont(1);uvria_FESU_SetFontScaleForWidth(rotulo,82,-1.0f);
    uvria_FTS2D_DrawRectCol(uvria_CFEComponent_GetDrawX(p),yy,84.0f,12.0f,este->alterna?0x32ffffffu:0x32000000u);
    uvria_XGSFont_SetAlign(2);uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,uvria_CFEComponent_s_fAlpha_General),0);
    uvria_XGSFont_PrintUnicode(uvria_CFEComponent_GetDrawX(p)+42.0f,yy,rotulo);
}
