/* Quadro visual de atributos e informações do jogador. */
#include "uvria_CFEPlayerInfoDialog_3.h"
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern uint32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern uvria_Ficha_dialogo_3 *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog15ms_pResultsInfoE) extern uvria_Resultados_dialogo_3 *uvria_CFEPlayerInfoDialog_ms_pResultsInfo;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog16ms_iResultsIndexE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iResultsIndex;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog10ms_iTeamIDE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iTeamID;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(dado_00730a40) extern float uvria_CFEPlayerInfoDialog_animacao;
UVRIA_JOGO(g_iPlayerSimpleRatingStrings) extern const int32_t uvria_g_iPlayerSimpleRatingStrings[6];
UVRIA_JOGO(g_iPlayerDetailedRatingStrings) extern const int32_t uvria_g_iPlayerDetailedRatingStrings[15];
UVRIA_JOGO(g_iPlayerPenaltyRatingStrings) extern const int32_t uvria_g_iPlayerPenaltyRatingStrings[4];
UVRIA_JOGO(g_pPlayerSimpleRatingFuncs) extern uvria_Avalia_jogador_3 uvria_g_pPlayerSimpleRatingFuncs[6];
UVRIA_JOGO(g_pPlayerDetailedRatingFuncs) extern uvria_Avalia_jogador_3 uvria_g_pPlayerDetailedRatingFuncs[15];
UVRIA_JOGO(g_pPlayerPenaltyRatingFuncs) extern uvria_Avalia_jogador_3 uvria_g_pPlayerPenaltyRatingFuncs[4];
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float escala);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alfa);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *rotulo,...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_Ficha_dialogo_3 *jogador,int32_t time,bool opcao);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t a,int32_t b,bool opcao);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN12CCompFinance20GetDefaultPlayerWageEii) extern int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador,int32_t time);
UVRIA_JOGO(_Z28FESU_GetPlayerStatTextColouriRiS_) extern void uvria_FESU_GetPlayerStatTextColour(int32_t valor,uint32_t *cor,uint32_t *sombra);
static const uvria_letra formato_numero[]={'%','i',0};
static const uvria_letra formato_extra[]={'%','i',' ','(','+','%','i',')',0};
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static void linha_rotulo(uvria_TRect *r,float y,int32_t id)
{
    float x=r->x+8.0f;
    const uvria_letra *texto=uvria_FTSstring(id);
    uvria_XGSFont_PrintfUnicode(x,y,texto);
}
static void imprime_dados_basicos(uvria_TRect *r,float y,float w)
{
    uvria_letra idade[64];
    uvria_FTS2D_DrawRectCol(r->x,y,w,15.0f,0xe6303030u);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    linha_rotulo(r,y+1.0f,0x23);
    uvria_XGSFont_SetAlign(1);
    float x=r->x+r->largura*0.5f;
    const uvria_letra *texto=uvria_FESU_GetPlayerPosString(uvria_CFEPlayerInfoDialog_jogador->posicao);
    uvria_XGSFont_PrintfUnicode(x,y+1.0f,texto);
    y+=16.0f;
    uvria_FTS2D_DrawRectCol(r->x,y,w,15.0f,0xe6494949u);
    uvria_xsprintf_c(idade,"%i",(int32_t)uvria_CFEPlayerInfoDialog_jogador->idade);
    uvria_XGSFont_SetAlign(0);
    linha_rotulo(r,y+1.0f,0x714);
    uvria_XGSFont_SetAlign(1);
    uvria_XGSFont_PrintfUnicode(r->x+r->largura*0.5f,y+1.0f,idade);
    y+=16.0f;
    uint8_t pe=uvria_CFEPlayerInfoDialog_jogador->pe;
    uvria_FTS2D_DrawRectCol(r->x,y,w,15.0f,0xe6303030u);
    uvria_XGSFont_SetAlign(0);
    linha_rotulo(r,y+1.0f,0x21);
    uvria_XGSFont_SetAlign(1);
    x=r->x+r->largura*0.5f;
    texto=uvria_FTSstring(pe==1?0x2ee:pe==0?0x2ed:0x665);
    uvria_XGSFont_PrintfUnicode(x,y+1.0f,texto);
}
static float imprime_financas(uvria_TRect *r,float y,float w,float passo)
{
    uvria_FESU_SetFont(1);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSFont_SetColour(cor,0);
    float h=passo-1.0f;
    uvria_FTS2D_DrawRectCol(r->x,y,w,h,0xe6494949u);
    const uvria_letra *texto=uvria_FTSstring(0x244);
    uvria_CXGSVector32x2 med=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_XGSFont_SetAlign(0);
    linha_rotulo(r,y+(h-med.y)*0.5f,0x244);
    uvria_XGSFont_SetAlign(1);
    float x=r->x+r->largura*0.5f;
    int32_t valor=uvria_CCompFinance_GetPlayerValue(uvria_CFEPlayerInfoDialog_jogador,-1,true);
    texto=uvria_FESU_GetMoneyString(valor,-1,-1,-1,true);
    uvria_XGSFont_PrintfUnicode(x,y+(h-med.y)*0.5f,texto);
    y+=passo;
    uvria_FTS2D_DrawRectCol(r->x,y,w,h,0xe6303030u);
    uvria_XGSFont_SetAlign(0);
    linha_rotulo(r,y+(h-med.y)*0.5f,0x8be);
    uvria_XGSFont_SetAlign(1);
    int32_t time=uvria_CFEPlayerInfoDialog_ms_iTeamID;
    if(time==-1)time=uvria_CSeason_GetUserTeamID();
    x=r->x+r->largura*0.5f;
    valor=uvria_CCompFinance_GetDefaultPlayerWage(uvria_CFEPlayerInfoDialog_jogador->id,time);
    texto=uvria_FESU_GetMoneyString(valor,-1,-1,-1,true);
    uvria_XGSFont_PrintfUnicode(x,y+(h-med.y)*0.5f,texto);
    return passo+y;
}
static uint32_t bonus(int32_t i)
{
    const uvria_Resultados_dialogo_3 *res=uvria_CFEPlayerInfoDialog_ms_pResultsInfo;
    if(!res)return 0;
    int32_t indice=uvria_CFEPlayerInfoDialog_ms_iResultsIndex;
    if(uvria_CFEPlayerInfoDialog_ms_eMode==1 && i>0)
        return ((const uint8_t *)&res->detalhado[indice])[i+3];
    return res->simples[indice].extra[uvria_CFEPlayerInfoDialog_ms_eMode==1?0:i];
}
static void linhas_atributos(uvria_TRect *r,float y,float w,float passo,uint32_t cor,const int32_t *ids,uvria_Avalia_jogador_3 *avaliadores,int32_t total)
{
    uvria_letra numero[512];
    for(int32_t i=0;i<total;i++) {
        uint32_t extra=bonus(i);
        int32_t valor=avaliadores[i](uvria_CFEPlayerInfoDialog_jogador);
        uint32_t a=cor,b=cor;
        if(extra)uvria_FESU_GetPlayerStatTextColour(valor,&a,&b);
        uvria_XGSFont_SetColour(a,b);
        float linha=y+(float)i*passo;
        uvria_FTS2D_DrawRectCol(r->x,linha,w,passo-1.0f,(i&1)?0xe6303030u:0xe6494949u);
        uvria_FESU_SetFont(1);
        uvria_XGSFont_SetAlign(0);
        const uvria_letra *texto=uvria_FTSstring(ids[i]);
        uvria_FESU_SetFontScaleForWidth(texto,trunca(r->largura)/2-45,-1.0f);
        texto=uvria_FTSstring(ids[i]);
        uvria_CXGSVector32x2 med=uvria_XGSFont_GetUnicodeTextDimensions(texto);
        linha_rotulo(r,linha+(med.y-passo)*-0.5f,ids[i]);
        uvria_FESU_SetFontScale(1.0f,-1.0f);
        uvria_XGSFont_SetAlign(1);
        if(extra)uvria_xsprintf(numero,formato_extra,valor,extra);
        else uvria_xsprintf(numero,formato_numero,valor);
        uvria_FESU_GetPlayerStatTextColour(valor,&a,&b);
        uvria_XGSFont_SetColour(a,b);
        med=uvria_XGSFont_GetUnicodeTextDimensions(numero);
        uvria_XGSFont_PrintfUnicode((r->x+r->largura*0.5f)-(15.0f-med.x)*0.5f,linha-(med.y-passo)*0.5f,numero);
    }
}
/* _ZN19CFEPlayerInfoDialog17RenderDefaultInfoEP5TRect @001fe52c
*/
void uvria_CFEPlayerInfoDialog_RenderDefaultInfo(uvria_CFEPlayerInfoDialog_3 *este,uvria_TRect *area)
{
    (void)este;
    uvria_FESU_SetFont(2);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(0xffffffffu,uvria_CFEComponent_s_fAlpha_General);
    (void)uvria_XGSColour_AddPercentileAlpha(0xffa0a0a0u,uvria_CFEComponent_s_fAlpha_General);
    uvria_CFEPlayerInfoDialog_animacao+=0.2f;
    int32_t largura=trunca(area->largura*0.5f+5.0f);
    if(uvria_CFEPlayerInfoDialog_ms_pResultsInfo)largura=(int32_t)((uint32_t)largura+10u);
    uint32_t modo=uvria_CFEPlayerInfoDialog_ms_eMode;
    int32_t total=15;
    const int32_t *ids=uvria_g_iPlayerDetailedRatingStrings;
    uvria_Avalia_jogador_3 *avaliadores=uvria_g_pPlayerDetailedRatingFuncs;
    if(modo<4 && modo!=1){total=6;ids=uvria_g_iPlayerSimpleRatingStrings;avaliadores=uvria_g_pPlayerSimpleRatingFuncs;}
    else if(modo==4){total=4;ids=uvria_g_iPlayerPenaltyRatingStrings;avaliadores=uvria_g_pPlayerPenaltyRatingFuncs;}
    float y=area->y+20.0f;
    int32_t altura=trunca((float)trunca((area->altura-20.0f)-2.0f)-(y-y));
    float w=(float)largura;
    if(modo==0){
        imprime_dados_basicos(area,y,w);
        y=((y+16.0f)+16.0f)+16.0f;
        altura=(int32_t)((uint32_t)altura-48u);
    } else if((modo&~1u)==2) y=imprime_financas(area,y,w,(float)altura/(float)total);
    linhas_atributos(area,y,w,(float)altura/(float)total,cor,ids,avaliadores,total);
}
