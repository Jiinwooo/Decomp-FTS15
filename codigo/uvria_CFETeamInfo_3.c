/* Nome, escudo e barras do cartão de equipe. */
#include "uvria_CFETeamInfo.h"
#include "uvria_FTS2D.h"
typedef struct {uint8_t anterior[0x20];bool margem;} uvria_Partida_TeamInfo_3;
typedef struct {uint8_t anterior[0x8aac + UVRIA_PONTEIROS(93)];bool margem;} uvria_Jogo_TeamInfo_3;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_TeamInfo_3 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(tGame) extern uvria_Jogo_TeamInfo_3 uvria_tGame;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *,int32_t,bool,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrap(int32_t,float,const uvria_letra *);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float,float,int32_t,float,float,const uvria_letra *);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_Imagem_2d *,float,float,float,float,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *,float,float);
static int32_t trunca(float x)
{
    if(x!=x)return 0;
    if(x>=2147483648.0f)return INT32_MAX;
    if(x<=-2147483648.0f)return INT32_MIN;
    return (int32_t)x;
}
static float lado_escudo(uvria_CFETeamInfo *este,bool *central)
{
    float h=uvria_CFEComponent_GetDrawH(&este->peca);
    (void)uvria_CFEComponent_GetDrawX(&este->peca);
    if(!este->barras)return (float)trunca(h-5.0f);
    float y=uvria_CFEComponent_GetDrawY(&este->barras->peca);
    float topo=uvria_CFEComponent_GetDrawY(&este->peca);
    if(y-topo>35.0f){
        y=uvria_CFEComponent_GetDrawY(&este->barras->peca);
        topo=uvria_CFEComponent_GetDrawY(&este->peca);
        (void)uvria_CFEComponent_GetDrawX(&este->peca);
        (void)uvria_CFEComponent_GetDrawW(&este->peca);
        *central=true;
        return (float)trunca(y-topo);
    }
    return 35.0f;
}
static float largura_texto(uvria_CFETeamInfo *este,float lado,float margem)
{
    return ((uvria_CFEComponent_GetDrawW(&este->peca)-lado)-30.0f)-margem;
}
static void desenha_nome(uvria_CFETeamInfo *este,float lado,float margem)
{
    uvria_XGSFont_SetAlign(este->esquerda?0:1);
    uvria_CXGSVector32x2 tam=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,largura_texto(este,lado,margem),este->nome);
    if(tam.x==-1.0f){
        tam=uvria_XGSFont_GetUnicodeTextDimensionsWrap(0,largura_texto(este,lado,margem),este->nome);
        uvria_FESU_SetFontScaleForWidth(este->nome,trunca(largura_texto(este,lado,margem)),-1.0f);
    }
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    if(este->esquerda)x=(lado+x)+5.0f;
    else x=((x+uvria_CFEComponent_GetDrawW(&este->peca))-lado)-6.0f;
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    float h=uvria_CFEComponent_GetDrawH(&este->peca);
    float w=largura_texto(este,lado,margem);
    float total_h=uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_XGSFont_PrintWrapUnicode(x,(y+(h-tam.y)*0.5f)-2.0f,2,w,total_h,este->nome);
}
/* _ZN11CFETeamInfo6RenderEv @0021c690
*/
void uvria_CFETeamInfo_Render(uvria_CFETeamInfo *este)
{
    if(!uvria_CFEComponent_IsOnScreen(&este->peca))return;
    float alpha=uvria_CFEComponent_s_fAlpha_General;
    uvria_Imagem_2d imagem;
    uvria_FETU_GetTeamLogo(&imagem,este->time,false,este->esquerda^1,este->em_rede,3);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alpha),0);
    bool central=false;
    float lado=lado_escudo(este,&central);
    float margem=(uvria_CMatchSetup_ms_tInfo.margem||uvria_tGame.margem)?20.0f:0.0f;
    if(este->ativo)desenha_nome(este,lado,margem);
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    if(!este->esquerda)x=((x+uvria_CFEComponent_GetDrawW(&este->peca))-lado)-4.0f;
    else if(central)x+=(uvria_CFEComponent_GetDrawW(&este->peca)-lado)*0.5f;
    else x+=4.0f;
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    uint32_t cor=uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alpha);
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x,y,lado,lado,cor);
    if(este->barras){
        uvria_CFEComponent *p=&este->barras->peca;
        x=uvria_CFEComponent_GetDrawX(&este->peca);
        uvria_CFEComponent_SetManualOffset(p,x,0.0f);
        p=&este->barras->peca;
        p->vt->Render(p);
    }
}
