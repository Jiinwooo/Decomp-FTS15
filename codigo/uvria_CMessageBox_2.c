#include "uvria_CFEComponent.h"
typedef struct uvria_MessageBox_2 uvria_MessageBox_2;
struct uvria_MessageBox_2 {
    uvria_CFEComponent peca;
    void *dados;
    int32_t tipo;
    uvria_letra *titulo,*mensagem;
    uint8_t desconhecido_b4[4];
    float separador;
    int32_t flags;
    uint8_t desconhecido_c0[4];
    uvria_letra *opcoes[4];
    uint32_t desconhecido_d4[4 + UVRIA_PONTEIROS(4) / 4];
    int32_t total,selecao;
    float alfa;
    int32_t estado,largura;
    uint8_t desconhecido_f8[4];
    uint32_t efeitos, desconhecido_100[2 + UVRIA_PONTEIROS(2) / 4];
    void *brilhos[4];
    int32_t total_brilhos;
    bool (*resposta)(int32_t,void *);
    void (*inicia)(uvria_MessageBox_2 *);
    void (*encerra)(void *);
    int32_t (*processa)(void);
    void (*renderiza)(void *);
};
UVRIA_LAYOUT32(uvria_MessageBox_2,titulo,0xac);
UVRIA_LAYOUT32(uvria_MessageBox_2,total,0xe4);
UVRIA_LAYOUT32(uvria_MessageBox_2,renderiza,0x12c);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *,const uvria_letra *,int32_t);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrap(int32_t,float,const uvria_letra *);
UVRIA_JOGO(_Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw) extern void uvria_XGSFont_PrintWrapUnicode(float,float,int32_t,float,float,const uvria_letra *);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
void uvria_CMessageBox_RenderOption(uvria_MessageBox_2 *,bool,int32_t);
/* _ZN11CMessageBox10RenderTextEv @001f45b4
*/
void uvria_CMessageBox_RenderText(uvria_MessageBox_2 *este)
{
    uvria_CFEComponent *p=&este->peca;
    float y=uvria_CFEComponent_GetDrawY(p);
    uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(2);
    if(este->titulo) {
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,1.0f),0);
        uvria_letra *txt=este->titulo;
        (void)uvria_FESU_Capitalize(txt,txt,uvria_xstrlen(txt));
        txt=este->titulo;
        float w=uvria_CFEComponent_GetDrawW(p);
        uvria_FESU_SetFontScaleForWidth(txt,(int32_t)(w-8.0f),-1.0f);
        float x=uvria_CFEComponent_GetDrawX(p);
        w=uvria_CFEComponent_GetDrawW(p);
        float yy=uvria_CFEComponent_GetDrawY(p);
        txt=este->titulo;
        const uvria_letra *capital=uvria_FESU_Capitalize(txt,txt,uvria_xstrlen(txt));
        uvria_XGSFont_PrintUnicode(x+w*0.5f,yy+3.0f,capital);
    }
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    if(este->tipo==5) {este->renderiza(este->dados);return;}
    if(este->mensagem) {
        float yy=(y+20.0f)+5.0f;
        float x1=uvria_CFEComponent_GetDrawX(p),w1=uvria_CFEComponent_GetDrawW(p);
        float x2=uvria_CFEComponent_GetDrawX(p),w2=uvria_CFEComponent_GetDrawW(p);
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xff242424u,1.0f),0);
        float largura=w2+((x2-155.0f)-(x1+w1*-0.5f))*-2.0f;
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,largura,este->mensagem);
        if(dim.y<26.0f) yy+=(26.0f-dim.y)*0.5f;
        float x=uvria_CFEComponent_GetDrawX(p),w=uvria_CFEComponent_GetDrawW(p);
        float h=uvria_CFEComponent_GetDrawH(p);
        uvria_XGSFont_PrintWrapUnicode(x+w*0.5f,yy,2,largura,h,este->mensagem);
        uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();
    }
    uvria_XGSFont_SetAlign(2);uvria_XGS2D_EndBatch();uvria_XGS2D_BeginBatch();
    for(int32_t i=0;i<este->total;++i) uvria_CMessageBox_RenderOption(este,i==este->selecao,i);
}

UVRIA_JOGO(_ZN11CMessageBox13GetOptionRectEi) extern uvria_TRect uvria_CMessageBox_GetOptionRect(uvria_MessageBox_2 *,int32_t);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *,...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z10FEBU_Bevelffffff) extern void uvria_FEBU_Bevel(float,float,float,float,float,float);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int32_t uvria_xstrcmp(const uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern void *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(void *,float,float);
UVRIA_JOGO(_ZN10CFEEffects17InitStaticTwinkleEffffiii) extern void *uvria_CFEEffects_InitStaticTwinkle(float,float,float,float,int32_t,int32_t,int32_t);
/* _ZN11CMessageBox12RenderOptionEbi @001f48a8
*/
void uvria_CMessageBox_RenderOption(uvria_MessageBox_2 *este,bool selecionado,int32_t indice)
{
    uvria_CFEComponent *p=&este->peca;
    uvria_TRect r=uvria_CMessageBox_GetOptionRect(este,indice);
    float alfa=(float)este->largura;
    (void)uvria_CFEComponent_GetDrawW(p);
    for(int32_t i=1;i<este->total;++i) (void)uvria_XGSFont_GetUnicodeTextDimensionsf(este->opcoes[i]);
    alfa/=255.0f;
    if(indice==0&&este->separador>0) {
        float x=uvria_CFEComponent_GetDrawX(p),w=uvria_CFEComponent_GetDrawW(p);
        uvria_FEBU_Bevel(x,r.y-5.0f,w,0.5f,0.3f,1.0f);
    }
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alfa),0);
    uvria_FEBU_Button(r.x+2.0f,r.y,r.largura-4.0f,r.altura,este->opcoes[indice],0xff1c619fu,selecionado,false);
    uvria_letra texto[64];
    uvria_xsprintf(texto,este->opcoes[indice]);
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    (void)uvria_FESU_Capitalize(texto,texto,64);
    bool efeito=uvria_xstrcmp(texto,uvria_FTSstring(0x642))==0;
    if(!efeito) efeito=uvria_xstrcmp(texto,uvria_FTSstring(0x641))==0;
    uint32_t mascara=1u<<(uint32_t)indice;
    if(efeito&&!(este->efeitos&mascara)&&!p->desvio_y&&este->estado!=2) {
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,r.largura,texto);
        float x=uvria_CFEComponent_GetDrawX(p),w=uvria_CFEComponent_GetDrawW(p);
        float xx=(x+w*0.5f)-dim.x*0.5f,yy=r.y+dim.y*0.5f;
        float a=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,-0.2f,0.2f);
        este->brilhos[este->total_brilhos++]=uvria_CFEEffects_InitStaticTwinkle(xx,yy,6.0f,a,32,64,100);
        x=uvria_CFEComponent_GetDrawX(p);w=uvria_CFEComponent_GetDrawW(p);
        xx=x+w*0.5f+dim.x*0.5f;
        a=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,-0.2f,0.2f);
        este->brilhos[este->total_brilhos++]=uvria_CFEEffects_InitStaticTwinkle(xx,yy,6.0f,a,32,64,100);
        este->efeitos|=mascara;
    }
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    if(r.altura>=dim.y+dim.y) {
        int32_t w=(int32_t)r.largura;
        (void)uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,(float)w,texto);
        float alvo=r.largura-10.0f,escala=1.05f;
        uvria_CXGSVector32x2 medida;
        do {
            escala-=0.05f;
            uvria_FESU_SetFontScale(escala,1.0f);
            int32_t largura=(int32_t)dim.x;
            int32_t rodada=1;
            float altura=dim.y;
            if(largura>w) {
                do {
                    if(rodada>2) break;
                    largura-=5;
                    medida=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,(float)largura,texto);
                    if(medida.y>altura) {++rodada;altura=medida.y;continue;}
                    if(medida.x>alvo||medida.y>r.altura) continue;
                    largura-=5;break;
                } while(true);
                w=largura+5;
            }
            medida=uvria_XGSFont_GetUnicodeTextDimensionsWrap(2,(float)w,texto);
        } while(medida.x>alvo);
    }
}
