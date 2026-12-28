/* Exibição do placar e de resultados agregados ou de pênaltis já computados. */
#include "uvria_CFETeamMatchStat.h"
typedef struct {
    uint8_t anterior[0x8aab + UVRIA_PONTEIROS(93)];uint8_t lado;bool penaltis;
    uint8_t desconhecido_8aad[0x8ab4-0x8aad];uint8_t gols[2];
    uint8_t desconhecido_8ab6[0x9350-0x8ab6 + UVRIA_PONTEIROS(12)];uint8_t gols_penaltis[2];
} uvria_JogoPlacar_3;
UVRIA_LAYOUT32(uvria_JogoPlacar_3,gols,0x8ab4);
UVRIA_LAYOUT32(uvria_JogoPlacar_3,gols_penaltis,0x9350);
typedef struct {uint8_t anterior[12];int32_t tipo;uint8_t desconhecido_10[16];bool agregado;} uvria_PartidaPlacar_3;
UVRIA_LAYOUT_FIXO(uvria_PartidaPlacar_3,agregado,0x20);
typedef struct {uint8_t gols[2];} uvria_AgregadoPlacar_3;
UVRIA_JOGO(tGame) extern uvria_JogoPlacar_3 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_PartidaPlacar_3 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z20GL_CalculateAggScorePh) extern void uvria_GL_CalculateAggScore(uvria_AgregadoPlacar_3 *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_Z14XGSFont_PrintfffPKcz) extern void uvria_XGSFont_Printf(float,float,const char *,...);
UVRIA_JOGO(_Z26XGSFont_GetTextDimensionsfPKcz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetTextDimensionsf(const char *,...);
static float centro(uvria_CFETeamMatchStat *este)
{
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    float w=uvria_CFEComponent_GetDrawW(&este->peca);
    return x+w*0.5f;
}
static void mostra_secundario(uvria_CFETeamMatchStat *este,float y,float largura,const char *a,const char *b)
{
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    float wa=uvria_XGSFont_GetTextDimensionsf(a).x,wb=uvria_XGSFont_GetTextDimensionsf(b).x;
    float x=((centro(este)-largura*0.5f)-wa*0.5f)-4.0f;
    uvria_XGSFont_Printf(x,y+5.0f,"%s",a);
    x=((centro(este)+largura*0.5f)+wb*0.5f)+2.0f;
    uvria_XGSFont_Printf(x,y+5.0f,"%s",b);
}
/* _ZN16CFETeamMatchStat11RenderScoreEf @0021fb9c
*/
void uvria_CFETeamMatchStat_RenderScore(uvria_CFETeamMatchStat *este,float y)
{
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,uvria_CFEComponent_s_fAlpha_General),0);
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(1.5f,-1.0f);
    uvria_XGSFont_SetAlign(2);
    bool agregado=uvria_CMatchSetup_ms_tInfo.agregado&&!uvria_tGame.penaltis;
    uvria_AgregadoPlacar_3 res={{0,0}};
    if(agregado)uvria_GL_CalculateAggScore(&res);
    /* Cada valor vem de um byte: até três dígitos; os formatos numéricos cabem nas áreas. */
    char a[8],b[8],placar[16],sec_a[8],sec_b[8];
    int32_t lado=uvria_tGame.lado;
    sprintf(a,"%i",(int32_t)uvria_tGame.gols[lado]);
    sprintf(b,"%i",(int32_t)uvria_tGame.gols[lado^1]);
    if(agregado){
        sprintf(placar,"%s-%s",a,b);
        sprintf(sec_a,"(%i)",(int32_t)res.gols[0]);
        sprintf(sec_b,"(%i)",(int32_t)res.gols[1]);
        uvria_XGSFont_Printf(centro(este),y,placar);
        float w=uvria_XGSFont_GetTextDimensionsf(placar).x;
        mostra_secundario(este,y,w,sec_a,sec_b);
    }else if(uvria_tGame.penaltis||uvria_CMatchSetup_ms_tInfo.tipo==10){
        sprintf(sec_a,"(%i)",(int32_t)uvria_tGame.gols_penaltis[lado]);
        sprintf(sec_b,"(%i)",(int32_t)uvria_tGame.gols_penaltis[lado^1]);
        sprintf(placar,"%s-%s",a,b);
        float w=uvria_XGSFont_GetTextDimensionsf(placar).x;
        uvria_XGSFont_Printf(centro(este),y,placar);
        mostra_secundario(este,y,w,sec_a,sec_b);
    }else{
        sprintf(placar,"%s-%s",a,b);
        uvria_XGSFont_Printf(centro(este),y,placar);
    }
}
