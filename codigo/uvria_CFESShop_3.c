/* Desenho da vitrine; os preços, a oferta vigente e os textos são fornecidos pelo jogo. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *cabecalho;
    uint8_t desconhecido_f0[8 + UVRIA_PONTEIROS(1)];
    const uvria_letra **precos;
    uint8_t desconhecido_fc[4 + UVRIA_PONTEIROS(1)];
    const uvria_letra **descricoes;
} uvria_CFESShop_3;
UVRIA_LAYOUT32(uvria_CFESShop_3,cabecalho,0xec);
UVRIA_LAYOUT32(uvria_CFESShop_3,precos,0xf8);
UVRIA_LAYOUT32(uvria_CFESShop_3,descricoes,0x100);
UVRIA_JOGO(_ZN8CFESShop15ms_bCoinOfferOnE) extern const bool uvria_CFESShop_ms_bCoinOfferOn;
UVRIA_JOGO(dado_00608860) extern const int32_t uvria_rotulos_loja[8];
UVRIA_JOGO(dado_006a1350) extern const char *uvria_imagens_loja[8];
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *,bool,bool,void (*)(void *),void *);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *,float,float,float,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z20FEBU_DrawCornerImageffffiPKc) extern void uvria_FEBU_DrawCornerImage(float,float,float,float,int32_t,const char *);
UVRIA_JOGO(_Z24XGSFont_PrintRotfUnicodefffffPKwz) extern void uvria_XGSFont_PrintRotfUnicode(float,float,float,float,float,const uvria_letra *,...);
static const uvria_letra rotulo_bonus[]={'+','2','5','%','%',0};

static void desenha_etiqueta(uvria_CFEComponent *p,const uvria_letra *preco)
{
    uvria_XGSFont_SetAlign(1);
    uvria_FESU_SetFont(1);
    float x=uvria_CFEComponent_GetDrawX(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    float y=uvria_CFEComponent_GetDrawY(p);
    float h=uvria_CFEComponent_GetDrawH(p);
    uvria_XGSFont_PrintUnicode((x+w)-4.0f,(y+h)-17.0f,preco);
    if(uvria_CFESShop_ms_bCoinOfferOn){
        x=uvria_CFEComponent_GetDrawX(p);
        y=uvria_CFEComponent_GetDrawY(p);
        w=uvria_CFEComponent_GetDrawW(p);
        h=uvria_CFEComponent_GetDrawH(p);
        uvria_FEBU_DrawCornerImage(x-1.0f,y+1.0f,w,h,(int32_t)0xfff2c700u,"cornerBanner.png");
        uvria_XGSFont_SetColour(0xff000000u,0);
        uvria_FESU_SetFont(1);
        uvria_FESU_SetFontScale(1.0f,-1.0f);
        uvria_XGSFont_SetAlign(2);
        x=uvria_CFEComponent_GetDrawX(p);
        w=uvria_CFEComponent_GetDrawW(p);
        y=uvria_CFEComponent_GetDrawY(p);
        float origem_y=uvria_CFEComponent_GetDrawY(p);
        uvria_XGSFont_PrintRotfUnicode(x+w,y+14.5f,0x1.921fb6p-1f,x+w,origem_y,rotulo_bonus);
    }
}
static void desenha_item(uvria_CFESShop_3 *este,uvria_CFEComponent *p,int32_t indice,uvria_Imagem_2d *imagem)
{
    if(p){
        float x=uvria_CFEComponent_GetDrawX(p);
        float y=uvria_CFEComponent_GetDrawY(p);
        float w=uvria_CFEComponent_GetDrawW(p);
        float h=uvria_CFEComponent_GetDrawH(p);
        uvria_FTS2D_DrawRectCol(x+1.0f,y+1.0f,w-2.0f,(h-20.0f)-2.0f,0x46000000);
    }
    uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_FESU_SetFont(2);
    uvria_FESU_SetFontScale(1.25f,-1.0f);
    uvria_XGSFont_SetAlign(0);
    int32_t id=uvria_rotulos_loja[indice];
    uvria_CXGSVector32x2 medida=uvria_XGSFont_GetUnicodeTextDimensions(uvria_FTSstring(id));
    uvria_FETU_GetImage(imagem,uvria_imagens_loja[indice],false,-1,false,false);
    float y=uvria_CFEComponent_GetDrawY(p)+3.0f;
    float x=uvria_CFEComponent_GetDrawX(p);
    uvria_FTS2D_DrawRectCol(x+12.0f,y+2.0f,36.0f,36.0f,0x46000000);
    x=uvria_CFEComponent_GetDrawX(p);
    uvria_FTS2D_DrawTexScale_imagem(imagem,x+10.0f,y,40.0f,40.0f);
    y+=20.0f;
    float rotulo_y=(y-medida.y*0.5f)-8.0f;
    x=uvria_CFEComponent_GetDrawX(p);
    float w=uvria_CFEComponent_GetDrawW(p);
    const uvria_letra *rotulo=uvria_FTSstring(id);
    uvria_XGSFont_PrintUnicode(x+(w-medida.x)*0.5f,rotulo_y,rotulo);
    uvria_FESU_SetFontScale(1.0f,-1.0f);
    medida=uvria_XGSFont_GetUnicodeTextDimensions(este->descricoes[indice]);
    x=uvria_CFEComponent_GetDrawX(p);
    w=uvria_CFEComponent_GetDrawW(p);
    uvria_XGSFont_PrintUnicode(x+(w-medida.x)*0.5f,(y-medida.y*0.5f)+12.0f,este->descricoes[indice]);
    if(indice!=7)desenha_etiqueta(p,este->precos[indice]);
}
/* _ZN8CFESShop6RenderEv @00242fa0
*/
void uvria_CFESShop_Render(uvria_CFESShop_3 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem,"fe_coins_oil.png",false,-1,false,false);
    este->cabecalho->vt->Render(este->cabecalho);
    for(int32_t linha=0;linha<4;linha++)for(int32_t coluna=0;coluna<4;coluna+=2){
        uvria_CFEPanel *painel=uvria_CFEPanelScreen_GetPanel(&este->tela,coluna,linha);
        desenha_item(este,(uvria_CFEComponent *)painel,linha*2+coluna/2,&imagem);
    }
}
