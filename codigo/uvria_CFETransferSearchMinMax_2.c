#include "uvria_CFEPanel.h"
typedef struct {uvria_CFEComponent peca;uvria_TRect clique;uint8_t ativo,habilitado,selecionado,pressionado;uvria_letra texto[256];char imagem[257],imagem_interna[256];uint8_t tem_texto,alternancia,repetir;uint32_t quadros,cor;} uvria_BotaoMinMax_2;
UVRIA_TAMANHO32(uvria_BotaoMinMax_2,0x4c4);
typedef struct {uvria_CFEComponent peca;int32_t limites[8],valores[4];uint8_t flag,moeda;uint8_t pad[2];int32_t rotulos[2];uvria_BotaoMinMax_2 botoes[4];} uvria_MinMax_2;
UVRIA_LAYOUT32(uvria_MinMax_2,valores,0xc4);
UVRIA_LAYOUT32(uvria_MinMax_2,botoes,0xe0);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *,float,float);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_ZN23CFETransferSearchMinMax11RenderValueEffffi) extern void uvria_CFETransferSearchMinMax_RenderValue(uvria_MinMax_2 *,float,float,float,float,int32_t);
UVRIA_JOGO(_ZN22CFETransferArrowButton11RenderArrowEb) extern void uvria_CFETransferArrowButton_RenderArrow(uvria_BotaoMinMax_2 *,bool);
/* _ZN23CFETransferSearchMinMax6RenderEv @00224ad4
*/
void uvria_CFETransferSearchMinMax_Render(uvria_MinMax_2 *este)
{
    if(este->peca.painel) {
        for(int i=0;i<4;++i) {
            uvria_CFEComponent *p=&este->peca.painel->peca;
            uvria_CFEComponent_SetManualOffset(&este->botoes[i].peca,p->vt->GetXOffset(p),0);
        }
    }
    float primeiro_x=0;
    for(int i=0;i<2;++i) {
        uvria_CFEComponent *menos=&este->botoes[i*2].peca,*mais=&este->botoes[i*2+1].peca;
        float x=uvria_CFEComponent_GetDrawX(menos);
        float w=uvria_CFEComponent_GetDrawW(menos);
        float y=uvria_CFEComponent_GetDrawY(menos);
        float x2=uvria_CFEComponent_GetDrawX(mais);
        float h=uvria_CFEComponent_GetDrawH(menos)+2.0f;
        uvria_FESU_SetFont(2);uvria_XGSFont_SetColour(UINT32_MAX,0);uvria_XGSFont_SetAlign(0);
        float rotulo_x=uvria_CFEComponent_GetDrawX(menos)-75.0f;
        uvria_FESU_SetFontScaleForWidth(uvria_FTSstring(este->rotulos[i]),73,-1.0f);
        float direita=uvria_CFEComponent_GetDrawX(mais);
        float largura=uvria_CFEComponent_GetDrawW(mais);
        if(i==0) primeiro_x=rotulo_x;
        uvria_FTS2D_DrawRectCol(rotulo_x-11.0f,y-1.0f,((direita+largura)-primeiro_x)+14.0f,h+2.0f,0xff1e1e1eu);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(uvria_FTSstring(este->rotulos[0]));
        uvria_XGSFont_PrintUnicode(primeiro_x,y+(h-dim.y)*0.5f,uvria_FTSstring(este->rotulos[i]));
        float inicio=x+w;
        uvria_CFETransferSearchMinMax_RenderValue(este,inicio,y,x2-inicio,h,este->valores[i]);
    }
    for(int i=0;i<4;++i) uvria_CFETransferArrowButton_RenderArrow(&este->botoes[i],i%2==0);
}

typedef struct {void (*destroi)(uvria_CFEComponent *);void (*destroi_e_apaga)(uvria_CFEComponent *);int32_t (*Process)(uvria_CFEComponent *);} uvria_VtBotaoMinMax_2;
typedef struct {const uvria_VtBotaoMinMax_2 *vt;uvria_TRect desenho;uvria_CFEScreen *tela;uvria_CFEScroller *rolagem;uint8_t desconhecido_1c[4];uvria_CFEPanel *painel;uint8_t desconhecido_24[0x68-0x24];int32_t ancora,desvio_x,desvio_y;uvria_TRect toque,desenho_inicial,toque_inicial;} uvria_PecaProcessMinMax_2;
typedef struct {uvria_PecaProcessMinMax_2 peca;uvria_TRect clique;uint8_t ativo,habilitado,selecionado,pressionado;uvria_letra texto[256];char imagem[257],imagem_interna[256];uint8_t tem_texto,alternancia,repetir;uint32_t quadros,cor;} uvria_BotaoProcessMinMax_2;
_Static_assert(sizeof(uvria_BotaoProcessMinMax_2)==sizeof(uvria_BotaoMinMax_2),"layout dos botoes");
typedef struct {uvria_CFEComponent peca;int32_t minimo1,maximo1,minimo2,maximo2,passo1,limite1,passo2,limite2;int32_t valor1,valor2,salto1,salto2;uint8_t flag,moeda,pad[2];int32_t rotulos[2];uvria_BotaoProcessMinMax_2 botoes[4];} uvria_ProcessMinMax_2;
UVRIA_LAYOUT32(uvria_ProcessMinMax_2,botoes,0xe0);
UVRIA_TAMANHO32(uvria_BotaoProcessMinMax_2,0x4c4);
static void diminui(int32_t *valor,int32_t *salto,int32_t min,int32_t max,int32_t passo,int32_t limite,uint8_t circular)
{
    int32_t v=*valor,s=*salto;
    if(v<=s) {
        s=passo;
        if(min<v) {
            bool multiplo=true;
            int32_t tentativa=min;
            do {
                if(multiplo) {
                    tentativa=s*4;
                    if(v<=tentativa) break;
                }
                multiplo=limite%tentativa==0;
                if(multiplo) s=tentativa;
                tentativa=s+tentativa;
            } while(tentativa<v);
        }
        *salto=s;
    }
    int32_t novo=v-s;
    if(novo<min) {
        novo=min;
        if(v==min&&circular) {*salto=limite;*valor=max;return;}
    }
    if(max<novo) {
        novo=max;
        if(v==max&&circular) {*salto=passo;novo=min;}
    }
    *valor=novo;
}
static void aumenta(int32_t *valor,int32_t *salto,int32_t min,int32_t max,int32_t passo,int32_t limite,uint8_t circular)
{
    int32_t v=*valor,s=*salto,novo=v+s;
    if(novo<min) {
        novo=min;
        if(v==min&&circular) {s=limite;*salto=s;novo=max;goto fim;}
    }
    if(max<novo) {
        novo=max;
        if(v==max&&circular) {s=passo;*salto=s;novo=min;}
    }
fim:
    *valor=novo;
    if(novo!=0&&s*4<=novo&&limite%novo==0) *salto=novo;
}
/* _ZN23CFETransferSearchMinMax7ProcessEv @002245a8
*/
int32_t uvria_CFETransferSearchMinMax_Process(uvria_ProcessMinMax_2 *este)
{
    bool mudou1=false,mudou2=false;
    if(este->botoes[0].peca.vt->Process((uvria_CFEComponent *)&este->botoes[0])) {
        diminui(&este->valor1,&este->salto1,este->minimo1,este->maximo1,este->passo1,este->limite1,este->flag);mudou1=true;
    }
    if(este->botoes[1].peca.vt->Process((uvria_CFEComponent *)&este->botoes[1])) {
        aumenta(&este->valor1,&este->salto1,este->minimo1,este->maximo1,este->passo1,este->limite1,este->flag);mudou1=true;
    }
    if(este->botoes[2].peca.vt->Process((uvria_CFEComponent *)&este->botoes[2])) {
        diminui(&este->valor2,&este->salto2,este->minimo2,este->maximo2,este->passo2,este->limite2,este->flag);mudou2=true;
    }
    if(este->botoes[3].peca.vt->Process((uvria_CFEComponent *)&este->botoes[3])) {
        aumenta(&este->valor2,&este->salto2,este->minimo2,este->maximo2,este->passo2,este->limite2,este->flag);mudou2=true;
    }
    if(mudou1) {
        if(este->valor2<este->valor1) {este->valor2=este->valor1;este->salto2=este->salto1;}
        return 1;
    }
    if(mudou2) {
        if(este->valor2<este->valor1) {este->valor1=este->valor2;este->salto1=este->salto2;}
        return 1;
    }
    return 0;
}

UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *,float);
UVRIA_JOGO(_ZN12CFEComponent17SetDrawDimensionsEff) extern void uvria_CFEComponent_SetDrawDimensions(uvria_CFEComponent *,float,float);
UVRIA_JOGO(_ZN12CFEComponent18SetTouchDimensionsEff) extern void uvria_CFEComponent_SetTouchDimensions(uvria_CFEComponent *,float,float);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_BotaoMinMax_2 *,const uvria_letra *,float,float,float,float,uint32_t,bool,bool);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t,bool,int32_t);
UVRIA_JOGO(_ZN12CCompFinance5RoundERi) extern void uvria_CCompFinance_Round(int32_t *valor);
/* _ZN23CFETransferSearchMinMax4InitEffbiiiiiiiiiib @002241c4
*/
void uvria_CFETransferSearchMinMax_Init(uvria_MinMax_2 *este,float largura,float altura,bool moeda,int32_t min1,int32_t max1,int32_t min2,int32_t max2,int32_t passo1,int32_t limite1,int32_t passo2,int32_t limite2,int32_t texto1,int32_t texto2,bool circular)
{
    este->rotulos[0]=texto1;este->rotulos[1]=texto2;este->flag=circular;este->moeda=moeda;
    este->limites[0]=min1;este->limites[1]=max1;este->limites[2]=min2;este->limites[3]=max2;
    este->limites[4]=passo1;este->limites[5]=limite1;este->limites[6]=passo2;este->limites[7]=limite2;
    este->valores[0]=min1;este->valores[1]=min2;este->valores[2]=passo1;este->valores[3]=passo2;
    uvria_CFEComponent *p=&este->peca;
    uvria_CFEComponent_SetDrawX(p,1.0f);uvria_CFEComponent_SetTouchX(p,1.0f);
    uvria_CFEComponent_SetDrawY(p,20.0f);uvria_CFEComponent_SetTouchY(p,20.0f);
    float w=uvria_CFEComponent_GetDrawW(&p->painel->peca)-2.0f;
    float h=uvria_CFEComponent_GetDrawH(&p->painel->peca)-2.0f;
    uvria_CFEComponent_SetDrawDimensions(p,w,h);uvria_CFEComponent_SetTouchDimensions(p,w,h);
    h=uvria_CFEComponent_GetDrawH(p);float x=uvria_CFEComponent_GetDrawX(p);w=uvria_CFEComponent_GetDrawW(p);float y=uvria_CFEComponent_GetDrawY(p);
    float linha=((h-20.0f)+altura*-2.0f)/3.0f;
    x+=(w-(((largura+largura)+75.0f)-75.0f-5.0f))*0.5f;
    static const uvria_letra menos[]={45,0},mais[]={43,0};
    uvria_CFEButton_Setup(&este->botoes[0],menos,x,(linha+y)-2.5f,largura,altura,0xff2171bbu,true,false);
    y=uvria_CFEComponent_GetDrawY(p);
    float x2=(x+largura)+75.0f;
    uvria_CFEButton_Setup(&este->botoes[1],mais,x2,(linha+y)-2.5f,largura,altura,0xff2171bbu,true,false);
    y=uvria_CFEComponent_GetDrawY(p);
    uvria_CFEButton_Setup(&este->botoes[2],menos,x,((linha+linha+y)+altura)+2.5f,largura,altura,0xff2171bbu,true,false);
    y=uvria_CFEComponent_GetDrawY(p);
    uvria_CFEButton_Setup(&este->botoes[3],mais,x2,((linha+linha+y)+altura)+2.5f,largura,altura,0xff2171bbu,true,false);
    if(este->moeda) {
        int32_t time=uvria_CSeason_GetUserTeamID();
        int32_t v=uvria_CCompFinance_GetConvertedMoneyValue(max1,false,time);
        if(v<0) v=-v;
        uvria_CCompFinance_Round(&v);
        este->limites[1]=(v/limite1+(v%limite1>0))*limite1;
        v=uvria_CCompFinance_GetConvertedMoneyValue(max2,false,time);
        if(v<0) v=-v;
        uvria_CCompFinance_Round(&v);
        este->limites[3]=(v/limite2+(v%limite2>0))*limite2;
    }
}
